#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "esp_attr.h"
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"
#include "driver/uart.h"

static volatile int button_pressed = 0;

static void IRAM_ATTR button_isr(void *args){
    button_pressed = 1;
}

ledc_timer_config_t timer = {
    .speed_mode         = LEDC_LOW_SPEED_MODE,
    .timer_num          = LEDC_TIMER_0,
    .duty_resolution    = LEDC_TIMER_13_BIT,
    .freq_hz            = 5000,
    .clk_cfg            = LEDC_AUTO_CLK,
};

ledc_channel_config_t channel = {
    .speed_mode         = LEDC_LOW_SPEED_MODE,
    .channel            = LEDC_CHANNEL_0,
    .timer_sel          = LEDC_TIMER_0,
    .gpio_num           = 8,
    .duty               = 0,
    .hpoint             = 0
};

uart_config_t uart_config = {
    .baud_rate          = 115200,
    .data_bits          = UART_DATA_8_BITS,
    .parity             = UART_PARITY_DISABLE,
    .stop_bits          = UART_STOP_BITS_1,
    .flow_ctrl          = UART_HW_FLOWCTRL_DISABLE
};

adc_oneshot_unit_handle_t adc;

adc_oneshot_unit_init_cfg_t unit_cfg = {
    .unit_id            = ADC_UNIT_1
};

adc_oneshot_chan_cfg_t chan_cfg = {
    .atten              = ADC_ATTEN_DB_12,
    .bitwidth           = ADC_BITWIDTH_DEFAULT
};

void app_main(void)
{
    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    ESP_ERROR_CHECK(ledc_channel_config(&channel));

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, ADC_CHANNEL_5, &chan_cfg));

    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_1, 1024, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_NUM_1, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_NUM_1, GPIO_NUM_4, GPIO_NUM_5, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    // ___________ BLINKING LED ________________ //
    // gpio_reset_pin(10);
    // gpio_set_direction(10, GPIO_MODE_OUTPUT);

    // while(1){
    //     gpio_set_level(10, 1);
    //     vTaskDelay(pdMS_TO_TICKS(500));
    //     gpio_set_level(10, 0);
    //     vTaskDelay(pdMS_TO_TICKS(500));
    // }

    // ____________ LIGHT ON PRESS ______________ //

    // gpio_reset_pin(5);

    // gpio_set_direction(5, GPIO_MODE_INPUT);
    // gpio_set_direction(8, GPIO_MODE_OUTPUT);
    // gpio_set_pull_mode(5, GPIO_PULLUP_ONLY);

    // while(1){
    //     gpio_set_level(8, !gpio_get_level(5));
    //     vTaskDelay(pdMS_TO_TICKS(100));
    // }

    // ___________ TOGGLE LIGHT _________________ //

    // gpio_reset_pin(5);

    // gpio_set_direction(5, GPIO_MODE_INPUT);
    // gpio_set_direction(8, GPIO_MODE_OUTPUT);
    // gpio_set_pull_mode(5, GPIO_PULLUP_ONLY);

    // int is_on = 0;

    // int previous = 0;
    // int current = 0;

    // while(1){
    //     // get the current read
    //     current = gpio_get_level(5);

    //     // if the previous read was 1, but the current read is 0, the button was pressed
    //     if(previous == 1 && !current){
    //         is_on = !is_on;
    //     }

    //     // update the previous read
    //     previous = current;

    //     gpio_set_level(8, is_on);
    //     vTaskDelay(pdMS_TO_TICKS(100));
    // }

    // ___________ TOGGLE LIGHT WITH INTERRUPT _________________ //

    // gpio_reset_pin(5);

    // gpio_set_direction(5, GPIO_MODE_INPUT);
    // gpio_set_direction(8, GPIO_MODE_OUTPUT);
    // gpio_set_pull_mode(5, GPIO_PULLUP_ONLY);

    // gpio_set_intr_type(5, GPIO_INTR_NEGEDGE);

    // gpio_install_isr_service(0);
    // gpio_isr_handler_add(5, button_isr, NULL);

    // int is_on = 0;

    // while(1){

    //     if(button_pressed){
    //         vTaskDelay(pdMS_TO_TICKS(200));
    //         button_pressed = 0;
    //         is_on = !is_on;
    //         gpio_set_level(8, is_on);
    //     }

    //     vTaskDelay(pdMS_TO_TICKS(100));
    // }

    // _____________ BREATHING LED ________________ //
    // duty ranges from 0 - 8191

    // int duty = 0;
    // int increasing = 1;

    // while(1){
    //     if(duty > 8191 && increasing){
    //         increasing = 0;
    //         duty = 8191;
    //     }
    //     else if(duty < 0 && !increasing){
    //         increasing = 1;
    //         duty = 0;
    //     }


    //     ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
    //     ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

    //     duty = (increasing) ? duty + 10 : duty - 10;

    //     vTaskDelay(pdMS_TO_TICKS(10));
    // }

    // _____________ READING POTENTIOMETER ________________ //

    // while(1){
    //     int raw;
    //     ESP_ERROR_CHECK(adc_oneshot_read(adc, ADC_CHANNEL_5, &raw));

    //     int duty = (raw * 8191) / 3300;

    //     ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
    //     ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);

    //     vTaskDelay(pdMS_TO_TICKS(200));
    // }

    // _____________ UART COMMUNICATION ________________ //
    // const char * msg = "Hello world!\n";
    // char buf[64];

    // uart_write_bytes(UART_NUM_1, msg, strlen(msg));

    // int n = uart_read_bytes(UART_NUM_1, buf, sizeof(buf) - 1, pdMS_TO_TICKS(100));

    // printf("received %d bytes: %s", n, buf);
}
