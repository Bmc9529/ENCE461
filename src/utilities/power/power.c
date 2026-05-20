#include "target.h"
#include "gpio_control.h"
#include "power.h"
#include "adc.h"
#include "panic.h"
#include "motor_layer.h"


#include "delay.h"
#include "hat_interface.h"
#include "display.h"

// ~2460 5V, 2484 5.1V (5.05-5.06)
#define SAMPLE_LOW 2484 // Think this is 5V
#define SAMPLE_HIGH 2800 // 6V is 2950
#define ALPHA 5 // divide by 100 for proper

static const adc_cfg_t adc_cfg = {
    .bits = 12,
    .channels = BIT (ADC_CHANNEL_0),
    .trigger = ADC_TRIGGER_SW,
    .clock_speed_kHz = 1000
};

static adc_t adc;
static adc_sample_t prev_sample = SAMPLE_HIGH;


void up_battery_detect_init(void) {
    /* Route pin to ADC (peripheral A) and initialise ADC on AD0. */
    pio_config_set(VBAT_SENSE, PIO_INPUT);
    adc = adc_init(&adc_cfg);
    if (!adc) {
        panic_message("Fail init ADC", PANIC_LEVEL_WARNING);
    }
    adc_calibrate(adc);
}

low_power_mode_t up_battery_detect_task(void) {
    /* Example: blocking read of one sample from AD0 */
    adc_sample_t sample;
    adc_read(adc, &sample, sizeof(sample));
    prev_sample = (ALPHA * sample + (100 - ALPHA) * prev_sample) / 100; // simple low-pass filter
    if (prev_sample < SAMPLE_LOW) {
        ugc_toggle_red_led();
        up_low_power_mode(true);
        return LOW_POWER_MODE_ON;
        
    } else if (prev_sample <= SAMPLE_HIGH) {
        ugc_set_red_led(1);
        up_low_power_mode(false);
    } else {
        ugc_set_red_led(0);
        up_low_power_mode(false);

    }
    return LOW_POWER_MODE_OFF;
}

void up_set_high_draw(bool on) {
#if ON_BATTERY    
    uml_motors_sleep(!on);
    if (on) {
        led_tape_set_mode_rainbow();
    } else {
        led_tape_set_mode_off();
    }
    ugc_set_power_accessories(on);
    ugc_set_power_radio(on);
#else
    printf("Battery, High Draw %s\r\n", on ? "on" : "off");
#endif
}

static bool last_low_power_mode = false;
void up_low_power_mode(bool on) {
    
    if (on != last_low_power_mode) {
        up_set_high_draw(!on);
        delay_ms(50);
        if (!on) {
            printf("Comms Starting...\r\n");
            uhi_comms_init();
            delay_ms(50);
            ud_display_init();
            delay_ms(50);
        }
    }
    last_low_power_mode = on;
}

