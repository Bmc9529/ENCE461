#ifndef IMU_LAYER_H
#define IMU_LAYER_H

#include "motor_mix.h"  // Motor typedef

/**
 * Initialise the TWI bus and ADXL345.
 * Calls panic() on failure. Call once during hardware init.
 */
void imu_layer_init(void);

/**
 * Read the accelerometer and compute left/right motor demands.
 * Returns a zeroed Motor if the sensor is not ready or read fails.
 */
Motor imu_layer_read(void);

#endif /* IMU_LAYER_H */
