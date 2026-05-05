/* Header for app_freertos.c - task prototypes and externs */
#ifndef APP_FREERTOS_H
#define APP_FREERTOS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "cmsis_os2.h"

/* Thread handles (defined in app_freertos.c) */
/* Initialization */
void FREERTOS_Init(void);


#ifdef __cplusplus
}
#endif

#endif /* APP_FREERTOS_H */
