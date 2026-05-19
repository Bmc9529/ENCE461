
#include "target.h"
#include "pio.h"
#include "pacer.h"
#include "delay.h"
#include "usb_serial.h"
#include "panic.h"
#include "motor_mix.h"
#include "buzzer.h"
#include "adc.h"

#include "imu_layer.h"
#include "racer_interface.h"

#define PACER_RATE              1000
#define WRITE_RATE              20
#define READ_RATE               500
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE * 5)  // Re-check channel every 5 s


void init_hardware(void)
{
    delay_ms(100);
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
}


int main(void)
{
    int write_ticks = 0;
    int read_ticks = 10;

    init_hardware();

    while (1)
    {
        pacer_wait();
        write_ticks++;
        read_ticks++;
    
        
        if (write_ticks >= PACER_RATE / WRITE_RATE)
        {
            write_ticks = 0;
    
            Motor controls = imu_layer_read(); //idk about why that is greyed out
            racer_interface_send(controls);

        }
        if (read_ticks >= PACER_RATE / READ_RATE)
        {
            read_ticks = 0;
            uint16_t racer_packet;
            if (racer_interface_receive(&racer_packet))
                buzzer_on();
            // else
            //     buzzer_off();
        }

    }
}
