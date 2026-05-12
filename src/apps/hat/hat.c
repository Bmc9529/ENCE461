/* File:   main.c
   Reads the ADXL345 IMU and transmits motor demands to the racer over radio.
*/
#include "target.h"
#include "pio.h"
#include "pacer.h"
#include "delay.h"
#include "usb_serial.h"
#include "panic.h"

#include "imu_layer.h"
#include "racer_interface.h"

#define PACER_RATE              20
#define ACCEL_POLL_RATE         20
#define COMM_CHANNEL_CHECK_TICK (PACER_RATE * 5)  // Re-check channel every 5 s


void init_hardware(void)
{
    pio_config_set(LED_ERROR_R_PIO,  PIO_OUTPUT_LOW);
    pio_output_set(LED_ERROR_R_PIO,  !LED_ACTIVE);
    pio_config_set(LED_STATUS_G_PIO, PIO_OUTPUT_LOW);
    pio_output_set(LED_STATUS_G_PIO, !LED_ACTIVE);

    usb_serial_stdio_init();

    printf("Starting hat controller...\r\n");

    printf("IMU init...");
    imu_layer_init();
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
    int ticks = 0;

    init_hardware();

    while (1)
    {
        pacer_wait();
    
        ticks++;
        if (ticks >= PACER_RATE / ACCEL_POLL_RATE)
        {
            ticks = 0;
    
            Motor controls = imu_layer_read();
            racer_interface_send(controls);
        }
    }
}
