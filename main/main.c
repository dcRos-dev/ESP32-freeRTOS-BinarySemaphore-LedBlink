#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/gpio.h"


//Define dei GPIO
#define PIN_LED1 GPIO_NUM_2
#define PIN_LED2 GPIO_NUM_4

SemaphoreHandle_t sem; 

// Task generico applicabile ad entrambi i led
void task_led( void *pvParameter){
   
    int pin_da_usare = (int)pvParameter;

    gpio_reset_pin(pin_da_usare);
    gpio_set_direction(pin_da_usare, GPIO_MODE_OUTPUT);

    while(1){

        // Attende per il semaforo 
        xSemaphoreTake(sem, portMAX_DELAY);

        // Accendo il led ( Setto il pin a 1)
        gpio_set_level(pin_da_usare, 1); 
        printf("PIN ALTO \n");

        // Attendo un secondo e spengo il led
        vTaskDelay(pdMS_TO_TICKS(1000));
        gpio_set_level(pin_da_usare, 0); 
        printf("PIN BASSO \n");

        // Rilascio il semaforo
        xSemaphoreGive(sem);

        //Attendo 10 tick, per evitare la starvation 
        //Altrimenti potrebbe essere eseguito sempre lo stesso task
        vTaskDelay(pdMS_TO_TICKS(10));

    }
}



void app_main(void)
{
    // Essendo due led posso usare un Semaforo bianrio
    sem = xSemaphoreCreateBinary();
    // Inizializzo il primo gettone del semaforo
    xSemaphoreGive(sem);


    // Creo il task per il PIN_LED1
    xTaskCreate(task_led, "task_led_1", 2048, (void *)PIN_LED1, 5, NULL);

    // Creo il task per il PIN_LED2
    xTaskCreate( task_led, "task_led_2",2048,(void *)PIN_LED2, 5, NULL);
}