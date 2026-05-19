#include <pio.h>
#include "target.h"
#include "gpio_control.h"

void ugc_pins_init(void) {
    // Set all pins to a safe power-saving state, eg output low to save power and avoid floating inputs. 
    // Should be done before any other init. So that it can be overridden.
    mcu_jtag_disable();

    // Unused pins are set to output low to save power and avoid floating inputs.
    pio_config_set(PB14_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PB5_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA31_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA29_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA27_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA26_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA25_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA24_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA18_PIO, PIO_OUTPUT_LOW);
    pio_config_set(PA5_PIO, PIO_OUTPUT_LOW);

    // Output pins set to whatever default state is that corresponds to "off"
    pio_config_set(LEDTAPE_PIO, PIO_OUTPUT_LOW);
    pio_config_set(RADIO_POWER_EN, PIO_OUTPUT_LOW);
    pio_config_set(ACC_POWER_EN, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_LEFT_F_PWM_PIO, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_LEFT_R_PWM_PIO, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_RIGHT_F_PWM_PIO, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_RIGHT_R_PWM_PIO, PIO_OUTPUT_LOW);
    pio_config_set(MOTOR_NSLEEP, PIO_OUTPUT_LOW);
    pio_config_set(LED_STATUS_PIO, PIO_OUTPUT_HIGH); // Active low so set to high to be off.
    pio_config_set(LED_ERROR_PIO, PIO_OUTPUT_HIGH); // Active low so set to high to be off.
    pio_config_set(PWMH3, PIO_OUTPUT_LOW); // SCK
    pio_config_set(BUMPER_SW, PIO_OUTPUT_LOW);
    // pio_config_set(PA14_PIO, PIO_OUTPUT_LOW); // SCK
    // pio_config_set(PA13_PIO, PIO_OUTPUT_LOW); // MOSI
    // pio_config_set(RADIO_CS_PIO, PIO_OUTPUT_HIGH); // technically NCS so active low
    // pio_config_set(RADIO_CE_PIO, PIO_OUTPUT_LOW);

    // These inputs can be driven low since they are connected to gnd anyway.
    pio_config_set(BUMPER_SW, PIO_OUTPUT_LOW);
    pio_config_set(BUTTON_PIO, PIO_OUTPUT_LOW);
    pio_config_set(RADIO_FREQ_1, PIO_OUTPUT_LOW);
    pio_config_set(RADIO_FREQ_2, PIO_OUTPUT_LOW);
    pio_config_set(RADIO_FREQ_3, PIO_OUTPUT_LOW);
    pio_config_set(RADIO_FREQ_4, PIO_OUTPUT_LOW);

    // Inputs set to floating input to save power and avoid driving issues with pull-resistors.
    pio_config_set(USB_VBUS_PIO, PIO_INPUT);
    pio_config_set(ANALOG_AD7, PIO_INPUT);
    pio_config_set(ANALOG_AD8, PIO_INPUT);
    pio_config_set(VBAT_SENSE, PIO_INPUT);
    // the SCL and SDA pins too maybe?
    // pio_config_set(SCL_PIO, PIO_INPUT);
    // pio_config_set(SDA_PIO, PIO_INPUT);
    // pio_config_set(RADIO_IRQ_PIO, PIO_INPUT);
    // pio_config_set(PA12_PIO, PIO_INPUT); // This is MISO, its just not named since its part of spi.
}

/* Configures LED pios to outputs and turns LEDs off*/
void ugc_led_init(void) {
    pio_config_set(LED_STATUS_PIO, PIO_OUTPUT_HIGH);
    pio_config_set(LED_ERROR_PIO, PIO_OUTPUT_HIGH);
}

void ugc_set_green_led(bool on) {
    // for output_low being on
    pio_config_set(LED_STATUS_PIO, on ? PIO_OUTPUT_LOW : PIO_OUTPUT_HIGH); 
}

void ugc_toggle_green_led(void) {
    pio_output_toggle(LED_STATUS_PIO);
}

void ugc_set_red_led(bool on) {
    // for output_low being on
    pio_config_set(LED_ERROR_PIO, on ? PIO_OUTPUT_LOW : PIO_OUTPUT_HIGH); 
}

void ugc_toggle_red_led(void) {
    pio_output_toggle(LED_ERROR_PIO);
}