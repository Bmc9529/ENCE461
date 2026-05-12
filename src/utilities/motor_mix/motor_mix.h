#ifndef MOTOR_MIX_H
#define MOTOR_MIX_H

#include <stdint.h>

typedef struct {
    int8_t motor_r;
    int8_t motor_l;
} Motor;

/**
 * Convert forward/back (x) and turn (y) duty cycles into clamped
 * left and right motor demands.
 *
 * @param x  Forward/backward duty cycle [-100, 100].
 * @param y  Turn duty cycle             [-100, 100].
 * @return   Motor struct with clamped left and right demands.
 */
Motor imu_duty_to_lr(int16_t x, int16_t y);

#endif /* MOTOR_MIX_H */
