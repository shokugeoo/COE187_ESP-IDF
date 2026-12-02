
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"

// HC-SR04 GPIO configuration
#define TRIG_PIN GPIO_NUM_5
#define ECHO_PIN GPIO_NUM_18

// Maximum echo waiting time
#define ECHO_TIMEOUT_US 30000

void ultrasonic_init(void)
{
    // Configure TRIG as output
    gpio_config_t trig_config = {
        .pin_bit_mask = (1ULL << TRIG_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&trig_config);

    // Configure ECHO as input
    gpio_config_t echo_config = {
        .pin_bit_mask = (1ULL << ECHO_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&echo_config);

    gpio_set_level(TRIG_PIN, 0);
}

float ultrasonic_read_distance(void)
{
    int64_t start_time;
    int64_t end_time;

    // Send 10 us trigger pulse
    gpio_set_level(TRIG_PIN, 0);
    esp_rom_delay_us(2);

    gpio_set_level(TRIG_PIN, 1);
    esp_rom_delay_us(10);
    gpio_set_level(TRIG_PIN, 0);

    // Wait for ECHO to become HIGH
    start_time = esp_timer_get_time();

    while (gpio_get_level(ECHO_PIN) == 0)
    {
        if (esp_timer_get_time() - start_time > ECHO_TIMEOUT_US)
        {
            return -1.0f;
        }
    }

    // Record start of echo pulse
    start_time = esp_timer_get_time();

    // Wait for ECHO to become LOW
    while (gpio_get_level(ECHO_PIN) == 1)
    {
        if (esp_timer_get_time() - start_time > ECHO_TIMEOUT_US)
        {
            return -1.0f;
        }
    }

    // Record end of echo pulse
    end_time = esp_timer_get_time();

    // Calculate pulse duration
    float pulse_duration = (float)(end_time - start_time);

    // Calculate distance in centimeters
    float distance = (pulse_duration * 0.0343f) / 2.0f;

    return distance;
}

void app_main(void)
{
    ultrasonic_init();

    printf("\nHC-SR04 Ultrasonic Sensor - ESP-IDF\n");
    printf("Starting distance measurement...\n\n");

    while (1)
    {
        float distance = ultrasonic_read_distance();

        if (distance < 0)
        {
            printf("No object detected or timeout!\n");
        }
        else
        {
            printf("Distance: %.2f cm\n", distance);
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
