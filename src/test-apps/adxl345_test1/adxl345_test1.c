/* File:   adxl345_test1.c
   Author: M. P. Hayes, UCECE
   Date:   3 December 2022
   Descr:  Read from an ADXL345 accelerometer and write its output to the USB serial.
*/
#include "pio.h"
#include "delay.h"
#include "target.h"
#include "pacer.h"
#include "usb_serial.h"
#include "adxl345.h"
#include "panic.h"

/*
 * NOTE: you must define ADXL345_ADDRESS in target.h for this to compile.
 */
#ifndef ADXL345_ADDRESS
#error ADXL345_ADDRESS must be defined
#endif

#define PACER_RATE 20
#define ACCEL_POLL_RATE 1

#define XAXIS_MAX 180
#define XAXIS_MIN -180
#define XAXIS_HIGH_DEADZONE 60
#define XAXIS_LOW_DEADZONE -60

#define YAXIS_MAX 180
#define YAXIS_MIN -180
#define YAXIS_HIGH_DEADZONE 60
#define YAXIS_LOW_DEADZONE -60

typedef struct {
    int16_t motor_r;
    int16_t motor_l;
} Motor;

static twi_cfg_t adxl345_twi_cfg =
{
    .channel = TWI_CHANNEL_0,
    .period = TWI_PERIOD_DIVISOR (100000), // 100 kHz
    .slave_addr = 0
};



int16_t map_imu_duty_x(int16_t x_coord)
{
	int16_t result = 0; // 0 by default

	if (x_coord < XAXIS_MIN) {
		result = -100;
	} else if (x_coord < XAXIS_LOW_DEADZONE) {
		result = -100 * (XAXIS_LOW_DEADZONE - x_coord) / (XAXIS_LOW_DEADZONE - XAXIS_MIN);
	} else if (x_coord > XAXIS_MAX) {
		result = 100;
	} else if (x_coord > XAXIS_HIGH_DEADZONE) {
		result = -100 * (XAXIS_HIGH_DEADZONE - x_coord) / (XAXIS_MAX - XAXIS_HIGH_DEADZONE);
	}

	return result;
}

int16_t map_imu_duty_y(int16_t y_coord)
{
	int16_t result = 0; // 0 by default

	if (y_coord < YAXIS_MIN) {
		result = -100;
	} else if (y_coord < YAXIS_LOW_DEADZONE) {
		result = -100 * (YAXIS_LOW_DEADZONE - y_coord) / (YAXIS_LOW_DEADZONE - YAXIS_MIN);
	} else if (y_coord > YAXIS_MAX) {
		result = 100;
	} else if (y_coord > YAXIS_HIGH_DEADZONE) {
		result = -100 * (YAXIS_HIGH_DEADZONE - y_coord) / (YAXIS_MAX - YAXIS_HIGH_DEADZONE);
	}

	return result;
}

Motor imu_duty_to_lr(int16_t x, int16_t y)
{
    Motor m;                     
    m.motor_r = x - y;
    m.motor_l = x + y;

    if (m.motor_r > 100) {        
        m.motor_r = 100;
    }
    if (m.motor_l > 100) {          
        m.motor_l = 100;
    }
    if (m.motor_r < -100) {
        m.motor_r = -100;
    }
    if (m.motor_l < -100) {
        m.motor_l = -100;
    }

   return m;
}

int main (void)
{
    twi_t adxl345_twi;
    adxl345_t *adxl345;
    int ticks = 0;
    int count = 0;

    // Redirect stdio to USB serial
    usb_serial_stdio_init ();

    pio_config_set (LED_ERROR_R_PIO, PIO_OUTPUT_LOW);
    pio_output_set (LED_ERROR_R_PIO, ! LED_ACTIVE);
    pio_config_set (LED_STATUS_G_PIO, PIO_OUTPUT_LOW);
    pio_output_set (LED_STATUS_G_PIO, ! LED_ACTIVE);

    // Initialise the TWI (I2C) bus for the ADXL345
    adxl345_twi = twi_init (&adxl345_twi_cfg);

    if (! adxl345_twi)
        panic (LED_ERROR_R_PIO, 1);

    // Initialise the ADXL345
    adxl345 = adxl345_init (adxl345_twi, ADXL345_ADDRESS);

    if (! adxl345)
        panic (LED_ERROR_R_PIO, 2);

    pacer_init (PACER_RATE);

    while (1)
    {
        /* Wait until next clock tick.  */
        pacer_wait ();

        ticks++;
        if (ticks < PACER_RATE / ACCEL_POLL_RATE)
            continue;
        ticks = 0;

        pio_output_toggle (LED_STATUS_G_PIO);

        /* Read in the accelerometer data.  */
        if (! adxl345_is_ready (adxl345))
        {
            count++;
            printf ("Waiting for accelerometer to be ready... %d\n", count);
        }
        else
        {
            int16_t accel[3];
            if (adxl345_accel_read (adxl345, accel))
            {
                //printf ("x: %5d  y: %5d  z: %5d\n", accel[0], accel[1], accel[2]);
                int16_t x_duty = map_imu_duty_x(accel[1]);
                int16_t y_duty = map_imu_duty_y(accel[0]);
                //printf ("x: %5d y: %5d\n", x_duty, y_duty);
                //printf ("raw x: %5d, raw y: %5d \n\n", accel[1], accel[0]);
                //imu_duty_to_lr(x_duty, y_duty, &motor_r, &motor_l);
                Motor result = imu_duty_to_lr(x_duty, y_duty);
                printf ("L motor: %5d   R motor: %5d\n", result.motor_l, result.motor_r);
                

            }
            else
            {
                printf ("ERROR: failed to read acceleration\n");
            }
        }
    }
}
