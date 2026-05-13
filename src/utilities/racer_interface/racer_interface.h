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


#include "motor_mix.h"  // Motor typedef

void racer_interface_init(void);

/**
 * Pack motor demands into the radio payload and transmit to the racer.
 * Call at COMM_RATE from the main loop.
 * @param controls  Motor struct containing left and right demands.
 */
void racer_interface_send(Motor controls);

bool racer_interface_receive(uint16_t *packet_count_out);

#endif /* RACER_INTERFACE_H */
