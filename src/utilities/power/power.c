#include "target.h"
#include "gpio_control.h"
#include "power.h"
#include "adc.h"
#include "panic.h"

#include <stdio.h>
#include "usb_serial.h"
#include "adc.h"
#include "pacer.h"
#include "panic.h"


#define SAMPLE_LOW 2500
#define SAMPLE_HIGH 3000
#define ALPHA 10 // divide by 100 for proper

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

void up_battery_detect_task(void) {
    /* Example: blocking read of one sample from AD0 */
    adc_sample_t sample;
    adc_read(adc, &sample, sizeof(sample));
    printf("sample: %u\r\n", sample);
    prev_sample = (ALPHA * sample + (100 - ALPHA) * prev_sample) / 100; // simple low-pass filter
    if (prev_sample < SAMPLE_LOW) {
        printf("Battery level low\r\n");
    } else if (prev_sample <= SAMPLE_HIGH) {
        printf("Battery level normal\r\n");
    } else {
        printf("Battery level high\r\n");
    }
}
