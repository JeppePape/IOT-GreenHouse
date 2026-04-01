#pragma once
#include <stdbool.h>
#include "sdkconfig.h"

void wifi_init(void);
_Bool wifi_wait_for_connection(void);
void check_wifi_and_reset_led(void);
