/** @file   gpio_control.h
    @author Ben McKeown
    @date   26/4/2026
    @brief  abstracts basic motor pwm control.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef MOTOR_LAYER_H
#define MOTOR_LAYER_H

#include <stdbool.h>
#include <stdint.h>

/* a call to start the motors will still be needed */
void uml_motors_init(uint16_t task_rate_hz);

void uml_motors_start(void);

/* Disengages the PWM pins and forces them low*/
void uml_motors_stop(void);

/* Sets the left and right motor to forward or reverse and sets the duty cycle 0-100 */
void uml_set_motor_target(bool left, int8_t duty_percent);

/* Stops the PWM signals and sends sleep command to motor driver IC */
void uml_motors_sleep(bool sleep);

/* Periodic motor task: ramps current duty towards target and applies deadband */
void uml_motor_task(void);


#endif /* MOTOR_LAYER_H  */
