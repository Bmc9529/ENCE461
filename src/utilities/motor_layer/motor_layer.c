/** @file   gpio_control.h
    @author Ben McKeown
    @date   26/4/2026
    @brief  abstracts basic motor pwm control.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/

#include "motor_layer.h"
#include "pwm.h"
#include "pio.h"
#include "delay.h"

#include "panic.h"

// If you are using PWM to drive a motor you will need
// to choose a lower frequency!
#define PWM_FREQ_HZ 5e3  //50khz max?

#define MOTOR_DEADBAND 35 // Duty cycle below which the motor does not reliably move, as a percentage.
#define MOTOR_SLEW_DUTY_PER_S 800 // Maximum change in duty percent per second (slew rate)

static const pwm_cfg_t pwm_left_forward_cfg = {
    .pio = MOTOR_LEFT_F_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 0),
    .align = PWM_ALIGN_LEFT, // PWM_ALIGN_CENTRE halves the frequency
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW // Not for low pwm or 0 duty, purely for when you pwm_channel_stop 
};

static const pwm_cfg_t pwm_left_reverse_cfg = {
    .pio = MOTOR_LEFT_R_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 0),
    .align = PWM_ALIGN_LEFT, // PWM_ALIGN_CENTRE halves the frequency
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW 
};

static const pwm_cfg_t pwm_right_forward_cfg = {
    .pio = MOTOR_RIGHT_F_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 0),
    .align = PWM_ALIGN_LEFT,
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW
};

static const pwm_cfg_t pwm_right_reverse_cfg = {
    .pio = MOTOR_RIGHT_R_PWM_PIO,
    .period = PWM_PERIOD_DIVISOR (PWM_FREQ_HZ),
    .duty = PWM_DUTY_DIVISOR (PWM_FREQ_HZ, 0),
    .align = PWM_ALIGN_LEFT,
    .polarity = PWM_POLARITY_HIGH,
    .stop_state = PIO_OUTPUT_LOW
};

static pwm_t pwm_left, pwm_right = {0}; // Initialise to null so we can check if they have been init.
bool left_forward, right_forward = true; // Keep track of the direction so we can rebind to the correct pwm_cfg when changing duty cycle.

static int8_t target_duty_left, target_duty_right = 0; // Keep track of the duty cycle so we can reapply it when changing direction. Not strictly needed since we set it to 0 on stop, but just in case we want to add a sleep mode where we stop the motors but keep the pwm running or something.
static int8_t current_duty_left, current_duty_right = 0; 
static uint16_t motor_task_rate_hz = 0;

/* a call to start the motors will still be needed */
void uml_motors_init(uint16_t task_rate_hz) {
    motor_task_rate_hz = task_rate_hz;
    left_forward = true;
    right_forward = true;
    pwm_left = pwm_init (&pwm_left_forward_cfg);
    if (! pwm_left)
        panic_message("Failed to init left motor PWM", PANIC_LEVEL_ERROR);

    pwm_right = pwm_init (&pwm_right_forward_cfg);
    if (! pwm_right)
        panic_message("Failed to init right motor PWM", PANIC_LEVEL_ERROR);

    pio_config_set(MOTOR_LEFT_R_PWM_PIO, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_RIGHT_R_PWM_PIO, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_NSLEEP, PIO_OUTPUT_HIGH); // Send wake command to motor driver IC
}

void uml_motors_start(void) {
    // You still have to use channel mask for one channel, otherwise pwm_start()
    pwm_channels_start (pwm_channel_mask (pwm_left) | pwm_channel_mask (pwm_right)); 
}

/* Disengages the PWM pins and forces them low*/
void uml_motors_stop(void) {
    // Sets duty to 0 before stopping so that on start the motors dont continue.
    target_duty_left = 0;
    target_duty_right = 0;
    pwm_duty_ppt_set(pwm_left, 0);
    pwm_duty_ppt_set(pwm_right, 0);
    current_duty_left = 0;
    current_duty_right = 0;
    left_forward = true;
    right_forward = true;
    pwm_channels_stop (pwm_channel_mask (pwm_left) | pwm_channel_mask (pwm_right)); 
}


/* Switching to same direction almost consistently 2.75us, switching direction
 * as low as 10s (think 12 was the lowest) of us high as 100us, mostly seemed to be 30-40us*/ 

