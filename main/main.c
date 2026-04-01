#include "sdkconfig.h"
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "rgb.h"
#include "wifi.h"
#include "mqtt.h"
#include "tsl2591.h"
#include "dht11.h"
#include "pump.h"

static const char *TAG = "main";

// Function to initialize NVS with error handling for "no free pages" or "new version found"
esp_err_t nvs_initialize(void) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_LOGW("NVS", "NVS flash needs to be erased, performing erase.");
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_LOGI("NVS", "NVS initialized successfully");
    return ret;

}

static void read_and_publish_dht11_data(void) {
    int humidity = 0, temperature = 0;
    if (dht11_read_data(&humidity, &temperature) == 0) {
        printf("Temperature: %d°C, Humidity: %d%%\n", temperature, humidity);
        char temp_str[16], hum_str[16];
        sprintf(temp_str, "%d", temperature);
        sprintf(hum_str, "%d", humidity);
        rgb_led_set_color(255, 255, 255);
        mqtt_publish_string(CONFIG_MQTT_TOPIC_TEMPERATURE, temp_str);
        mqtt_publish_string(CONFIG_MQTT_TOPIC_HUMIDITY, hum_str);
        vTaskDelay(100 / portTICK_PERIOD_MS);
    } else {
        printf("Failed to read data from DHT11 sensor\n");
    }
}

static void read_and_publish_tsl2591_data(void) {
    uint16_t lux = tsl2591_get_lux();
    printf("Light Level: %d lux\n", lux);
    char lux_str[16];
    sprintf(lux_str, "%d", lux);
    rgb_led_set_color(255, 255, 255);
    mqtt_publish_string(CONFIG_MQTT_TOPIC_LIGHT, lux_str);
    vTaskDelay(100 / portTICK_PERIOD_MS);
}

void app_main(void) {
    // Initialize NVS
    nvs_initialize();
    // Initialize RGB and Wifi
    rgb_led_init();
    wifi_init();
    wifi_wait_for_connection();
    
    // Initialize MQTT
    mqtt_init(NULL);

    // Initialize I2C for TSL2591
    i2c_master_init();
    tsl2591_init();
    pump_control_init();

   while (1) {
        read_and_publish_dht11_data();
        read_and_publish_tsl2591_data();
        control_pump_based_on_humidity();
        check_wifi_and_reset_led();
        vTaskDelay(60000 / portTICK_PERIOD_MS);  // Wait for 1 minute
    }
}
