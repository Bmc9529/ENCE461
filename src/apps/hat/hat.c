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
#include "battery_light.h"

#include "imu_layer.h"
#include "racer_interface.h"

#define PACER_RATE              1000
#define WRITE_RATE              20
#define READ_RATE               500
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE * 5)
#define LED_RATE                30
#define MELODY_LOOPS            2
#define LED_2_RATE              4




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

    bat_light_int();
    
    printf("Entering main loop...\r\n");
    pio_config_set(LED_ERROR_R_PIO,  PIO_OUTPUT_HIGH);
    pio_config_set(LED_STATUS_G_PIO,  PIO_OUTPUT_HIGH);
}


int main(void)
{
    int write_ticks = 0;
    int read_ticks = 10;
    int led_ticks = 0;
    int led_2_ticks = 0;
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
    ledtape_solid(170, 42, 250);  // purple
    ledtape_update();

    init_hardware();



    while (1)
    {
        pacer_wait();
        write_ticks++;
        read_ticks++;
        led_ticks++;
        led_2_ticks++;
        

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
        if (led_2_ticks >= PACER_RATE / LED_2_RATE)
        {        
            check_battery();
            pio_output_toggle(LED_STATUS_G_PIO);
            check_operating_channel();
            led_2_ticks = 0;
        }
    }
}