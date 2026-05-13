#include "racer_interface.h"
#include "target.h"    
#include "nrf24.h"
#include "pio.h"
#include "panic.h"
#include "delay.h"
#include "stdio.h"
#include <stdint.h>
#include <stdbool.h>

#define RADIO_CHANNEL       100
#define RADIO_ADDRESS       0x0123456777LL
#define RADIO_PAYLOAD_SIZE  32

static nrf24_t *nrf;
static uint16_t packet_count = 0;

static const uint8_t UHI_AUTH_KEY = 0x3A; /* single-byte shared key */

static uint8_t generate_auth_tag(const uint8_t *data, size_t len)
{
    uint8_t acc = UHI_AUTH_KEY;
    for (size_t i = 0; i < len; i++)
        acc = (uint8_t)((acc * 31u) ^ data[i]);
    acc ^= (uint8_t)len;
    return acc;
}

void racer_interface_init(void)
{
    spi_cfg_t spi_cfg =
    {
        .channel        = 0,
        .clock_speed_kHz = 1000,
        .cs             = NRF_NCS,
        .mode           = SPI_MODE_0,
        .cs_mode        = SPI_CS_MODE_FRAME,
        .bits           = 8
    };
    nrf24_cfg_t nrf24_cfg =
    {
        .channel      = RADIO_CHANNEL,
        .address      = RADIO_ADDRESS,
        .payload_size = RADIO_PAYLOAD_SIZE,
        .ce_pio       = NRF_CE,
        .irq_pio      = NRF_IRQ,
        .spi          = spi_cfg,
    };

#ifdef REG_EN_RADIO
    /* Enable the radio regulator if the board has one.  */
    pio_config_set(REG_EN_RADIO, PIO_OUTPUT_HIGH);
    delay_ms(10);
#endif

    nrf = nrf24_init(&nrf24_cfg);
    if (!nrf) {
        panic(LED_ERROR_R_PIO, 2);
    }

}

void racer_interface_send(Motor controls)
{
    char buffer[RADIO_PAYLOAD_SIZE + 1];

    buffer[0] = (uint8_t)(packet_count & 0xFF);
    buffer[1] = (uint8_t)((packet_count >> 8) & 0xFF);
    buffer[2] = (uint8_t)(controls.motor_r);
    buffer[3] = (uint8_t)(controls.motor_l);
    packet_count++;

    if (!nrf24_write(nrf, buffer, RADIO_PAYLOAD_SIZE))
    {
        printf("ERROR: radio transmit failed (packet %d)\r\n", packet_count);
    }
    nrf24_listen(nrf);
}

bool racer_interface_receive(uint16_t *packet_count_out)
{
    char buffer[RADIO_PAYLOAD_SIZE + 1];
    uint8_t bytes;
    printf("interface_receive called, %hn\n", packet_count_out);
    bytes = nrf24_read(nrf, buffer, RADIO_PAYLOAD_SIZE);
    if (bytes == 0)
    {
        return false;
    }

    // uint8_t expected = generate_auth_tag((uint8_t *)buffer, 2);
    // if (expected != (uint8_t)buffer[2])
    // {
    //     printf("WARN: racer rx auth mismatch - dropping\r\n");
    //     return false;
    // }

    if (packet_count_out)
    {
        *packet_count_out = (uint16_t)buffer[0] | ((uint16_t)buffer[1] << 8);
        return true;
    }
    return false;
}