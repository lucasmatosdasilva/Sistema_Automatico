#include <stdio.h>
#include "pico/stdlib.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"  // <- Necessário para usar filas


#include "wifi_task.h"      // Task responsável por conectar no Wi-Fi
#include "mqtt_lwip.h"      // Cliente MQTT (iniciar_mqtt_cliente)
#include "task_mqtt.h"      // Task que publica mensagens MQTT
#include "sensor_dist_vl53l0x_task.h"
#include "sensor_giroscopio_mpu6500_task.h"

// Fila global para mensagens MQTT
QueueHandle_t fila_mqtt;
QueueHandle_t fila_alertas_mqtt;  // <- NOVA FILA PARA ALERTAS DO GIROSCÓPIO




int main() {
    
    stdio_init_all();
    sleep_ms(2000);
    printf("Sistema iniciando...\n");

    //  Criação da fila MQTT: 10 mensagens de até 128 bytes
    fila_mqtt = xQueueCreate(10, sizeof(char[128]));
    if (fila_mqtt == NULL) {
        printf("Erro ao criar a fila MQTT!\n");
        while (1);  // Trava se falhar
    }

    // 🔌 Inicialização das Tasks
    xTaskCreate(wifi_task, "WiFi_Task", 2048, NULL, 1, NULL);              // 8 KB
    xTaskCreate(task_distancia_vl53l0x, "VL53L0X_Task", 1024, NULL, 2, NULL);
    xTaskCreate(task_sensor_giroscopio_mpu6500, "MPU6500_Task", 1024, NULL, 1, NULL);  // 4 KB
    xTaskCreate(task_mqtt_publicador, "MQTT_Pub_Task", 1024, NULL, 1, NULL);  // 4 KB


    // Inicia o scheduler do FreeRTOS
    vTaskStartScheduler();

    // Nunca deve chegar aqui
    while (true) {};
}
