#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "imu.hpp"
#include "hardware_pins.hpp"

constexpr float GRAVITY_MPS2 = 9.80665f;
constexpr size_t IMU_CALIBRATION_SAMPLES = 500;
constexpr uint32_t IMU_CALIBRATION_DELAY_MS = 10;


constexpr uint8_t ACC_ADDRESS  = 0x19;
constexpr uint8_t GYRO_ADDRESS = 0x69;

// Accelerometer registers
constexpr uint8_t ACC_DATA       = 0x12;
constexpr uint8_t ACC_CONF       = 0x40;
constexpr uint8_t ACC_RANGE      = 0x41;
constexpr uint8_t ACC_PWR_CONF   = 0x7C;
constexpr uint8_t ACC_PWR_CTRL   = 0x7D;

// Gyroscope registers
constexpr uint8_t GYRO_DATA  = 0x02;
constexpr uint8_t GYRO_RANGE = 0x0F;


static IMUdata ImuBias =
{
    0.0f,
    0.0f,
    0.0f,

    0.0f,
    0.0f,
    0.0f
};

static IMUdata imuValues = {
     0.0f,
     0.0f,
     0.0f,

     0.0f,
     0.0f,
     0.0f
};

static IMUdata calibratedImuValues = {
     0.0f,
     0.0f,
     0.0f,

     0.0f,
     0.0f,
     0.0f
};

static bool writeRegister(
    uint8_t deviceAddress,
    uint8_t registerAddress,
    uint8_t value)
{
    Wire.beginTransmission(deviceAddress);
    Wire.write(registerAddress);
    Wire.write(value);

    return Wire.endTransmission() == 0;
}

static bool readRegisters(
    uint8_t deviceAddress,
    uint8_t startRegister,
    uint8_t* data,
    uint8_t length)
{
    Wire.beginTransmission(deviceAddress);
    Wire.write(startRegister);

    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(deviceAddress, length) != length) {
        return false;
    }

    for (uint8_t i = 0; i < length; ++i) {
        data[i] = Wire.read();
    }

    return true;
}

static int16_t combineBytes(uint8_t lsb, uint8_t msb)
{
    return static_cast<int16_t>(
        static_cast<uint16_t>(lsb) |
        (static_cast<uint16_t>(msb) << 8)
    );
}

static bool initializeBMI088()
{
    if (!writeRegister(ACC_ADDRESS, ACC_PWR_CONF, 0x00)) {
        return false;
    }

    delay(5);

    if (!writeRegister(ACC_ADDRESS, ACC_PWR_CTRL, 0x04)) {
        return false;
    }

    delay(50);

    if (!writeRegister(ACC_ADDRESS, ACC_CONF, 0xA8)) {
        return false;
    }

    if (!writeRegister(ACC_ADDRESS, ACC_RANGE, 0x00)) {
        return false;
    }

    if (!writeRegister(GYRO_ADDRESS, GYRO_RANGE, 0x03)) {
        return false;
    }

    delay(50);
    return true;
}

bool calibrateImu(IMUdata& bias)
{
   
    double gyro_x_sum = 0.0;
    double gyro_y_sum = 0.0;
    double gyro_z_sum = 0.0;

    double accel_x_sum = 0.0;
    double accel_y_sum = 0.0;
    double accel_z_sum = 0.0;

    size_t valid_samples = 0;

    for (size_t i = 0; i < IMU_CALIBRATION_SAMPLES; ++i)
    {
        

        if (!updateImuData())
        {
            //Serial.println("Failed to read IMU during calibration.");
            delay(IMU_CALIBRATION_DELAY_MS);
            continue;
        }

        gyro_x_sum += imuValues.gx;
        gyro_y_sum += imuValues.gy;
        gyro_z_sum += imuValues.gz;

        accel_x_sum += imuValues.ax;
        accel_y_sum += imuValues.ay;
        accel_z_sum += imuValues.az;

        ++valid_samples;

        delay(IMU_CALIBRATION_DELAY_MS);
    }

    if (valid_samples < IMU_CALIBRATION_SAMPLES / 2)
    {
       
        return false;
    }

    const float gyro_x_average =
        static_cast<float>(gyro_x_sum / valid_samples);
    const float gyro_y_average =
        static_cast<float>(gyro_y_sum / valid_samples);
    const float gyro_z_average =
        static_cast<float>(gyro_z_sum / valid_samples);

    const float accel_x_average =
        static_cast<float>(accel_x_sum / valid_samples);
    const float accel_y_average =
        static_cast<float>(accel_y_sum / valid_samples);
    const float accel_z_average =
        static_cast<float>(accel_z_sum / valid_samples);

    /*
     * When stationary:
     *
     * expected gyro = 0, 0, 0 rad/s
     * expected accel = 0, 0, +9.80665 m/s²
     *
     * bias = measured average - expected value
     */

    bias.gx = gyro_x_average;
    bias.gy = gyro_y_average;
    bias.gz = gyro_z_average;

    bias.ax = accel_x_average;
    bias.ay = accel_y_average;
    bias.az = accel_z_average - GRAVITY_MPS2;

    /*
    Serial.println("IMU calibration complete.");

    Serial.printf(
        "Gyro bias [rad/s]: x=%.6f y=%.6f z=%.6f\n",
        bias.gyro_x_rad_s,
        bias.gyro_y_rad_s,
        bias.gyro_z_rad_s);

    Serial.printf(
        "Accel bias [m/s^2]: x=%.6f y=%.6f z=%.6f\n",
        bias.accel_x_m_s2,
        bias.accel_y_m_s2,
        bias.accel_z_m_s2);

    */

    return true;
}


