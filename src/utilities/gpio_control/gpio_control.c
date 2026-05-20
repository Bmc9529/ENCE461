#include <pio.h>
#include "target.h"
#include "gpio_control.h"
#include "ledbuffer.h"

#define NUM_LEDS 15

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

void ugc_set_power_accessories(bool on) {
    pio_config_set(ACC_POWER_EN, on ? PIO_OUTPUT_HIGH : PIO_OUTPUT_LOW);
}

void ugc_set_power_radio(bool on) {
    pio_config_set(RADIO_POWER_EN, on ? PIO_OUTPUT_HIGH : PIO_OUTPUT_LOW);
}

static ledbuffer_t *leds;
static led_mode_t led_mode = LED_MODE_RAINBOW;

// Helper: wheel color map (0-255) -> RGB
static void
wheel(uint8_t pos, uint8_t *r, uint8_t *g, uint8_t *b)
{
    if (pos < 85) {
        *r = pos * 3;
        *g = 255 - pos * 3;
        *b = 0;
    } else if (pos < 170) {
        pos -= 85;
        *r = 255 - pos * 3;
        *g = 0;
        *b = pos * 3;
    } else {
        pos -= 170;
        *r = 0;
        *g = pos * 3;
        *b = 255 - pos * 3;
    }
}

static void
fill_rainbow(void)
{
    int i;
    for (i = 0; i < NUM_LEDS; ++i) {
        uint8_t pos = (uint8_t)((i * 256) / NUM_LEDS);
        uint8_t r, g, b;
        wheel(pos, &r, &g, &b);
        ledbuffer_set(leds, i, r, g, b);
    }
}

static void
fill_red(void)
{
    int i;
    for (i = 0; i < NUM_LEDS; ++i) {
        ledbuffer_set(leds, i, 255, 0, 0);
    }
}

void led_tape_init(void) {
    mcu_jtag_disable();
    leds = ledbuffer_init (LEDTAPE_PIO, NUM_LEDS);
    ledbuffer_clear(leds);
    ledbuffer_write(leds);


    // Initialize buffer according to current mode
    if (led_mode == LED_MODE_RAINBOW)
        fill_rainbow();
    else
        fill_red();
    ledbuffer_write(leds);
}

void led_tape_task(void) {
    if (!leds)
        return;

    if (led_mode == LED_MODE_RAINBOW) {
        ledbuffer_write(leds);
        ledbuffer_advance(leds, 1);
    } else { // LED_MODE_RED
        // ensure buffer is red (idempotent)
        fill_red();
        ledbuffer_write(leds);
    }
}

void led_tape_set_mode(led_mode_t mode)
{
    if (led_mode == mode)
        return;

    led_mode = mode;
    if (!leds)
        return;

    ledbuffer_clear(leds);
    ledbuffer_write(leds);
    if (led_mode == LED_MODE_RAINBOW) {
        fill_rainbow();
    } else if (led_mode == LED_MODE_RED) {
        fill_red();
    }
    else {
        ledbuffer_clear(leds);
        ledbuffer_write(leds);
        pio_config_set(LEDTAPE_PIO, PIO_OUTPUT_LOW); // turn off power to led tape to save power since its off.
        return;
    }
    ledbuffer_write(leds);
}

void led_tape_set_mode_rainbow(void)
{
    led_tape_set_mode(LED_MODE_RAINBOW);
}

void led_tape_set_mode_red(void)
{
    led_tape_set_mode(LED_MODE_RED);
}

void led_tape_set_mode_off(void) {
    led_tape_set_mode(LED_MODE_OFF);
}


led_mode_t led_tape_get_mode(void)
{
    return led_mode;
}