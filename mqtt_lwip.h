#ifndef MPU6500_H
#define MPU6500_H

#include "hardware/i2c.h"
#include <stdbool.h>

// Endereço padrão do MPU6500 (com AD0 em GND)
#define MPU6500_DEFAULT_ADDRESS 0x68

typedef struct {
    int16_t accel[3];
    int16_t gyro[3];
    int16_t temp;
} mpu6500_data_t;

/**
 * Inicializa o sensor MPU6500.
 * Retorna true se bem-sucedido, false em caso de falha.
 */
bool mpu6500_init(i2c_inst_t *i2c);

/**
 * Lê os dados crus do sensor MPU6500.
 * Retorna true se a leitura foi bem-sucedida, false se falhou.
 */
bool mpu6500_read_raw(i2c_inst_t *i2c, mpu6500_data_t *data);

#endif
