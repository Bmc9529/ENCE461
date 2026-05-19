#include "target.h"
#include "pio.h"
#include "pacer.h"
#include "delay.h"
#include "usb_serial.h"
#include "panic.h"
#include "motor_mix.h"
#include "buzzer.h"
#include "led_tape_drive.h"
#include "adc.h"

#include "imu_layer.h"
#include "racer_interface.h"

#define PACER_RATE              1000
#define WRITE_RATE              20
#define READ_RATE               500
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE * 5)
#define LED_RATE                30
#define MELODY_LOOPS            2

// test 
static adc_t adc;
#define VREF_MV       3300u
#define THRESHOLD_MV  2000u
#define ADC_BITS      12
#define ADC_MAX       ((1u << ADC_BITS) - 1u)
#define THRESHOLD_RAW (ADC_MAX * THRESHOLD_MV / VREF_MV)
//


void init_hardware(void)
{
    delay_ms(100);
    pio_config_set(REG_EN_2, PIO_OUTPUT_HIGH);
    pio_config_set(LED_ERROR_R_PIO,  PIO_OUTPUT_LOW);
    pio_output_set(LED_ERROR_R_PIO,  !LED_ACTIVE);
    pio_config_set(LED_STATUS_G_PIO, PIO_OUTPUT_LOW);
    pio_output_set(LED_STATUS_G_PIO, !LED_ACTIVE);

    usb_serial_stdio_init();

    printf("Starting hat controller...\r\n");

    printf("IMU init...");
    imu_layer_init();
    printf("...success\r\n");

    printf("Buzzer init...");
    buzzer_init();
    printf("...success\r\n");

    printf("Radio init...");
    racer_interface_init();
    printf("...success\r\n");

    printf("Pacer init...");
    pacer_init(PACER_RATE);
    printf("...success\r\n");

    printf("Entering main loop...\r\n");
    pio_config_set(LED_ERROR_R_PIO,  PIO_OUTPUT_HIGH);
    // testing below for light read
    const adc_cfg_t adc_cfg = {
        .bits            = ADC_BITS,
        .channel         = 0,
        .channels        = 0,
        .clock_speed_kHz = 1000,
        .trigger         = ADC_TRIGGER_SW,
    };
    adc = adc_init (&adc_cfg);
    pio_config_set (LED_ERROR_R_PIO, PIO_OUTPUT_HIGH);
    static adc_t adc;
    //
}


int main(void)
{
    int write_ticks = 0;
    int read_ticks = 10;
    int led_ticks = 0;
    int scrolling = 0;
    static const uint16_t melody[] = {523, 523, 466, 523, 0, 392, 0, 392, 523, 698, 659, 523, 0, 0, 0, 0};
    static const int NOTE_COUNT = 16;
    static const int note_duration = PACER_RATE / 4;  // ~167ms per note
    int melody_ticks = 0;
    int melody_index = 0;
    int melody_loops = 0;
    int playing_melody = 0;

    //test
    adc_sample_t sample;
    uint32_t voltage_mv;
    //

    ledtape_init();
    ledtape_solid(160, 32, 240);  // purple
    ledtape_update();

    init_hardware();



    while (1)
    {
        pacer_wait();
        write_ticks++;
        read_ticks++;
        led_ticks++;

        if (write_ticks >= PACER_RATE / WRITE_RATE)
        {
            write_ticks = 0;
            Motor controls = imu_layer_read();
            racer_interface_send(controls);
        }

        if (read_ticks >= PACER_RATE / READ_RATE)
        {
            read_ticks = 0;
            uint16_t racer_packet;
            if (racer_interface_receive(&racer_packet))
            {
                scrolling = 1;
                playing_melody = 1;
                melody_index = 0;
                melody_ticks = 0;
                melody_loops = 0;
            }
        }

        if (led_ticks >= PACER_RATE / LED_RATE)
        {
            led_ticks = 0;
            if (scrolling)
                ledtape_scroll();
            else
                ledtape_update();
        }

        if (playing_melody)
        {
            melody_ticks++;
            if (melody_ticks >= note_duration)
            {
                melody_ticks = 0;
                buzzer_play_note(melody[melody_index]);
                melody_index++;
                if (melody_index >= NOTE_COUNT)
                {
                    melody_index = 0;
                    melody_loops++;
                    if (melody_loops >= MELODY_LOOPS)
                    {
                        playing_melody = 0;
                        melody_loops = 0;
                        buzzer_off();
                        scrolling = 0;
                        ledtape_solid(160, 32, 240);
                    }
                }
            }
        }
        adc_read (adc, &sample, sizeof (sample));
        voltage_mv = (sample * VREF_MV) / ADC_MAX;
        printf ("ADC raw: %u  Voltage: %u mV\n", (unsigned)sample, (unsigned)voltage_mv);

        if (voltage_mv < THRESHOLD_MV)
            pio_output_low (LED_ERROR_R_PIO);
        else
            pio_output_high (LED_ERROR_R_PIO);
    }
}