#include "cmsis_os2.h"

int delay_os_running(void)
{
    return osKernelGetState() == osKernelRunning;
}

void delay_os_delay_ms(unsigned int ms)
{
    osDelay(ms);
}
