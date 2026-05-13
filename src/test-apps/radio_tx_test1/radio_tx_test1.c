/* File:   radio_tx_test1.c
   Author: M. P. Hayes, UCECE
   Date:   24 Feb 2018
*/
#include "nrf24.h"
#include "pio.h"
#include "pacer.h"
#include "stdio.h"
#include "delay.h"
#include "panic.h"

#include "gpio_control.h"

#define RADIO_CHANNEL 4
#define RADIO_ADDRESS 0x0123456789LL
#define RADIO_PAYLOAD_SIZE 32

int main (void)
{
    spi_cfg_t spi_cfg =
        {
            .channel = 0,
            .clock_speed_kHz = 1000,
            .cs = RADIO_CS_PIO,
            .mode = SPI_MODE_0,
            .cs_mode = SPI_CS_MODE_FRAME,
            .bits = 8
        };
    nrf24_cfg_t nrf24_cfg =
        {
            .channel = RADIO_CHANNEL,
            .address = RADIO_ADDRESS,
            .payload_size = RADIO_PAYLOAD_SIZE,
            .ce_pio = RADIO_CE_PIO,
            .irq_pio = RADIO_IRQ_PIO,
            .spi = spi_cfg,
        };
    uint8_t count = 0;
    nrf24_t *nrf;

    ugc_led_init();
    pacer_init (10);

#ifdef RADIO_POWER_EN
    // Enable radio regulator if present.
    pio_config_set (RADIO_POWER_EN, PIO_OUTPUT_HIGH);
    delay_ms (100);
#endif


    nrf = nrf24_init (&nrf24_cfg);
    if (! nrf)
        panic (LED_ERROR_PIO, 2);

    while (1)
    {
        char buffer[RADIO_PAYLOAD_SIZE + 1];

        delay_ms(100);
        ugc_toggle_green_led();

        snprintf (buffer, sizeof (buffer), "Hello %d\r\n", count++);

        if (! nrf24_write (nrf, buffer, RADIO_PAYLOAD_SIZE))
            ugc_set_red_led(true);
        else
            ugc_set_red_led(false);
    }
}
