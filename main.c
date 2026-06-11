#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"

#define PIN_TRIG        GPIO_NUM_5
#define PIN_ECHO        GPIO_NUM_17
#define DISTANCIA_CORTE 15

void app_main(void) {
    // Inicialização e configuração dos pinos de controle
    gpio_reset_pin(PIN_TRIG);
    gpio_set_direction(PIN_TRIG, GPIO_MODE_OUTPUT);
    
    gpio_reset_pin(PIN_ECHO);
    gpio_set_direction(PIN_ECHO, GPIO_MODE_INPUT);

    printf("[SISTEMA] Sensor Ultrassonico inicializado no ESP-IDF.\n");

    while (1) {
        // Garante pulso em nível baixo antes do gatilho
        gpio_set_level(PIN_TRIG, 0);
        esp_rom_delay_us(2);
        
        // Envia o pulso de gatilho de 10 microsegundos
        gpio_set_level(PIN_TRIG, 1);
        esp_rom_delay_us(10);
        gpio_set_level(PIN_TRIG, 0);

        // Aguarda o início do sinal Echo (mudar de LOW para HIGH)
        int64_t timeout = esp_timer_get_time();
        while (gpio_get_level(PIN_ECHO) == 0) {
            if (esp_timer_get_time() - timeout > 20000) break; // Timeout de proteção
        }

        int64_t tempo_inicio = esp_timer_get_time();

        // Mede o tempo em que o sinal permanece em nível HIGH
        while (gpio_get_level(PIN_ECHO) == 1) {
            if (esp_timer_get_time() - tempo_inicio > 40000) break; // Timeout de proteção
        }
        
        int64_t tempo_fim = esp_timer_get_time();
        int64_t duracao = tempo_fim - tempo_inicio;

        // Cálculo de distânci
        int distancia = (int)(duracao * 0.034 / 2);

        
        printf("[INFO] Distancia atual: %d cm\n", distancia);

        if (distancia > 0 && distancia <= DISTANCIA_CORTE) {
            printf("[STATUS] Vaga Ocupada! Carro detectado.\n");
        } else {
            printf("[STATUS] Vaga Livre.\n");
        }

        vTaskDelay(pdMS_TO_TICKS(600));
    }
}
