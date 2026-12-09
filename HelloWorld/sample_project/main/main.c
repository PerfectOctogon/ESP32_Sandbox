#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "esp_attr.h"

static volatile int button_pressed = 0;

static void IRAM_ATTR button_isr(void *args){
    button_pressed = 1;
}

void app_main(void)
{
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

    gpio_reset_pin(5);

    gpio_set_direction(5, GPIO_MODE_INPUT);
    gpio_set_direction(8, GPIO_MODE_OUTPUT);
    gpio_set_pull_mode(5, GPIO_PULLUP_ONLY);

    gpio_set_intr_type(5, GPIO_INTR_NEGEDGE);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(5, button_isr, NULL);

    int is_on = 0;

    while(1){

        // if the previous read was 1, but the current read is 0, the button was pressed
        if(button_pressed){
            vTaskDelay(pdMS_TO_TICKS(200));
            button_pressed = 0;
            is_on = !is_on;
            gpio_set_level(8, is_on);
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
