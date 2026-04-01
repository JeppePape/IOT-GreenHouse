#include "sdkconfig.h"
#include "pump.h"
#include <stdio.h>
#include "driver/gpio.h"
#include "driver/adc.h"

#define PUMP_CONTROL_PIN GPIO_NUM_1
#define HUMIDITY_SENSOR_PIN ADC1_CHANNEL_0
#define DRY_READING 1841
#define WET_READING 1440
#define HUMIDITY_THRESHOLD 50

void pump_control_init() {
    gpio_set_direction(PUMP_CONTROL_PIN, GPIO_MODE_OUTPUT);
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(HUMIDITY_SENSOR_PIN, ADC_ATTEN_DB_11);
}

int read_humidity_percentage() {
    int raw_value = adc1_get_raw(HUMIDITY_SENSOR_PIN);
    int min_value = WET_READING;
    int max_value = DRY_READING;
    if (raw_value < min_value) raw_value = min_value;
    if (raw_value > max_value) raw_value = max_value;
    int scaled_value = 100 - ((raw_value - min_value) * 100 / (max_value - min_value));
    return scaled_value;
}

void control_pump_based_on_humidity() {
    int humidity_percentage = read_humidity_percentage();
    int raw_humidity_value = adc1_get_raw(HUMIDITY_SENSOR_PIN);
    char temp_soil_hum[16];
    sprintf(temp_soil_hum, "%d%%", humidity_percentage);
    printf("Raw ADC Value: %d, Humidity Percentage: %d%%\n", raw_humidity_value, humidity_percentage);

    if (humidity_percentage < HUMIDITY_THRESHOLD) {
        gpio_set_level(PUMP_CONTROL_PIN, 1);
        printf("Pump turned ON due to low humidity.\n");
    } else {
        gpio_set_level(PUMP_CONTROL_PIN, 0);
        printf("Pump turned OFF due to sufficient humidity.\n");
    }
}
