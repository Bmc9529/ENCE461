#include "motor_mix.h"

static int16_t clamp100(int16_t v)
{
    if (v >  100) return  100;
    if (v < -100) return -100;
    return v;
}

Motor imu_duty_to_lr(int16_t x, int16_t y)
{
    Motor m;
    m.motor_r = (int8_t) clamp100(x - y);
    m.motor_l = (int8_t) clamp100(x + y);
    return m;
}
