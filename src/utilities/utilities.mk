UTILITIES_DIR = $(MMCULIB_DIR)/../utilities

include $(foreach utility, $(UTILITIES), $(UTILITIES_DIR)/$(utility)/$(utility).mk)
# Remove duplicates
UTILITIES := $(sort $(UTILITIES))

# Perform second pass for utilities that depend on other utilities
include $(foreach utility, $(UTILITIES), $(UTILITIES_DIR)/$(utility)/$(utility).mk)
UTILITIES := $(sort $(UTILITIES))

VPATH += $(UTILITIES_DIR)
INCLUDES += -I$(UTILITIES_DIR)
