DISPLAY_DIR = $(UTILITIES_DIR)/display

VPATH += $(DISPLAY_DIR)
INCLUDES += -I$(DISPLAY_DIR)

SRC += display.c display_bitmaps.c