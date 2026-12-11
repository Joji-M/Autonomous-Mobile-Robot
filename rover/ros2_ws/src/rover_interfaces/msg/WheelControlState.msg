# WheelControlState.msg
#
# Wheel order:
# [0] Front Left
# [1] Front Right
# [2] Back Left
# [3] Back Right

builtin_interfaces/Time stamp

float32[4] target_velocity      # rad/s
float32[4] measured_velocity    # rad/s
float32[4] velocity_error       # rad/s
int16[4] pwm                    # -255 to 255