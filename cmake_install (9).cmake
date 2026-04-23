#ifndef TASK_MQTT_H
#define TASK_MQTT_H

/**
 * @brief Task responsável por publicar mensagens MQTT periodicamente.
 * Deve ser criada após a conexão Wi-Fi estar estabelecida.
 */
void task_mqtt_publicador(void *params);

#endif // TASK_MQTT_H
