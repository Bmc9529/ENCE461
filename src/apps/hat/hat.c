#include "target.h"
#include "pio.h"
#include "pacer.h"
#include "delay.h"
#include "usb_serial.h"
#include "panic.h"
#include "motor_mix.h"
#include "buzzer.h"
#include "led_tape_drive.h"
#include "servo.h"

#include "imu_layer.h"
#include "racer_interface.h"

#define PACER_RATE              1000
#define WRITE_RATE              20
#define READ_RATE               500
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE * 5)
#define LED_RATE                30
#define SERVO_RATE              100     /* Update every 2ms; 180 ticks = 0.36s full sweep */
#define SERVO_STEP              15          
#define MELODY_LOOPS            10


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

    printf("Servo init...");
    servo_init();
    printf("...success\r\n");

    printf("Entering main loop...\r\n");
}


int main(void)
{
    int write_ticks = 0;
    int read_ticks = 10;
    int led_ticks = 0;
    int servo_ticks = 0;
    int scrolling = 0;
    static const uint16_t melody[] = {523, 523, 466, 523, 0, 392, 0, 392, 523, 698, 659, 523, 0, 0, 0, 0};
    static const int NOTE_COUNT = 16;
    static const int note_duration = PACER_RATE / 4;  // ~250ms per note
    int melody_ticks = 0;
    int melody_index = 0;
    int melody_loops = 0;
    int playing_melody = 0;
    int servo_angle = 0;
    int servo_dir = 1;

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
        servo_ticks++;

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

        if (servo_ticks >= PACER_RATE / SERVO_RATE)
        {
            servo_ticks = 0;
        
            servo_angle += servo_dir * SERVO_STEP;
        
            if (servo_angle >= 180)
            {
                servo_angle = 180;
                servo_dir = -1;
            }
            else if (servo_angle <= 0)
            {
                servo_angle = 0;
                servo_dir = 1;
            }
        
            servo_angle_set(servo_angle);
        }
    }
}