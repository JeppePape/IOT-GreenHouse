#pragma once
#include "mqtt_client.h"

esp_mqtt_client_handle_t mqtt_init(esp_mqtt_client_handle_t client);
void mqtt_publish_string(const char *topic, const char *payload);
