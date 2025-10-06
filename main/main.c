#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


void app_main(void)
{
    printf("Hello World!");

    static uint8_t s_led_state = 0;

    gpio_reset_pin(7);
    gpio_set_direction(7, GPIO_MODE_OUTPUT);

    while (1) 
    {
        gpio_set_level(7, s_led_state);
        s_led_state = !s_led_state;
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}
