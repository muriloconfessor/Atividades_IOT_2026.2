
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#include "esp_err.h"
#include "wifi.h"
#include "mqtt_app.h"

#define MQTT_BROKER_URI "mqtt://10.169.154.83:1883"

#define MQTT_COMMAND_TOPIC "gotham/dpgc/murilo_caua_esdras/batsignal"

#define MQTT_STATUS_TOPIC "gotham/dpgc/murilo_caua_esdras/status"

#define WIFI_SSID "murilo"
#define WIFI_PASSWORD "123456789"

#define LED_GPIO GPIO_NUM_14

#define MQTT_CLIENT_ID "GOTHAM_NODE_B"

static void led_on(void)
{
    gpio_set_level(LED_GPIO, 1);
}

static void led_off(void)
{
    gpio_set_level(LED_GPIO, 0);
}

static void led_init(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    led_off();
}

static bool mqtt_text_equals(
    const char *data,
    int data_len,
    const char *expected
)
{
    int expected_len = strlen(expected);

    return data_len == expected_len &&
           strncmp(data, expected, expected_len) == 0;
}

static void on_mqtt_message(
    const char *topic,
    int topic_len,
    const char *payload,
    int payload_len
)
{
    if (!mqtt_text_equals(topic, topic_len, MQTT_COMMAND_TOPIC)) {
        return;
    }

    // Copia o payload para um buffer terminado em '\0'
    char comando[64];

    if (payload_len <= 0 || payload_len >= sizeof(comando)) {
        printf("Payload com tamanho invalido: %d\n", payload_len);
        return;
    }

    memcpy(comando, payload, payload_len);
    comando[payload_len] = '\0';

    // Remove espaços e quebras de linha no início
    char *inicio = comando;

    while (*inicio == ' ' || *inicio == '\t' ||
           *inicio == '\n' || *inicio == '\r') {
        inicio++;
    }

    // Remove espaços e quebras de linha no final
    char *fim = inicio + strlen(inicio);

    while (fim > inicio &&
           (fim[-1] == ' ' || fim[-1] == '\t' ||
            fim[-1] == '\n' || fim[-1] == '\r')) {
        fim--;
    }

    *fim = '\0';

    printf("Comando interpretado: [%s]\n", inicio);

    if (strcmp(inicio, "BAT_SIGNAL_ON") == 0) {

        printf("Comando recebido: LIGAR Bat-Sinal\n");

        led_on();

        // Publica o estado atualizado
        app_mqtt_publish(
            MQTT_STATUS_TOPIC,
            "LED_LIGADO"
        );
    }
    else if (strcmp(inicio, "BAT_SIGNAL_OFF") == 0) {

        printf("Comando recebido: DESLIGAR Bat-Sinal\n");

        led_off();

        // Publica o estado atualizado
        app_mqtt_publish(
            MQTT_STATUS_TOPIC,
            "LED_DESLIGADO"
        );
    }
    else {
        printf("Comando nao reconhecido.\n");
    }
}

void app_main(void)
{
    led_init();

    printf("Inicializando WIFI...\n");

    ESP_ERROR_CHECK(wifi_init());

    ESP_ERROR_CHECK(
        wifi_connect(WIFI_SSID, WIFI_PASSWORD)
    );

    printf("WIFI conectado com sucesso.\n");

    ESP_ERROR_CHECK(
        app_mqtt_start(
            MQTT_BROKER_URI,
            MQTT_CLIENT_ID
        )
    );

    printf("MQTT conectado com sucesso.\n");

    app_mqtt_set_message_callback(on_mqtt_message);

    ESP_ERROR_CHECK(
        app_mqtt_subscribe(MQTT_COMMAND_TOPIC)
    );

    printf("Aguardando comandos no topico batsignal...\n");
}
