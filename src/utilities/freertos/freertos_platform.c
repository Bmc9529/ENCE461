#include "freertos_platform.h"
#include "irq.h"

/*
 * Hook FreeRTOS handlers into the SAM4S exception vector table.
 * This is required because the vector table is relocated to SRAM.
 */
void freertos_platform_init(void)
{
    irq_vector_set(-5, SVC_Handler);
    irq_vector_set(-2, PendSV_Handler);
    irq_vector_set(-1, SysTick_Handler);
}
