/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : app_freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  * @note This is a file Ben McKeown edited
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "gpio_control.h"
#include "cmsis_os2.h"

// multiply by 4 to convert from words to bytes.
#define THREAD_STACK_SIZE_BYTES_SMALL (128*4)       // Stack size in bytes for small threads
#define THREAD_STACK_SIZE_BYTES_MEDIUM (256*4)    // Stack size in bytes for small threads
#define THREAD_STACK_SIZE_BYTES_LARGE (512*4)     // Stack size in bytes for large threads



osThreadId_t blink_task_handle;
const osThreadAttr_t blink_attributes = {
  .name = "blink",
  .priority = osPriorityBelowNormal,
  .stack_size = THREAD_STACK_SIZE_BYTES_SMALL
};

osThreadId_t red_blink_task_handle;
const osThreadAttr_t red_blink_attributes = {
  .name = "redblink",
  .priority = osPriorityBelowNormal,
  .stack_size = THREAD_STACK_SIZE_BYTES_SMALL
};


void BlinkTask(void *argument) {
    for(;;) {
      ugc_toggle_green_led();
      osDelay(200);
    }
}

void RedBlinkTask(void *argument) {
    for(;;) {
      ugc_toggle_red_led();
      osDelay(400);
    }
}

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void FREERTOS_Init(void) {
    blink_task_handle = osThreadNew(BlinkTask, NULL, &blink_attributes);
    red_blink_task_handle = osThreadNew(RedBlinkTask, NULL, &red_blink_attributes);
}

