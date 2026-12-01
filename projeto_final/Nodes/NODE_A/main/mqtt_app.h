
#ifndef MQTT_APP_H
#define MQTT_APP_H

#include "esp_err.h"
#include <stdbool.h>

// Callback para receber mensagens MQTT
typedef void (*mqtt_message_callback_t)(
    const char *topic,
    int topic_len,
    const char *payload,
    int payload_len
);

esp_err_t app_mqtt_start(
    const char *broker_uri,
    const char *client_id
);

esp_err_t app_mqtt_publish(
    const char *topic,
    const char *payload,
    bool retain
);

// Registra a função que receberá mensagens MQTT
void app_mqtt_set_message_callback(
    mqtt_message_callback_t callback
);

#endif
