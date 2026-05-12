#include "imu_map.h"

int16_t map_imu_duty_x(int16_t x_coord)
{
    int16_t result = 0;

    if (x_coord < XAXIS_MIN) {
        result = -100;
    } else if (x_coord < XAXIS_LOW_DEADZONE) {
        result = -100 * (XAXIS_LOW_DEADZONE - x_coord)
                      / (XAXIS_LOW_DEADZONE - XAXIS_MIN);
    } else if (x_coord > XAXIS_MAX) {
        result = 100;
    } else if (x_coord > XAXIS_HIGH_DEADZONE) {
        result = -100 * (XAXIS_HIGH_DEADZONE - x_coord)
                      / (XAXIS_MAX - XAXIS_HIGH_DEADZONE);
    }

    return result;
}

int16_t map_imu_duty_y(int16_t y_coord)
{
    int16_t result = 0;

    if (y_coord < YAXIS_MIN) {
        result = -100;
    } else if (y_coord < YAXIS_LOW_DEADZONE) {
        result = -100 * (YAXIS_LOW_DEADZONE - y_coord)
                      / (YAXIS_LOW_DEADZONE - YAXIS_MIN);
    } else if (y_coord > YAXIS_MAX) {
        result = 100;
    } else if (y_coord > YAXIS_HIGH_DEADZONE) {
        result = -100 * (YAXIS_HIGH_DEADZONE - y_coord)
                      / (YAXIS_MAX - YAXIS_HIGH_DEADZONE);
    }

    return result;
}
