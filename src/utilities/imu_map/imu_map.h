#ifndef IMU_MAP_H
#define IMU_MAP_H

#include <stdint.h>

#define XAXIS_MAX             50
#define XAXIS_MIN            -180
#define XAXIS_HIGH_DEADZONE    15   // was 60 — triggers forward sooner
#define XAXIS_LOW_DEADZONE    -120

#define YAXIS_MAX             90
#define YAXIS_MIN            -90
#define YAXIS_HIGH_DEADZONE   10   // was 90 — need more tilt before turning
#define YAXIS_LOW_DEADZONE   -10

/** Map raw X-axis reading to duty cycle in [-100, 100]. Zero in deadzone. **/
int16_t map_imu_duty_x(int16_t x_coord);

/** Map raw Y-axis reading to duty cycle in [-100, 100]. Zero in deadzone. **/
int16_t map_imu_duty_y(int16_t y_coord);

#endif /* IMU_MAP_H */