#include <stdio.h>
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#define LED_PIN GPIO_NUM_12
#define BUTTON_PIN GPIO_NUM_14

int led_on = 0;




void app_main(void)
{
    gpio_reset_pin(LED_PIN);
    gpio_reset_pin(BUTTON_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_PIN, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(BUTTON_PIN, GPIO_INTR_NEGEDGE);

    srand(time(NULL));
    
    while (1)
    {
        printf("\nGet ready...\n");

        int delay = (rand() % 3000) + 2000;
        vTaskDelay(delay / portTICK_PERIOD_MS);

        gpio_set_level(LED_PIN, 1);
        led_on = 1;
        int start_time = esp_timer_get_time();

        printf("GO! Press the button!\n");

        while (led_on) {
            if (gpio_get_level(BUTTON_PIN) == 0) {
                int reaction_time = (esp_timer_get_time() - start_time) / 1000;
                printf("Your reaction time: %d ms\n", reaction_time);
                gpio_set_level(LED_PIN, 0);
                led_on = 0;
            }
        }
        vTaskDelay(2000);
    }
}