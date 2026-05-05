/** @file   direct_motor_control.h
    @author Ben McKeown
    @date   5/5/2026
    @brief  Functions for direct motor control from usb input.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
    @attention Requires usb_serial_stdio_init() to have been called before use.
*/
#ifndef DIRECT_MOTOR_CONTROL_H
#define DIRECT_MOTOR_CONTROL_H

void udmc_prompt_command (void);

void udmc_process_command (void);


#endif /* DIRECT_MOTOR_CONTROL_H  */
