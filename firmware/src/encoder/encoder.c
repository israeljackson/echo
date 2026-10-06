#include "encoder.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#define ENCODER_PIN GPIO_NUM_34

static const char *TAG = "ENCODER";
static volatile uint32_t pulse_count = 0;
static portMUX_TYPE encoder_mux = portMUX_INITIALIZER_UNLOCKED;

static void IRAM_ATTR encoder_isr_handler(void *arg){
    portENTER_CRITICAL_ISR(&encoder_mux);
    pulse_count++;
    portEXIT_CRITICAL_ISR(&encoder_mux);
}

void encoder_init(void){
    gpio_config_t encoder_config = {
        .pin_bit_mask = (1ULL << ENCODER_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_POSEDGE
    };

    ESP_ERROR_CHECK(gpio_config(&encoder_config));

    ESP_ERROR_CHECK(gpio_install_isr_service(0));

    ESP_ERROR_CHECK(
        gpio_isr_handler_add(
            ENCODER_PIN,
            encoder_isr_handler,
            NULL
        )
    );

    ESP_LOGI(TAG, "Encoder initialized on GPIO %d", ENCODER_PIN);
}

uint32_t encoder_get_count(void){
    uint32_t count;

    portENTER_CRITICAL(&encoder_mux);

    count = pulse_count;

    portEXIT_CRITICAL(&encoder_mux);

    return count;
}

uint32_t encoder_get_and_reset_count(void){
    uint32_t count;

    portENTER_CRITICAL(&encoder_mux);

    count = pulse_count;
    pulse_count = 0;

    portEXIT_CRITICAL(&encoder_mux);

    return count;
}