void initImu()
{

    Wire.begin(RoverPins::SDA_PIN, RoverPins::SCL_PIN);
    Wire.setClock(400000);

    if(!initializeBMI088()){
        return;
    }
    delay(1000);

    updateImuData();
    if(!calibrateImu(ImuBias)){
        Serial.println("IMU calibration failed.");
    }

}



bool updateImuData()
{
    uint8_t accelData[6];
    uint8_t gyroData[6];

    bool accelOk =
        readRegisters(ACC_ADDRESS, ACC_DATA, accelData, sizeof(accelData));

    bool gyroOk =
        readRegisters(GYRO_ADDRESS, GYRO_DATA, gyroData, sizeof(gyroData));

    if (!accelOk || !gyroOk) {

        return false;
    }

    int16_t accelRawX = combineBytes(accelData[0], accelData[1]);
    int16_t accelRawY = combineBytes(accelData[2], accelData[3]);
    int16_t accelRawZ = combineBytes(accelData[4], accelData[5]);

    int16_t gyroRawX = combineBytes(gyroData[0], gyroData[1]);
    int16_t gyroRawY = combineBytes(gyroData[2], gyroData[3]);
    int16_t gyroRawZ = combineBytes(gyroData[4], gyroData[5]);

    // Accelerometer is configured for ±3 g
    constexpr float ACC_SCALE_G_PER_LSB =
        3.0f / 32768.0f;
    // Gyroscope is configured for ±250 degrees/second
    constexpr float GYRO_SCALE_DPS_PER_LSB =
        250.0f / 32768.0f;

    imuValues.ax =
        accelRawX * ACC_SCALE_G_PER_LSB * GRAVITY_MPS2;
    imuValues.ay =
        accelRawY * ACC_SCALE_G_PER_LSB * GRAVITY_MPS2;
    imuValues.az =
        accelRawZ * ACC_SCALE_G_PER_LSB * GRAVITY_MPS2;

    imuValues.gx =
        gyroRawX * GYRO_SCALE_DPS_PER_LSB * DEG_TO_RAD;
    imuValues.gy =
        gyroRawY * GYRO_SCALE_DPS_PER_LSB * DEG_TO_RAD;
    imuValues.gz =
        gyroRawZ * GYRO_SCALE_DPS_PER_LSB * DEG_TO_RAD;

    return true;

    /*
    float accelerationMagnitude =
        sqrtf(ax * ax + ay * ay + az * az);

    Serial.printf(
        "Accel[g] X:%7.3f Y:%7.3f Z:%7.3f | "
        "Magnitude:%6.3f | "
        "Gyro[dps] X:%8.2f Y:%8.2f Z:%8.2f\n",
        ax, ay, az,
        accelerationMagnitude,
        gx, gy, gz
    );

    */
   
}
//need to return angular velocity and linear_acceleration. 





//need to calibrate to elimate zero error. This should be done once, then a global variable that elimates the error before sending up to callback function. 
//probably also high pass filter it somewhat? or maybe that should be done upstream. 
IMUdata calibratedImuData(){
    calibratedImuValues.ax = imuValues.ax - ImuBias.ax;
    calibratedImuValues.ay = imuValues.ay - ImuBias.ay;
    calibratedImuValues.az = imuValues.az - ImuBias.az;

    calibratedImuValues.gx = imuValues.gx - ImuBias.gx;
    calibratedImuValues.gy = imuValues.gy - ImuBias.gy;
    calibratedImuValues.gz = imuValues.gz - ImuBias.gz;

    return calibratedImuValues;
}
