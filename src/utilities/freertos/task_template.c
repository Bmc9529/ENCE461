#include "FreeRTOS.h"
#include "task.h"

#include "gpio_control.h"
#include "task_template.h"

#define TASK_TEMPLATE_STACK_WORDS 128
#define TASK_TEMPLATE_PRIORITY (tskIDLE_PRIORITY + 1)

static TaskHandle_t template_task_handle = NULL;

static void template_task(void *argument)
{
    (void)argument;

    for (;;)
    {
        /* Replace with your own task logic. */
        ugc_toggle_green_led();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void task_template_init(void)
{
    (void)xTaskCreate(template_task,
                      "tmpl",
                      TASK_TEMPLATE_STACK_WORDS,
                      NULL,
                      TASK_TEMPLATE_PRIORITY,
                      &template_task_handle);
}
