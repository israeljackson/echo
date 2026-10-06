#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "motor/motor.h"
#include "encoder/encoder.h"
#include "esp_timer.h"
#include "esp_log.h"
// #include "driver/gpio.h" // Removed manual GPIO conflict

static const char *TAG = "ECHO";

void app_main(void)
{
    ESP_LOGI(TAG, "Boot");

    motor_init();
    encoder_init();

    ESP_LOGI(TAG, "Forward - Testing Max Power");

    motor_forward();
    
    // TEST AT 100%. If it spins here, your hardware is fine, 
    // and you just need to map out your minimum start speed.
    motor_set_speed(100); 

    int64_t previous_time = esp_timer_get_time();

    // Keep the task alive indefinitely so the PWM signal continues
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(100));

        int64_t current_time = esp_timer_get_time();

        uint32_t pulses = encoder_get_and_reset_count();

        int64_t elapsed_us = current_time - previous_time;

        previous_time = current_time;

        float rpm = ((float)pulses * 60000000.0f) / ((float)ENCODER_PPR * (float)elapsed_us);

        ESP_LOGI(
            TAG, 
            "Pulses: %lu | RPM: %.1f",
            (unsigned long)pulses, 
            rpm
        );
    }
}