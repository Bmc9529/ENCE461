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
#include "mcu_sleep.h"
#include "servo.h"


#include "imu_layer.h"
#include "racer_interface.h"

#define PACER_RATE              1000
#define WRITE_RATE              20
#define READ_RATE               500
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE * 5)
#define LED_RATE                30
#define MELODY_LOOPS            2
#define LED_2_RATE              4
#define SLEEP_DEBOUNCE          0x0 
#define SERVO_RATE              10     /* Update every 2ms; 180 ticks = 0.36s full sweep */
#define SERVO_STEP              15    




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


    bat_light_int();
    
    printf("Entering main loop...\r\n");
    pio_config_set(LED_ERROR_R_PIO,  PIO_OUTPUT_HIGH);
    pio_config_set(LED_STATUS_G_PIO,  PIO_OUTPUT_HIGH);
    pio_config_set(PA30_PIO, PIO_PULLUP);

}


int main(void)
{
    int write_ticks = 0;
    int read_ticks = 10;
    int led_ticks = 0;
    int led_2_ticks = 0;
    int servo_ticks = 0;
    int scrolling = 0;
    static const uint16_t melody[] = {523, 523, 466, 523, 0, 392, 0, 392, 523, 698, 659, 523, 0, 0, 0, 0};
    static const int NOTE_COUNT = 16;
    static const int note_duration = PACER_RATE / 4;  // ~167ms per note
    int melody_ticks = 0;
    int melody_index = 0;
    int melody_loops = 0;
    int playing_melody = 0;
    int servo_angle = 0;
    int servo_dir = 1;


    //test
    adc_sample_t sample;
    uint32_t voltage_mv;
    //

    ledtape_init();
    ledtape_solid(170, 42, 250);  // purple
    ledtape_update();

    init_hardware();
    bool battery_is_low = 0;

    static const mcu_sleep_wakeup_t sleep_wakeups[] = {
        { .pio = PA30_PIO, .active_high = false }
    };
    
    static const mcu_sleep_cfg_t sleep_cfg = {
        .mode        = MCU_SLEEP_MODE_BACKUP,
        .wakeups     = sleep_wakeups,
        .num_wakeups = 1,
        .debounce    = SLEEP_DEBOUNCE
    };


    while (1)
    {
        if (SUPC->SUPC_SR & SUPC_SR_WKUPIS11_EN)  // PA30 = WKUP11
        {
            // Woke from backup — skip startup lights or show different colour
            ledtape_init();
            ledtape_solid(0, 255, 0);  // green = woke from sleep
            ledtape_update();
            pio_config_set(PA30_PIO, PIO_PULLUP);
            while (!pio_input_get(PA30_PIO));  // wait for release
            delay_ms(50);            
        }
        pacer_wait();
        write_ticks++;
        read_ticks++;
        led_ticks++;
        led_2_ticks++;
        servo_ticks++;
        //printf("main loop %d\n", read_ticks);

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
            if (!battery_is_low  && !playing_melody) {
                //uint8_t r, g, b;
                //ledtape_get_colour(&r, &g, &b);
                if (scrolling) {
                    ledtape_scroll();
                    //ledtape_update();
                }
                else //if (r != 170 || g !=42 || b != 250)
                {
                    ledtape_solid(170, 42, 250);
                    ledtape_update();
                }
            }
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
                        servo_angle = 0;        // ADD THIS
                        servo_angle_set(0);     // ADD THIS
                        servo_dir = 1;          // ADD THIS
                    }
                }
            }
        }
        if (led_2_ticks >= PACER_RATE / LED_2_RATE)
        {       
            battery_is_low = check_battery();
            if (battery_is_low) {
                ledtape_solid(0, 0, 0);   
                ledtape_update();
            } 
            pio_output_toggle(LED_STATUS_G_PIO);
            check_operating_channel();
            led_2_ticks = 0;
        }
        
        if (!pio_input_get(PA30_PIO))
        {
            delay_ms(20);  // debounce
            if (!pio_input_get(PA30_PIO))  // confirm still pressed
            {
                printf("Sleep triggered!\r\n");
                buzzer_off();
                pio_output_set(LED_ERROR_R_PIO,  !LED_ACTIVE);
                pio_output_set(LED_STATUS_G_PIO, !LED_ACTIVE);
                
                while (!pio_input_get(PA30_PIO));  // wait for release
                delay_ms(500);
                ledtape_solid(0, 0, 0);   
                ledtape_update();
                mcu_sleep(&sleep_cfg);
            }
        }

        if (servo_ticks >= PACER_RATE / SERVO_RATE)
        {
            servo_ticks = 0;

            if (!battery_is_low  && playing_melody)  // <-- add this gate
            {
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
}