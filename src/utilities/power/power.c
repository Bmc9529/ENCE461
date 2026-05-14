#include "target.h"
#include "gpio_control.h"
#include "power.h"
#include "adc.h"
#include "panic.h"

#define SAMPLE_LOW 2000
#define SAMPLE_HIGH 3000

void up_battery_detect_init(void) {
    /* Route pin to ADC (peripheral A) and initialise ADC on AD0. */
    pio_config_set(VBAT_SENSE, PIO_PERIPH_A);

    static const adc_cfg_t adc_cfg = {
        .bits = 12,
        .channel = BIT(ADC_CHANNEL_0),
        .trigger = ADC_TRIGGER_SW,
        .clock_speed_kHz = 1000
    };

    if (!adc_init(&adc_cfg)) {
        panic_message("Fail init ADC", PANIC_LEVEL_WARNING);
    }
}

void up_battery_detect_task(void) {
    /* Example: blocking read of one sample from AD0 */
    adc_sample_t sample;
    adc_t adc = adc_init(NULL); /* safe: returns existing device if already inited */
    if (adc)
    {
        adc_read(adc, &sample, sizeof(sample));
        printf("sample: %u\r\n", sample);
        if (sample < SAMPLE_LOW) {
            printf("Battery level low\r\n");
        } else if (sample <= SAMPLE_HIGH) {
            printf("Battery level normal\r\n");
        } else {
            printf("Battery level high\r\n");
        }
    }
}