/* Sets the left and right motor to forward or reverse and sets the duty cycle 0-100 */
void _uml_set_motor(bool left, bool forward, unsigned duty_percent) {
    const pwm_cfg_t *cfg;

    duty_percent = duty_percent > 100 ? 100 : duty_percent; // Cap duty cycle at 100%
    duty_percent *= 10; // Scale duty cycle to 0-1000 for duty_ppt
    
    if (left) {
        if (forward != left_forward) {
            /* Stop PWM first so old pin goes to stop_state before rebind.  */
            pwm_stop (pwm_left);

            if (forward) {
                pio_config_set (MOTOR_LEFT_R_PWM_PIO, PIO_OUTPUT_LOW);
                cfg = &pwm_left_forward_cfg;
            } else {
                pio_config_set (MOTOR_LEFT_F_PWM_PIO, PIO_OUTPUT_LOW);
                cfg = &pwm_left_reverse_cfg;
            }

            pwm_left = pwm_init (cfg);
            if (! pwm_left)
                panic_message("Failed to init left motor PWM (dir)", PANIC_LEVEL_ERROR);

            pwm_duty_ppt_set(pwm_left, duty_percent);
            pwm_start (pwm_left);

            left_forward = forward;
        } else {
            pwm_duty_ppt_set(pwm_left, duty_percent);
        }

    } else {

        if (forward != right_forward) {
            /* Stop PWM first so old pin goes to stop_state before rebind.  */
            pwm_stop (pwm_right);

            if (forward) {
                pio_config_set (MOTOR_RIGHT_R_PWM_PIO, PIO_OUTPUT_LOW);
                cfg = &pwm_right_forward_cfg;
            } else {
                pio_config_set (MOTOR_RIGHT_F_PWM_PIO, PIO_OUTPUT_LOW);
                cfg = &pwm_right_reverse_cfg;
            }

            pwm_right = pwm_init (cfg);
            if (! pwm_right)
                panic_message("Failed to init right motor PWM (dir)", PANIC_LEVEL_ERROR);

            pwm_duty_ppt_set(pwm_right, duty_percent);
            pwm_start (pwm_right);

            right_forward = forward;
        } else {
            pwm_duty_ppt_set(pwm_right, duty_percent);
        }
    }
}

void uml_set_motor_target(bool left, int8_t duty_percent) {
    if (duty_percent > 100)
        duty_percent = 100;
    if (duty_percent < -100)
        duty_percent = -100;

    if (left) {
        target_duty_left = duty_percent;
    } else {
        target_duty_right = duty_percent;
    }
}


// has a set point that its targetting enables control like ramping and deadband compensation.
void uml_motor_task(void) {
    if (motor_task_rate_hz == 0)
        return;

    // Compute maximum change per tick (duty percent per task call)
    int32_t max_delta = (int32_t)MOTOR_SLEW_DUTY_PER_S / (int32_t)motor_task_rate_hz;
    if (max_delta <= 0)
        max_delta = 1; // ensure progress even if rate is high

    // Helper lambda-style macros
    #define APPLY_RAMP(cur, tgt) do { \
        if ((cur) < (tgt)) { \
            int32_t diff = (tgt) - (cur); \
            (cur) += (diff > max_delta) ? max_delta : (int32_t)diff; \
        } else if ((cur) > (tgt)) { \
            int32_t diff = (cur) - (tgt); \
            (cur) -= (diff > max_delta) ? max_delta : (int32_t)diff; \
        } \
    } while (0)

    APPLY_RAMP(current_duty_left, target_duty_left);
    APPLY_RAMP(current_duty_right, target_duty_right);

    // Apply deadband and call the lower-level setter
    // Left motor: remap small magnitudes into MOTOR_DEADBAND..100 space
    {
        int32_t cur = current_duty_left;
        bool forward = cur >= 0;
        int32_t mag = cur >= 0 ? cur : -cur;
        uint8_t duty_apply = 0;
        if (mag == 0) {
            duty_apply = 0;
        } else {
            /* remap 1..100 -> MOTOR_DEADBAND..100 (integer math, rounded) */
            uint32_t remapped = (uint32_t)MOTOR_DEADBAND + (uint32_t)(mag * (100 - MOTOR_DEADBAND) + 50) / 100;
            if (remapped > 100) remapped = 100;
            duty_apply = (uint8_t)remapped;
        }
        _uml_set_motor(true, forward, duty_apply);
    }

    // Right motor: remap small magnitudes into MOTOR_DEADBAND..100 space
    {
        int32_t cur = current_duty_right;
        bool forward = cur >= 0;
        int32_t mag = cur >= 0 ? cur : -cur;
        uint8_t duty_apply = 0;
        if (mag == 0) {
            duty_apply = 0;
        } else {
            /* remap 1..100 -> MOTOR_DEADBAND..100 (integer math, rounded) */
            uint32_t remapped = (uint32_t)MOTOR_DEADBAND + (uint32_t)(mag * (100 - MOTOR_DEADBAND) + 50) / 100;
            if (remapped > 100) remapped = 100;
            duty_apply = (uint8_t)remapped;
        }
        _uml_set_motor(false, forward, duty_apply);
    }

    #undef APPLY_RAMP
}

/* Stops the PWM signals and sends sleep command to motor driver IC */
void uml_motors_sleep(bool sleep) {
    if (sleep) {
        uml_motors_stop();
        pwm_shutdown();
        pio_config_set(MOTOR_NSLEEP, PIO_OUTPUT_LOW); // Send sleep command to motor driver IC
    } else {
        pio_config_set(MOTOR_NSLEEP, PIO_OUTPUT_HIGH); // Send wake command to motor driver IC
        uml_motors_init(motor_task_rate_hz); // The init handles turning the clock back on for pwm.
        delay_ms(10); // Delay to allow the motor driver IC to wake up before sending PWM signals
        uml_motors_start();
    }
}