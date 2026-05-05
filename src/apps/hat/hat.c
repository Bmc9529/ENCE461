
#include "target.h"
#include "app_freertos.h"
#include "gpio_control.h"
#include "FreeRTOS.h"
#include "task.h"
#include "irq.h"

int
main (void)
{
    ugc_led_init();
    ugc_set_green_led(1);
    /* Hook FreeRTOS handlers into the SAM4S exception vector table. */
    irq_vector_set(-5, SVC_Handler);
    irq_vector_set(-2, PendSV_Handler);
    irq_vector_set(-1, SysTick_Handler);
    FREERTOS_Init();
    vTaskStartScheduler();
    while (1) {

        ugc_set_red_led(1);
    }
}
