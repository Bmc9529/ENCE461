#include "imu_layer.h"
#include "imu_map.h"
#include "motor_mix.h"
#include "adxl345.h"
#include "twi.h"
#include "panic.h"
#include "pio.h"
#include "stdio.h"
#include "target.h"     

#ifndef ADXL345_ADDRESS
#error ADXL345_ADDRESS must be defined in target.h
#endif

static twi_cfg_t adxl345_twi_cfg =
{
    .channel    = TWI_CHANNEL_0,
    .period     = TWI_PERIOD_DIVISOR(100000), // 100 kHz
    .slave_addr = 0
};

static adxl345_t *adxl345;


void imu_layer_init(void)
{
    twi_t adxl345_twi = twi_init(&adxl345_twi_cfg);
    if (!adxl345_twi)
        panic(LED_ERROR_R_PIO, 1);

    adxl345 = adxl345_init(adxl345_twi, ADXL345_ADDRESS);
    if (!adxl345)
        panic(LED_ERROR_R_PIO, 2);
}


Motor imu_layer_read(void)
{
    Motor zero = {0, 0};

    //pio_output_toggle(LED_STATUS_G_PIO);

    if (!adxl345_is_ready(adxl345))
    {
        printf("Waiting for accelerometer to be ready...\n");
        return zero;
    }

    int16_t accel[3];
    if (!adxl345_accel_read(adxl345, accel))
    {
        printf("ERROR: failed to read acceleration\n");
        return zero;
    }

    int16_t x_duty = map_imu_duty_x(accel[1]);
    int16_t y_duty = map_imu_duty_y(accel[0]);
    return imu_duty_to_lr(x_duty, y_duty);
}
