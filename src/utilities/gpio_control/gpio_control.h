/** @file   gpio_control.h
    @author Ben McKeown
    @date   26/4/2026
    @brief  abstracts basic gpio control, such as LED control and buttons.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef GPIO_CONTROL_H
#define GPIO_CONTROL_H

void ugc_pins_init(void);

void ugc_led_init(void);

void ugc_set_green_led(bool on);

void ugc_toggle_green_led(void);

void ugc_set_red_led(bool on);

void ugc_toggle_red_led(void);

void ugc_set_power_accessories(bool on);

void ugc_set_power_radio(bool on);

void ugc_set_power_motors(bool on);

#endif /* GPIO_CONTROL_H  */
