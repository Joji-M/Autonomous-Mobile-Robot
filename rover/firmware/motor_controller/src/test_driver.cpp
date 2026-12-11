


// ==============================
// Kp tuning test configuration
// ==============================
/*
constexpr float KI_TEST_VALUES[] = {
    0.0f,
    .25f,
    .5f,
    1.0f,
    2.0f
};


constexpr float KI_TEST_VALUES[] = {
    0.0f,
    .05f,
    .1f,
    .15f,
    .20f
};

constexpr size_t NUM_KP_TESTS =
    sizeof(KI_TEST_VALUES) / sizeof(KI_TEST_VALUES[0]);

constexpr float TEST_TARGET_RAD_S = 8.0f;

constexpr uint32_t TEST_RUN_TIME_MS = 10000;
constexpr uint32_t TEST_PAUSE_TIME_MS = 10000;


// kp must NOT be constexpr anymore
float kp = 8.0f;
float ki = 0.0f;


enum class KiTestState
{
    START_TEST,
    RUNNING,
    PAUSE,
    FINISHED
};

KiTestState ki_test_state = KiTestState::START_TEST;

size_t ki_test_index = 0;

uint32_t ki_test_state_start_ms = 0;

bool kp_test_active = false;

void updateKpTest()
{
    if (!kp_test_active)
    {
        return;
    }
    const uint32_t now_ms = millis();

    switch (ki_test_state)
    {
        case KiTestState::START_TEST:
        {
            // Set the next Kp
            ki = KI_TEST_VALUES[ki_test_index];

            // Command all wheels to the same target velocity
            target_velocities.front_left  = TEST_TARGET_RAD_S;
            target_velocities.front_right = TEST_TARGET_RAD_S;
            target_velocities.back_left   = TEST_TARGET_RAD_S;
            target_velocities.back_right  = TEST_TARGET_RAD_S;

            ki_test_state_start_ms = now_ms;

            ki_test_state = KiTestState::RUNNING;

            break;
        }

        case KiTestState::RUNNING:
        {
            if (now_ms - ki_test_state_start_ms >= TEST_RUN_TIME_MS)
            {
                // Stop all wheels
                target_velocities.front_left  = 0.0f;
                target_velocities.front_right = 0.0f;
                target_velocities.back_left   = 0.0f;
                target_velocities.back_right  = 0.0f;

                ki_test_state_start_ms = now_ms;

                ki_test_state = KiTestState::PAUSE;
            }

            break;
        }

        case KiTestState::PAUSE:
        {
            if (now_ms - ki_test_state_start_ms >= TEST_PAUSE_TIME_MS)
            {
                ki_test_index++;

                if (ki_test_index >= NUM_KP_TESTS)
                {
                    ki_test_state = KiTestState::FINISHED;
                }
                else
                {
                    ki_test_state = KiTestState::START_TEST;
                }
            }

            break;
        }

        case KiTestState::FINISHED:
        {
            // Make absolutely sure targets remain zero
            target_velocities.front_left  = 0.0f;
            target_velocities.front_right = 0.0f;
            target_velocities.back_left   = 0.0f;
            target_velocities.back_right  = 0.0f;

            kp_test_active = false;
        
            break;

        }
    }
}

float getKpTemp(){
    return kp;
}
float getKiTemp(){
    return ki;
}
void setKp_test_active_true(){
    kp_test_active = true;
}
*/




/*
void testingVelocityPerPWMTest(){
    if (!pwm_test_active)
    {
        return;
    }
    else{
        //
        const int pwm = 255;
        const unsigned long now = millis();
        const float normalized_command =
        static_cast<float>(pwm) / 255.0f;
        current_test_pwm = pwm;

        setMotorFL(normalized_command);
        setMotorFR(normalized_command);
        setMotorBL(normalized_command);
        setMotorBR(normalized_command);

    }
    

}

void updatePwmTest()
{
    if (!pwm_test_active)
    {
        return;
    }

    const unsigned long now = millis();

    if (!pwm_test_stopping)
    {
        const int pwm = PWM_TEST_VALUES[pwm_test_index];
        current_test_pwm = PWM_TEST_VALUES[pwm_test_index];

        const float normalized_command =
            static_cast<float>(pwm) / 255.0f;

        setMotorFL(normalized_command);
        setMotorFR(normalized_command);
        setMotorBL(normalized_command);
        setMotorBR(normalized_command);

        if (now - pwm_test_start_ms >= TEST_DURATION_MS)
        {
            current_test_pwm = 0;
            stopAllMotors();

            pwm_test_stopping = true;
            pwm_test_start_ms = now;
        }
    }
    else
    {
        if (now - pwm_test_start_ms >= STOP_DURATION_MS)
        {
            pwm_test_index++;

            if (pwm_test_index >= NUM_PWM_TESTS)
            {
                current_test_pwm = 0;
                stopAllMotors();
                pwm_test_active = false;
                return;
            }

            pwm_test_stopping = false;
            pwm_test_start_ms = now;
        }
    }
}
*/

//end test ------------------------

/*

static WheelVelocities target_velocities {};

//test begin ------------------------------
constexpr int PWM_TEST_VALUES[] = {
    50,
    75,
    100,
    125,
    150,
    175,
    200,
    225,
    255
};

constexpr size_t NUM_PWM_TESTS =
    sizeof(PWM_TEST_VALUES) / sizeof(PWM_TEST_VALUES[0]);

constexpr unsigned long TEST_DURATION_MS = 5000;
constexpr unsigned long STOP_DURATION_MS = 10000;

static bool pwm_test_active = false;
static bool pwm_test_stopping = false;

static size_t pwm_test_index = 0;
static unsigned long pwm_test_start_ms = 0;

static int current_test_pwm = 0;

*/