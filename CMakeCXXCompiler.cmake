#ifndef TASK_MQTT_H
#define TASK_MQTT_H

/**
 * @brief Task responsável por publicar mensagens MQTT no tópico "dados/luminosidade".
 * A mensagem pode conter valores simulados ou reais, dependendo do projeto.
 */
void task_mqtt_publicador(void *params);

#endif // TASK_MQTT_H
