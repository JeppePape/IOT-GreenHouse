#pragma once
#include "esp_err.h"

esp_err_t tsl2591_init(void);
uint16_t tsl2591_get_lux(void);
esp_err_t i2c_master_init(void);
