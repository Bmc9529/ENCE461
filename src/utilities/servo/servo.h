/** @file   servo.h
    @brief  Driver for Tower Pro SG90 servo on PWMH1 (PA1)
    @note   50 Hz PWM, 1ms-2ms pulse width for 0-180 degrees
*/
#ifndef SERVO_H
#define SERVO_H

#include "target.h"

/** Initialise servo PWM output on PWM_H_1 (PA1, PWMH1).
    Must be called before any other servo functions.  */
void servo_init(void);

/** Set servo angle.
    @param angle_deg  Desired angle in degrees (0 to 180).  */
void servo_angle_set(int angle_deg);

/** Set servo position directly via pulse width.
    @param pulse_us  Pulse width in microseconds (1000 to 2000).  */
void servo_pulse_set(unsigned int pulse_us);

/** Move servo to centre position (90 degrees).  */
void servo_centre(void);

/** Disable servo PWM output.  */
void servo_off(void);

#endif /* SERVO_H */