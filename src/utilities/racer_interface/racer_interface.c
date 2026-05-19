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
#define RADIO_ADDRESS       0x0AF249608DLL
#define RADIO_PAYLOAD_SIZE  32

// #define UHI_TX_DATA_LEN 4
// #define UHI_TX_TOTAL_LEN (UHI_TX_DATA_LEN + 1) /* data + 1-byte auth tag */
// #define UHI_RX_DATA_LEN 2

#define UHI_RX_DATA_LEN 2
#define UHI_RX_TOTAL_LEN (UHI_RX_DATA_LEN + 1) /* data + 1-byte auth tag */
#define UHI_TX_DATA_LEN 4



static nrf24_t *nrf;
static uint16_t packet_count = 0;

static const uint8_t UHI_AUTH_KEY = 0x3A; /* single-byte shared key */

uint8_t uhi_generate_auth_tag(const uint8_t *data, size_t len)
{
    uint8_t acc = UHI_AUTH_KEY;
    for (size_t i = 0; i < len; i++)
        acc = (uint8_t)((acc * 31u) ^ data[i]);
    acc ^= (uint8_t)len;
    return acc;
}

int uhi_verify_auth_tag(const uint8_t *data_with_tag, size_t len_with_tag) {
    if (len_with_tag == 0) return 0;
    size_t data_len = len_with_tag - 1;
    uint8_t expected = uhi_generate_auth_tag(data_with_tag, data_len);
    uint8_t received = data_with_tag[data_len];
    return expected == received;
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

    //pio_config_set(RADIO_FREQ_1, PIO_PULLUP);
    //pio_config_set(RADIO_FREQ_2, PIO_PULLUP);
    //pio_config_set(RADIO_FREQ_3, PIO_PULLUP);
    //pio_config_set(RADIO_FREQ_4, PIO_PULLUP);

    nrf = nrf24_init(&nrf24_cfg);
    if (!nrf) {
        panic(LED_ERROR_R_PIO, 2);
    }
    check_operating_channel();
}

void racer_interface_send(Motor controls)
{
    char buffer[RADIO_PAYLOAD_SIZE + 1];

    buffer[0] = (uint8_t)(packet_count & 0xFF);
    buffer[1] = (uint8_t)((packet_count >> 8) & 0xFF);
    buffer[2] = (uint8_t)(controls.motor_r);
    buffer[3] = (uint8_t)(controls.motor_l);
    uint8_t data_len = UHI_TX_DATA_LEN;
    uint8_t tag = uhi_generate_auth_tag((const uint8_t *)buffer, data_len);
    //printf("tag: %x\r\n", tag);
    buffer[data_len] = (char)tag;
    data_len++; /* =3 to include auth tag */ 

    packet_count++;

    if (!nrf24_write(nrf, buffer, RADIO_PAYLOAD_SIZE))
    {
        //printf("ERROR: radio transmit failed (packet %d)\r\n", packet_count);
    }
    nrf24_listen(nrf);
}

uint8_t check_operating_channel(void)
{
    uint8_t channel = RADIO_CHANNEL
        + (pio_input_get(RADIO_FREQ_1) ? 0 : 1)
        + (pio_input_get(RADIO_FREQ_2) ? 0 : 2)
        + (pio_input_get(RADIO_FREQ_3) ? 0 : 4)
        + (pio_input_get(RADIO_FREQ_4) ? 0 : 8);

    if (nrf24_set_channel(nrf, channel)) {
        printf("Operating on channel %d\r\n", channel);
    } else {
        panic(LED_ERROR_R_PIO, 2);
        //panic_message("Failed to set NRF24L01+ channel", PANIC_LEVEL_ERROR);
    }
    return channel;
}


bool racer_interface_receive(uint16_t *packet_count_out)
{
    char buffer[RADIO_PAYLOAD_SIZE + 1];
    uint8_t bytes;
    //printf("interface_receive called, %hn\n", packet_count_out);
    bytes = nrf24_read(nrf, buffer, RADIO_PAYLOAD_SIZE);
    size_t expected_len = UHI_RX_TOTAL_LEN;
    if (bytes < expected_len) {
        return false;
    }
    
    /* Verify auth tag (use only the expected length) */
    if (!uhi_verify_auth_tag((uint8_t *)buffer, expected_len)) {
        return false;
    }
    size_t data_len = expected_len - 1;
    buffer[data_len] = 0; // Null-terminate for safe printing if it's text



        
    
    // if (bytes == 0)
    // {
    //     return false;
    // }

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