/** @file   hat_interface.c
    @author Ben McKeown
    @date   5/5/2026
    @brief  abstracts basic communication between racer to/from the hat using the nrf24l01+.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. uhi for utilities hat interface) followed by the function name. 
*/

#include "hat_interface.h"
#include "nrf24.h"
#include "spi.h"
#include "pio.h"
#include "irq.h"
#include "delay.h"
#include "panic.h"

#define RADIO_CHANNEL 4
#define RADIO_ADDRESS 0x0123456789LL
#define RADIO_PAYLOAD_SIZE 32


static spi_cfg_t spi_cfg =
{
    .channel = 0,
    .clock_speed_kHz = 1000,
    .cs = RADIO_CS_PIO,
    .mode = SPI_MODE_0,
    .cs_mode = SPI_CS_MODE_FRAME,
    .bits = 8
};

static nrf24_cfg_t nrf24_cfg =
{
    .channel = RADIO_CHANNEL,
    .address = RADIO_ADDRESS,
    .payload_size = RADIO_PAYLOAD_SIZE,
    .ce_pio = RADIO_CE_PIO,
    .irq_pio = RADIO_IRQ_PIO,
    .spi = spi_cfg,
};

static nrf24_t *nrf;
static volatile bool radio_data_ready = false;

/* IRQ handler for radio IRQ pin. Keep ISR short: clear PIO IRQ and
   flag main context to read the payload. */
void radio_irq_handler (void)
{
    pio_irq_clear (RADIO_IRQ_PIO);
    radio_data_ready = true;
}

void uhi_comms_init(void) {
#ifdef RADIO_POWER_EN
    // Enable radio regulator if present.
    pio_config_set (RADIO_POWER_EN, PIO_OUTPUT_HIGH);
    delay_ms (50);
#endif
    nrf = nrf24_init (&nrf24_cfg);
    if (! nrf)
        panic_message ("Failed to initialize NRF24L01+", PANIC_LEVEL_ERROR);

#ifdef RADIO_IRQ_PIO
    /* Configure MCU pin interrupt for the radio IRQ (active low). */
    pio_init (RADIO_IRQ_PIO);
    pio_config_set (RADIO_IRQ_PIO, PIO_INPUT);
    pio_irq_config_set (RADIO_IRQ_PIO, PIO_IRQ_FALLING_EDGE);
    irq_config (PIO_ID (RADIO_IRQ_PIO), 1, radio_irq_handler);
    irq_enable (PIO_ID (RADIO_IRQ_PIO));
    pio_irq_enable (RADIO_IRQ_PIO);
#endif
}

void uhi_receive_task(void) {
    char buffer[RADIO_PAYLOAD_SIZE + 1];
    uint8_t payload_len = 0;

#ifdef RADIO_IRQ_PIO
    /* Only attempt read when IRQ has fired. */
    if (! radio_data_ready)
    {
        return;
    }
    radio_data_ready = false;
#endif

    payload_len = nrf24_read (nrf, buffer, RADIO_PAYLOAD_SIZE);

    if (payload_len != 0) {
        buffer[payload_len] = 0;
        printf ("%s\n", buffer);
        pio_output_toggle (LED_STATUS_PIO);
    }
}
