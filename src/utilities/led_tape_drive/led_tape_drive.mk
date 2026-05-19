LED_TAPE_DRIVE_DIR = $(UTILITIES_DIR)/led_tape_drive
LEDTAPE_DIR = $(MMCULIB_DIR)/ledtape

VPATH += $(LED_TAPE_DRIVE_DIR) $(LEDTAPE_DIR)
INCLUDES += -I$(LED_TAPE_DRIVE_DIR) -I$(LEDTAPE_DIR)

SRC += led_tape_drive.c ledtape.c ledbuffer.c