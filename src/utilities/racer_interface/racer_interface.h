/* 
   Payload layout (RADIO_PAYLOAD_SIZE bytes):
       [0..1]  uint16_t packet count 
       [2]     int8_t   right motor demand [-100, 100]
       [3]     int8_t   left  motor demand [-100, 100]
       [4..31] reserved / zero
*/
#ifndef RACER_INTERFACE_H
#define RACER_INTERFACE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>


#include "motor_mix.h"  // Motor typedef

void racer_interface_init(void);

/**
 * Pack motor demands into the radio payload and transmit to the racer.
 * Call at COMM_RATE from the main loop.
 * @param controls  Motor struct containing left and right demands.
 */
void racer_interface_send(Motor controls);

uint8_t check_operating_channel(void);

bool racer_interface_receive(uint16_t *packet_count_out);

uint8_t uhi_generate_auth_tag(const uint8_t *data, size_t len);
int uhi_verify_auth_tag(const uint8_t *data_with_tag, size_t len_with_tag);



#endif /* RACER_INTERFACE_H */
