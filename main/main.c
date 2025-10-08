#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_mac.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include <stdlib.h>
#include <string.h>
#include "soc/soc_caps.h"

static int adc_raw[2][10];

// credit to: https://github.com/espressif/esp-idf/blob/v5.5.1/examples/peripherals/adc/oneshot_read/main/oneshot_read_main.c
void app_main(void)
{

    const static char *TAG = "EXAMPLE";
    printf("Hello World!");

    static uint8_t s_led_state = 0;

    gpio_reset_pin(7);
    gpio_set_direction(7, GPIO_MODE_OUTPUT);

    // test if the flash was successful with 3 blinks
    for (int i = 0; i < 3; i++)
    {
        gpio_set_level(7, s_led_state);
        s_led_state = !s_led_state;
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }

    // ADC read on GPIO04
    adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t init_config1 = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config1, &adc1_handle));

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_12,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, 4, &config));

    while (1)
    {

        ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, 4, &adc_raw[0][1]));
        ESP_LOGI(TAG, "ADC%d Channel[%d] Raw Data: %d", ADC_UNIT_1 + 1, 4, adc_raw[0][1]);
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

}
