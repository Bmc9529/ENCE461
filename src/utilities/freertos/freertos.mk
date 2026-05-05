FREERTOS_DIR = $(UTILITIES_DIR)/freertos

VPATH += $(FREERTOS_DIR) \
         $(FREERTOS_DIR)/freertos_middleware/Source \
         $(FREERTOS_DIR)/freertos_middleware/Source/CMSIS_RTOS_V2 \
         $(FREERTOS_DIR)/freertos_middleware/Source/portable \
         $(FREERTOS_DIR)/freertos_middleware/Source/portable/GCC/ARM_CM4F \
         $(FREERTOS_DIR)/freertos_middleware/Source/portable/MemMang

INCLUDES += -I$(FREERTOS_DIR) -I$(FREERTOS_DIR)/freertos_middleware/Source -I$(FREERTOS_DIR)/freertos_middleware/Source/include -I$(FREERTOS_DIR)/freertos_middleware/Source/CMSIS_RTOS_V2 -I$(FREERTOS_DIR)/freertos_middleware/Source/portable/GCC/ARM_CM4F

#/* Ensure utilities headers (e.g. gpio_control) are visible when building apps */
INCLUDES += -I$(UTILITIES_DIR) -I$(UTILITIES_DIR)/gpio_control

#/* Force soft-float to avoid generating VFP instructions on non-FPU SAM4S variants */
CFLAGS += -mfloat-abi=soft -U__VFP_FP__

SRC += app_freertos.c \
       freertos_delay.c \
       freertos_platform.c \
       freertos_middleware/Source/tasks.c \
       freertos_middleware/Source/timers.c \
       freertos_middleware/Source/queue.c \
       freertos_middleware/Source/list.c \
       freertos_middleware/Source/event_groups.c \
       freertos_middleware/Source/stream_buffer.c \
       freertos_middleware/Source/croutine.c \
       freertos_middleware/Source/portable/MemMang/heap_4.c \
       freertos_middleware/Source/portable/GCC/ARM_CM4F/port.c \
       freertos_middleware/Source/CMSIS_RTOS_V2/cmsis_os2.c
