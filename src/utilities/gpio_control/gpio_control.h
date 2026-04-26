/** @file   gpio_control.h
    @author Ben McKeown
    @date   26/4/2026
    @brief  abstracts basic gpio control, such as LED control and buttons.
*/
#ifndef GPIO_CONTROL_H
#define GPIO_CONTROL_H

void led_init(void);

void set_green_led(bool on);

#endif /* GPIO_CONTROL_H  */
