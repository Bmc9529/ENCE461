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
#include "delay.h"
#include "panic.h"
#include <math.h>

#include <stdint.h>
#include <string.h>

#include "motor_layer.h"

#define BASE_RADIO_CHANNEL 100
#define RADIO_ADDRESS 0x0123456777LL
#define RADIO_PAYLOAD_SIZE 32
//number of data bytes we use for simple count messages
#define UHI_RX_DATA_LEN 4
#define UHI_RX_TOTAL_LEN (UHI_RX_DATA_LEN + 1) /* data + 1-byte auth tag */


static nrf24_cfg_t nrf24_cfg =
{
    .channel = BASE_RADIO_CHANNEL,
    .address = RADIO_ADDRESS,
    .payload_size = RADIO_PAYLOAD_SIZE, // Should chuck this to the expected payload size and verify. Actually also fucks with Tx for some fucking reason
    .ce_pio = RADIO_CE_PIO,
    .irq_pio = RADIO_IRQ_PIO,
    .spi = {
        .channel = 0,
        .clock_speed_kHz = 1000,
        .cs = RADIO_CS_PIO,
        .mode = SPI_MODE_0,
        .cs_mode = SPI_CS_MODE_FRAME,
        .bits = 8
    },
};

static nrf24_t *nrf;
static uint16_t uhi_tx_count = 0;

/*
 * Simple one-byte auth tag using a single compile-time key byte.
 * Intended only as a lightweight anti-spoof check for the competition.
 * Change `UHI_AUTH_KEY` to a project-specific value before compiling.
 */
static const uint8_t UHI_AUTH_KEY = 0x3A; /* single-byte shared key */

uint8_t uhi_generate_auth_tag(const uint8_t *data, size_t len) {
    /* Very simple byte-folding: start with key, mix each byte, return final byte */
    uint8_t acc = UHI_AUTH_KEY;
    for (size_t i = 0; i < len; ++i) {
        acc = (uint8_t)((acc * 31u) ^ data[i]);
    }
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


void check_operating_channel(void) {
    // frequency selection is a 4-dip active low, and gives us 2^4 = 16 possible channels. We use channel 4, so we check that the dip switches are set correctly and panic if not.
    uint8_t channel = BASE_RADIO_CHANNEL + (pio_input_get(RADIO_FREQ_1) ? 0 : 1) + (pio_input_get(RADIO_FREQ_2) ? 0 : 2) + (pio_input_get(RADIO_FREQ_3) ? 0 : 4) + (pio_input_get(RADIO_FREQ_4) ? 0 : 8);
    // Changes channel of nrf to match the dip switch settings, so that the carhat can be used with other cars on different channels without needing to recompile.
    if (nrf24_set_channel(nrf, channel)) {
        printf("Operating on channel %d\r\n", channel);
    } else {
        panic_message("Failed to set NRF24L01+ channel", PANIC_LEVEL_ERROR);
    }
}

void uhi_comms_init(void) {
    pio_config_set(RADIO_FREQ_1, PIO_PULLUP);
    pio_config_set(RADIO_FREQ_2, PIO_PULLUP);
    pio_config_set(RADIO_FREQ_3, PIO_PULLUP);
    pio_config_set(RADIO_FREQ_4, PIO_PULLUP);

#ifdef RADIO_POWER_EN
    // Enable radio regulator if present.
    pio_config_set (RADIO_POWER_EN, PIO_OUTPUT_HIGH);
    delay_ms (50);
#endif
    nrf = nrf24_init (&nrf24_cfg);
    if (! nrf)
        panic_message ("Failed to initialize NRF24L01+", PANIC_LEVEL_ERROR);
    check_operating_channel();
}

void uhi_receive_task(void) {
    char buffer[RADIO_PAYLOAD_SIZE + 1];
    uint8_t payload_len = 0;

    uint16_t packet_count;
    int8_t duty_axial, duty_transverse;
    char extra;

    payload_len = nrf24_read (nrf, buffer, RADIO_PAYLOAD_SIZE);

    /* We use a fixed short message format (UHI_TOTAL_LEN). Some nrf drivers
     * return the configured payload size (32) even when the transmitter sent
     * fewer bytes. Use the expected length for verification/parsing.
     */
    // size_t expected_len = UHI_RX_TOTAL_LEN;
    // if (payload_len < expected_len) {
    //     panic_message("Payload too short", PANIC_LEVEL_INFO);
    //     return;
    // }

    // /* Verify auth tag (use only the expected length) */
    // if (!uhi_verify_auth_tag((uint8_t *)buffer, expected_len)) {
    //     panic_message("Auth tag mismatch - dropping packet", PANIC_LEVEL_INFO);
    //     return;
    // }

    /* Now handle the payload contents (data is expected_len-1 bytes) */
    // size_t data_len = expected_len - 1;
    size_t data_len = 4;
    buffer[data_len] = 0; // Null-terminate for safe printing if it's text

    if (payload_len >= 4) {
        packet_count = (uint16_t)buffer[0] | ((uint16_t)buffer[1] << 8); // little-endian
        duty_axial = (int8_t)buffer[2];
        duty_transverse = (int8_t)buffer[3];
        uml_set_motor(0, duty_axial > 0, (uint8_t)(duty_axial > 0 ? duty_axial : -duty_axial));      
        uml_set_motor(1, duty_transverse > 0, (uint8_t)(duty_transverse > 0 ? duty_transverse : -duty_transverse));  
        printf("c:%hu, da:%hhd, dt:%hhd\r\n\n", packet_count, duty_axial, duty_transverse);
    } //else {
    //     /* Treat as printable message */
    //     printf("rx: %s\r\n", buffer);
    // }
}

void uhi_transmit_task(void) {
    // Sends that the bumper has been pressed
    char buffer[RADIO_PAYLOAD_SIZE + 1];

    /* Send binary uint16_t count (little-endian) and append 1-byte auth tag. */
    uint16_t cnt = uhi_tx_count++;
    buffer[0] = (char)(cnt & 0xFFu);
    buffer[1] = (char)((cnt >> 8) & 0xFFu);

    /* two data bytes */
    size_t data_len = 2; //magic number

    // /* append one-byte auth tag */
    // uint8_t tag = uhi_generate_auth_tag((const uint8_t *)buffer, data_len);
    // buffer[2] = (char)tag;
    // size_t total_len = data_len + 1; /* =3 */
    size_t total_len = data_len; 

    while (! nrf24_write (nrf, buffer, (uint8_t)total_len)) {
        panic_message("Issue TX, retrying...", PANIC_LEVEL_INFO);
        delay_ms(1);
    }
    // if (! nrf24_write (nrf, buffer, (uint8_t)total_len)) {
    //     panic_message("Issue sending payload", PANIC_LEVEL_INFO);
    // }

    if (! nrf24_listen(nrf)) {
        panic_message("Failed to listen after transmit", PANIC_LEVEL_WARNING);
    }
}