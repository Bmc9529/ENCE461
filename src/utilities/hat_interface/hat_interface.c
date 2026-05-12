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

#include "motor_layer.h"

#define BASE_RADIO_CHANNEL 100
#define RADIO_ADDRESS 0x0123456789LL
#define RADIO_PAYLOAD_SIZE 32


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

    if (payload_len >= 4) {
        // expecting a payload of the format: count (2 bytes), duty_axial (1 byte), duty_transverse (1 byte). 
        //The count is a uint16_t, and the duties are int8_t, to allow for negative values for reverse direction. 
        //We use a compact binary format to minimise the payload size and allow for more complex commands in the future if needed.
        buffer[payload_len] = 0; // Set the byte after the payload to 0 to ensure it is null-terminated before printing as a string.
        packet_count = (uint16_t)buffer[0] | ((uint16_t)buffer[1] << 8); // little-endian
        duty_axial = (int8_t)buffer[2];
        duty_transverse = (int8_t)buffer[3];
        uml_set_motor(0, duty_axial > 0, (uint8_t)(duty_axial > 0 ? duty_axial : -duty_axial));      
        uml_set_motor(1, duty_transverse > 0, (uint8_t)(duty_transverse > 0 ? duty_transverse : -duty_transverse));  
        printf("c:%hu, da:%hhd, dt:%hhd\r\n\n", packet_count, duty_axial, duty_transverse);
    } else {
        // Since someone else could be sending on the same channel it shouldnt be a high level error.
        panic_message("Payload too short", PANIC_LEVEL_INFO);
    }
}

void uhi_transmit_task(void) {
    // Sends that the bumper has been pressed
    char buffer[RADIO_PAYLOAD_SIZE + 1];

    // Should send, uint16_t count, and crc/encryption. The act of sending a message should be enough.
    snprintf (buffer, sizeof (buffer), "Hello %d\r\n", count++);

    if (! nrf24_write (nrf, buffer, RADIO_PAYLOAD_SIZE)) {
        panic_message("Issue sending payload", PANIC_LEVEL_INFO);
    }

    if (! nrf24_listen(nrf)) {
        panic_message("Failed to listen after transmit", PANIC_LEVEL_WARNING);
    }
}