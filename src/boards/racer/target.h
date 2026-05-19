/** @file   target.h
    @author M. P. Hayes, UCECE
    @date   12 February 2018
    @brief
*/
#ifndef TARGET_H
#define TARGET_H

#include "mat91lib.h"

// define this to enable direct motor control from USB serial input, for testing without a radio transmitter.
#define USB_MOTOR_CONTROL 0
#define RADIO_DEBUG 0
#define ON_BATTERY 0 // If 1, will enable battery low voltage protection, if not, will not turn off high draw components.

/* This is for the carhat (chart) board configured as a racer!  */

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
#define DISPLAY_ADDRESS 0x3c
#define DISPLAY_COL_OFFSET 2
// TWI 0
// #define SCL PA4_PIO
// #define SDA_PIO PA3_PIO

/* USB  */
#define USB_VBUS_PIO PB13_PIO // PB13?
#define USB_CURRENT_MA 500


/* LEDs  */
// PIO_OUTPUT_LOW is on for the LEDs, High is off.
#define LED_ERROR_PIO PA8_PIO
#define LED_STATUS_PIO PA6_PIO
#define LED_ACTIVE 0 // Since we are active low


/* General  */
#define ANALOG_AD7 PB3_PIO
#define ANALOG_AD8 PA21_PIO
#define VBAT_SENSE PA17_PIO // On an analog channel AD0

#define BUMPER_SW PA16_PIO

#define RADIO_POWER_EN PA9_PIO
#define ACC_POWER_EN PB2_PIO

#define PWMH3 PA7_PIO
#define PWHM2 PA2_PIO



/* Button  */
#define BUTTON_PIO PA30_PIO // Sleep Button


/* H-bridges   */
#define MOTOR_LEFT_R_PWM_PIO PA0_PIO // A
#define MOTOR_LEFT_F_PWM_PIO PB0_PIO // A
#define MOTOR_RIGHT_R_PWM_PIO PA1_PIO // B
#define MOTOR_RIGHT_F_PWM_PIO PB1_PIO // B

#define MOTOR_NSLEEP PA28_PIO



/* Radio  */
#define RADIO_CS_PIO PA11_PIO // Technically NCS
#define RADIO_CE_PIO PA10_PIO
#define RADIO_IRQ_PIO PA15_PIO

// #define RADIO_SCK_PIO PA14_PIO
// #define RADIO_MOSI_PIO PA13_PIO
// #define RADIO_MISO_PIO PA12_PIO

#define RADIO_FREQ_1 PA20_PIO
#define RADIO_FREQ_2 PA23_PIO
#define RADIO_FREQ_3 PA22_PIO
#define RADIO_FREQ_4 PA19_PIO


/* I2C - I2C0*/


/* LED tape  */
#define LEDTAPE_PIO PB4_PIO

#endif /* TARGET_H  */
