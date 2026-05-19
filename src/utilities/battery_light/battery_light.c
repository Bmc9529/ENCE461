
#include "battery_light.h"


static adc_t adc;
#define VREF_MV       3300u
#define THRESHOLD_MV  2000u
#define ADC_BITS      12
#define ADC_MAX       ((1u << ADC_BITS) - 1u)
#define THRESHOLD_RAW (ADC_MAX * THRESHOLD_MV / VREF_MV)

void bat_light_int(void) {

    const adc_cfg_t adc_cfg = {
        .bits            = ADC_BITS,
        .channel         = 0,
        .channels        = 0,
        .clock_speed_kHz = 1000,
        .trigger         = ADC_TRIGGER_SW,
    };
    adc = adc_init (&adc_cfg);

}

bool check_battery(void){
    adc_sample_t sample;
    uint32_t voltage_mv;
    adc_read(adc, &sample, sizeof(sample));
    voltage_mv = (sample * VREF_MV) / ADC_MAX;
    //printf("ADC raw: %u  Voltage: %u mV\n", (unsigned)sample, (unsigned)voltage_mv);
    bool thing = voltage_mv < THRESHOLD_MV;
    //printf("voltage_mv = %ld, THRESHOLD_MV = %d\n", voltage_mv, THRESHOLD_MV);
    //printf("%d\n", thing);
    if (thing) {
        pio_output_toggle (LED_ERROR_R_PIO);
    }
    else {
        pio_output_high (LED_ERROR_R_PIO);
    }
    return (thing);
}