/** @file   hat_interface.h
    @author Ben McKeown
    @date   5/5/2026
    @brief  abstracts basic communication between racer to/from the hat using the nrf24l01+.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef HAT_INTERFACE_H
#define HAT_INTERFACE_H

#include <stdint.h>

// This may not be required
#include <stddef.h>

void uhi_comms_init(void);

void uhi_receive_task(void);

void uhi_transmit_task(void);

void check_operating_channel(void);

// Can probably have this as statics
/* Authentication helpers: generate a one-byte tag from data and verify it.
 * Key is compiled into the implementation; tag is appended as the final byte
 * of the payload. These functions are exposed for testing.
 */
uint8_t uhi_generate_auth_tag(const uint8_t *data, size_t len);
int uhi_verify_auth_tag(const uint8_t *data_with_tag, size_t len_with_tag);

#endif /* HAT_INTERFACE_H  */
