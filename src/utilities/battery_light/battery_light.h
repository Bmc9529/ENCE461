#ifndef BATTERY_LIGHT_H
#define BATTERY_LIGHT_H

#include "pio.h"
#include "adc.h"
#include <stdbool.h>
#include <stdint.h>
#include "target.h"
#include "panic.h"


void bat_light_int(void);

bool check_battery(void);

#endif /* BATTERY_LIGHT_H */