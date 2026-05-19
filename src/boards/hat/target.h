/** @file   target.h
    @author M. P. Hayes, UCECE
    @date   12 February 2018
    @brief
*/
#ifndef TARGET_H
#define TARGET_H

#include "mat91lib.h"

/* This is for the carhat (chart) board configured as a hat!  */

/* System clocks  */
#define F_XTAL 12.00e6
#define MCU_PLL_MUL 16
#define MCU_PLL_DIV 1

#define MCU_USB_DIV 2
/* 192 MHz  */
#define F_PLL (F_XTAL / MCU_PLL_DIV * MCU_PLL_MUL)
/* 96 MHz  */
#define F_CPU (F_PLL / 2)

/* TWI  */
#define TWI_TIMEOUT_US_DEFAULT 10000
#define MPU_ADDRESS 0x68

/* USB  */
//#define USB_VBUS_PIO PA5_PIO
#define USB_CURRENT_MA 500

#define USB_DP PB11_PIO
#define USB_DN PB10_PIO

/* ADC  */
#define BATTERY_ADC_CHANNEL ADC_CHANNEL_0

#define AD_2 ADC_CHANNEL_2 
#define AD_7 ADC_CHANNEL_7 


/* IMU  */
#define GYRO_INT_1 PA31_PIO
#define GYRO_INT_2 PA28_PIO

#define ADXL345_ADDRESS 0x53 
#define I2C_SCL_1 PA4_PIO
#define I2C_SDA_1 PA3_PIO

/* MCU */
#define SYS_CLK_XIN PB9_PIO
#define SYS_CLK_XOUT PB8_PIO


/* LEDs  */
#define LED_ERROR_R_PIO PA24_PIO
#define LED_STATUS_G_PIO PA25_PIO

#define LED_ACTIVE PIO_OUTPUT_HIGH


/* Button  */
#define SLEEP PA30_PIO

/* Radio  */
#define NRF_IRQ PA15_PIO
#define NRF_SCK PA14_PIO
#define NRF_MOSI PA13_PIO
#define NRF_MISO PA12_PIO
#define NRF_NCS PA11_PIO
#define NRF_CE PA10_PIO

#define RADIO_FREQ_1 PA6_PIO
#define RADIO_FREQ_2 PA5_PIO
#define RADIO_FREQ_3 PA27_PIO
#define RADIO_FREQ_4 PA26_PIO

/* BUZZER */
#define PWM_H_0 PA0_PIO

/* I2C HEADER */
#define I2C_SDA_2 PB0_PIO
#define I2C_SCL_2 PB5_PIO

/* USART HEADER */
#define UART_CLK_1 PA23_PIO
#define UART_TXD_1 PA22_PIO
#define UART_RXD_1 PA21_PIO

/* LED tape  */
#define RGB_DATA PB4_PIO 
#define LEDTAPE_TPERIOD 0.5

/* REGULATOR ENABLE */
#define REG_EN_RADIO PA9_PIO
#define REG_EN_2 PA29_PIO

/* PWM */
#define PWM_H_2 PA2_PIO
#define PWM_H_1 PA1_PIO


/* SWD */
#define SWD_IO PB6_PIO
#define SWD_CLK PB7_PIO




#endif /* TARGET_H  */
