#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "mqtt_lwip.h"
#include "configura_geral.h"
#include <stdio.h>
#include <string.h>

// Declaração da fila (assumindo que foi criada em main.c)
extern QueueHandle_t fila_mqtt;

#define INTERVALO_LOG_SERIAL 10  // Mostra no terminal a cada 10 mensagens

void task_mqtt_publicador(void *params) {
    int contador = 0;
    char mensagem[128];

    while (1) {
        // Aguarda mensagem da fila (sem timeout)
        if (xQueueReceive(fila_mqtt, &mensagem, portMAX_DELAY)) {
            if (cliente_mqtt_esta_conectado()) {
                publicar_mensagem_mqtt("/notificacoes/telegram", mensagem);

                if (contador % INTERVALO_LOG_SERIAL == 0) {
                    printf("[MQTT Task] Publicado #%d: %s\n", contador, mensagem);
                }

                contador++;
            } else {
                printf("[MQTT Task] Desconectado. Tentando reconectar...\n");
                iniciar_mqtt_cliente();
            }
        }
    }
}
