#include "delay.h"

__attribute__((weak))
int delay_os_running(void)
{
    return 0;
}

__attribute__((weak))
void delay_os_delay_ms(unsigned int ms)
{
    (void)ms;
}

__attribute__((optimize(2)))
void delay_us (unsigned int us)
{
    DELAY_US (us);
}


void delay_ms (unsigned int ms)
{
    if (delay_os_running())
    {
        delay_os_delay_ms(ms);
        return;
    }

    while (ms)
    {
        DELAY_US (1000);
        ms--;
    }
}
