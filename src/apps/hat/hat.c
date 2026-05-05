
#include "target.h"
#include "app_freertos.h"
#include "freertos_platform.h"
#include "gpio_control.h"
#include "cmsis_os2.h"

int
main (void)
{
    ugc_led_init();
    ugc_set_green_led(1);
    
    freertos_platform_init();
    osKernelInitialize();
    FREERTOS_Init();
    osKernelStart();

    // Should never reach here
    while (1) {
    }
}
