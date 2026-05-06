/** @file   panic.h
    @author M. P. Hayes, UCECE
    @date   28 Jan 2021
    @brief  Panic support.
*/
#ifndef PANIC_H
#define PANIC_H

#include "pio.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum panic_level
{
    PANIC_LEVEL_INFO = 0,
    PANIC_LEVEL_WARNING = 1,
    PANIC_LEVEL_ERROR = 2
} panic_level_t;

/** Initialise panic:
    @param panic_rate rate in Hz.  */
extern void panic (pio_t error_led_pio, unsigned int error_code);


/* Send a null-terminated panic message (transport implemented elsewhere). 
limit to 80 char length internally but can only have messsage of 70 chars */
void panic_message_at (const char *message, panic_level_t level,
                       const char *file, int line);

#define panic_message(message, level) \
    panic_message_at ((message), (level), __FILE__, __LINE__)

#ifdef __cplusplus
}
#endif
#endif /* PANIC_H  */
