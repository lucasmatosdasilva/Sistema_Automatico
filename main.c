#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "vl53l0x.h"
#include "hardware/i2c.h"
#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include "pico/time.h"
#include "configura_geral.h"
#include "mqtt_lwip.h"

// Distâncias de referência (em mm)
#define DISTANCIA_SEGURA 600
#define DISTANCIA_ALERTA 130

// Mapeamento de pinos
#define PINO_SERVO       SERVO_TRAVA_PIN
#define BUZZER_A         BUZZER_A_PIN
#define BUZZER_B         BUZZER_B_PIN
#define LED_VERMELHO     LED_RGB_VERMELHO_PIN
#define LED_VERDE        LED_RGB_VERDE_PIN
#define LED_AZUL         LED_RGB_AZUL_PIN

// Enum de zonas
typedef enum {
    ZONA_DESCONHECIDA = 0,
    ZONA_SEGURA,
    ZONA_ALERTA,
    ZONA_CRITICA
} zona_t;

// Fila externa
extern QueueHandle_t fila_mqtt;

// Função estilo Arduino
int map(int x, int in_min, int in_max, int out_min, int out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// LEDs
void set_led_rgb(bool r, bool g, bool b) {
    gpio_put(LED_VERMELHO, r);
    gpio_put(LED_VERDE, g);
    gpio_put(LED_AZUL, b);
}

// Servo
void trava_segurança_ativa() {
    // Ajuste para uma posição de "trava ativada"
    pwm_set_gpio_level(PINO_SERVO, 1100);  // Menor valor de PWM para uma posição mais fechada (aproximadamente 0º)
}

void trava_segurança_desativa() {
    // Ajuste para a posição de "trava desativada"
    pwm_set_gpio_level(PINO_SERVO, 2200);  // Maior valor de PWM para uma posição mais aberta (aproximadamente 180º)
}

// PWM
void configura_pwm_servo() {
    gpio_set_function(PINO_SERVO, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(PINO_SERVO);
    pwm_set_wrap(slice, 20000);
    pwm_set_clkdiv(slice, 64.f);
    pwm_set_enabled(slice, true);
}

void configura_pwm_buzzers() {
    gpio_set_function(BUZZER_A, GPIO_FUNC_PWM);
    gpio_set_function(BUZZER_B, GPIO_FUNC_PWM);
    uint slice_a = pwm_gpio_to_slice_num(BUZZER_A);
    uint slice_b = pwm_gpio_to_slice_num(BUZZER_B);
    pwm_set_clkdiv(slice_a, 125.0f);
    pwm_set_clkdiv(slice_b, 125.0f);
    pwm_set_enabled(slice_a, true);
    pwm_set_enabled(slice_b, true);
}

// Beep
void beep_duplo(int freq_hz, int duration_ms) {
    uint slice_a = pwm_gpio_to_slice_num(BUZZER_A);
    uint slice_b = pwm_gpio_to_slice_num(BUZZER_B);
    uint32_t wrap = 1000000 / freq_hz;
    uint32_t level = wrap / 2;
    pwm_set_wrap(slice_a, wrap);
    pwm_set_wrap(slice_b, wrap);
    pwm_set_gpio_level(BUZZER_A, level);
    pwm_set_gpio_level(BUZZER_B, level);
    sleep_ms(duration_ms);
    pwm_set_gpio_level(BUZZER_A, 0);
    pwm_set_gpio_level(BUZZER_B, 0);
}

void task_distancia_vl53l0x(void *params) {
    i2c_init(VL53L0X_I2C_PORT, 100 * 1000);
    gpio_set_function(VL53L0X_I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(VL53L0X_I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(VL53L0X_I2C_SDA_PIN);
    gpio_pull_up(VL53L0X_I2C_SCL_PIN);

    gpio_init(LED_VERDE);     gpio_set_dir(LED_VERDE, GPIO_OUT);
    gpio_init(LED_AZUL);      gpio_set_dir(LED_AZUL, GPIO_OUT);
    gpio_init(LED_VERMELHO);  gpio_set_dir(LED_VERMELHO, GPIO_OUT);

    configura_pwm_servo();
    configura_pwm_buzzers();
    trava_segurança_desativa();

    static vl53l0x_dev sensor_dev;
    if (!vl53l0x_init(&sensor_dev, VL53L0X_I2C_PORT)) {
        printf("ERRO: Falha ao inicializar VL53L0X\n");
        vTaskDelete(NULL);
        return;
    }

    vl53l0x_start_continuous(&sensor_dev, 0);
    printf("Sensor VL53L0X iniciado.\n");

    bool trava_acionada = false;
    zona_t zona_atual = ZONA_DESCONHECIDA;

    while (1) {
        uint16_t distancia = vl53l0x_read_range_continuous_millimeters(&sensor_dev);
        zona_t nova_zona = zona_atual;

        if (distancia == 65535) {
            printf("Leitura inválida ou timeout.\n");
        } else if (distancia > DISTANCIA_SEGURA) {
            nova_zona = ZONA_SEGURA;
        } else if (distancia > DISTANCIA_ALERTA) {
            nova_zona = ZONA_ALERTA;
        } else {
            nova_zona = ZONA_CRITICA;
        }

        if (nova_zona != zona_atual) {
            zona_atual = nova_zona;

            char msg[128];

            switch (zona_atual) {
                case ZONA_SEGURA:
                    printf("ZONA SEGURA: %d mm\n", distancia);
                    set_led_rgb(0, 1, 0);
                    if (trava_acionada) {
                        trava_segurança_desativa();
                        printf("Trava desativada\n");
                        snprintf(msg, sizeof(msg), "Trava de segurança desativada", distancia);
                        if (fila_mqtt != NULL) xQueueSend(fila_mqtt, &msg, pdMS_TO_TICKS(100));
                        trava_acionada = false;
                    }
                    break;

                case ZONA_ALERTA:
                    printf("ZONA DE ATENÇÃO: %d mm\n", distancia);
                    set_led_rgb(0, 0, 1);
                    break;

                case ZONA_CRITICA:
                    printf("ZONA CRÍTICA: %d mm\n", distancia);
                    set_led_rgb(1, 0, 0);
                    if (!trava_acionada) {
                        trava_segurança_ativa();
                        printf("Trava ativada\n");
                        snprintf(msg, sizeof(msg), "Trava de segurança ativada!", distancia);
                        if (fila_mqtt != NULL) xQueueSend(fila_mqtt, &msg, pdMS_TO_TICKS(100));
                        trava_acionada = true;
                    }
                    break;

                default:
                    break;
            }
        }

        // Beep e delay por zona
        if (zona_atual == ZONA_ALERTA) {
            int intervalo = map(distancia, DISTANCIA_ALERTA, DISTANCIA_SEGURA, 100, 800);
            beep_duplo(2000, 50);
            vTaskDelay(pdMS_TO_TICKS(intervalo));
        } else if (zona_atual == ZONA_CRITICA) {
            beep_duplo(3000, 100);
            vTaskDelay(pdMS_TO_TICKS(1000));
        } else {
            vTaskDelay(pdMS_TO_TICKS(150));
        }
    }
}
