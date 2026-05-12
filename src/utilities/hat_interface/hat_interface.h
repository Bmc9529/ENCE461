/** @file   hat_interface.h
    @author Ben McKeown
    @date   5/5/2026
    @brief  abstracts basic communication between racer to/from the hat using the nrf24l01+.
        *   Function names follow u for utilities followed by the module 
        *   initials (e.g. ugc for utilities gpio control) followed by the function name. 
*/
#ifndef HAT_INTERFACE_H
#define HAT_INTERFACE_H

void uhi_comms_init(void);

void uhi_receive_task(void);

void uhi_transmit_task(void);

void check_operating_channel(void);

#endif /* HAT_INTERFACE_H  */
