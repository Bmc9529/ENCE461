/* File:   radio_tx_test1.c
   Author: M. P. Hayes, UCECE
   Date:   24 Feb 2018
*/
#include "target.h"

#include "nrf24.h"
#include "pio.h"
#include "pacer.h"
#include "stdio.h"
#include "delay.h"
#include "panic.h"


#define RADIO_CHANNEL 100
#define RADIO_ADDRESS 0x0123456789LL
#define RADIO_PAYLOAD_SIZE 32
//------------------------------------------------------------

/* File:   adxl345_test1.c
   Author: M. P. Hayes, UCECE
   Date:   3 December 2022
   Descr:  Read from an ADXL345 accelerometer and write its output to the USB serial.
*/




#include "usb_serial.h"
#include "adxl345.h"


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
    int8_t motor_r;
    int8_t motor_l;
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
    int16_t m_r = x - y;
    int16_t m_l = x + y;

    if (m_r> 100) {        
        m_r = 100;
    }
    if (m_l > 100) {          
        m_l = 100;
    }
    if (m_r < -100) {
        m_r = -100;
    }
    if (m_l < -100) {
        m_l = -100;
    }
    m.motor_r = m_r;
    m.motor_l = m_l;
    return m;
}

Motor do_accel(void)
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



    
    
    /* Wait until next clock tick.  */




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
            //printf ("L motor: %5d   R motor: %5d\n", result.motor_l, result.motor_r);
            return result;
            
        }
        else
        {
            printf ("ERROR: failed to read acceleration\n");
        }


    }
    Motor zero_return;
    zero_return.motor_r = 0;
    zero_return.motor_l = 0;
    return zero_return;
}

//------------------------------------------------------------



int main (void)
{
    spi_cfg_t spi_cfg =
        {
            .channel = 0,
            .clock_speed_kHz = 1000,
            .cs = NRF_NCS,
            .mode = SPI_MODE_0,
            .cs_mode = SPI_CS_MODE_FRAME,
            .bits = 8
        };
    nrf24_cfg_t nrf24_cfg =
        {
            .channel = RADIO_CHANNEL,
            .address = RADIO_ADDRESS,
            .payload_size = RADIO_PAYLOAD_SIZE,
            .ce_pio = NRF_CE,
            .irq_pio = NRF_IRQ,
            .spi = spi_cfg,
        };
    uint16_t count = 0;
    nrf24_t *nrf;

    // Configure LED PIO as output.
    pio_config_set (LED_ERROR_R_PIO, PIO_OUTPUT_LOW);
    pio_config_set (LED_STATUS_G_PIO, PIO_OUTPUT_HIGH);
    pacer_init (PACER_RATE);

#ifdef REG_EN_RADIO
    // Enable radio regulator if present.
    pio_config_set (REG_EN_RADIO, PIO_OUTPUT_HIGH);
    delay_ms (10);
#endif

    nrf = nrf24_init (&nrf24_cfg);
    if (! nrf)
        panic (LED_ERROR_R_PIO, 2);

    while (1)
    {
        char buffer[RADIO_PAYLOAD_SIZE + 1];

        pacer_wait ();
        pio_output_toggle (LED_STATUS_G_PIO);
        Motor controls = do_accel();
        //snprintf (buffer, sizeof (buffer), "Hello world %d\r\n", count++);

        buffer[0] = (uint8_t)(count & 0xFF);
        buffer[1] = (uint8_t)((count >> 8) & 0xFF);
        buffer[2] = (uint8_t)(controls.motor_r);
        buffer[3] = (uint8_t)(controls.motor_l);
        count++;
        if (! nrf24_write (nrf, buffer, RADIO_PAYLOAD_SIZE))
            pio_output_set (LED_ERROR_R_PIO, 0);
        else
            pio_output_set (LED_ERROR_R_PIO, 1);
    }
}
