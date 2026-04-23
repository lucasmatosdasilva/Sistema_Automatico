#ifndef CONFIGURA_GERAL_H
#define CONFIGURA_GERAL_H

// ==============================
// --- Configurações da Rede Wi-Fi ---
// #define WIFI_SSID       "TP-Link_IoT_D3DB_5G"
// #define WIFI_PASSWORD   "12345678"
#define WIFI_SSID       "Galaxy A36"
#define WIFI_PASSWORD   "35246Jr@"

// ==============================
// --- Configurações do Broker MQTT ---
#define MQTT_BROKER_IP    "192.168.95.115" 
#define MQTT_BROKER_PORT  1883

// ==============================
// --- Identificação do Dispositivo ---
#define DEVICE_ID "Freio_automatico"

// ==============================
// --- Tópicos MQTT ---
#define TOPICO_PUBLICACAO_LUZ "/notificacoes/telegram"

// ==============================
// --- I2C para VL53L0X (Sensor de distância) ---
#define VL53L0X_I2C_PORT     i2c1
#define VL53L0X_I2C_SDA_PIN  2
#define VL53L0X_I2C_SCL_PIN  3

// ==============================
// --- I2C para MPU-6500 (Sensor IMU) ---
#define MPU6500_I2C_PORT     i2c0
#define MPU6500_I2C_SDA_PIN  0
#define MPU6500_I2C_SCL_PIN  1

// ==============================
// --- Pinos para LED RGB ---
#define LED_RGB_VERMELHO_PIN  13  // Saída com resistor de 220Ω
#define LED_RGB_VERDE_PIN     11  // Saída com resistor de 220Ω
#define LED_RGB_AZUL_PIN      12  // Saída com resistor de 150Ω

// ==============================
// --- Pinos para Buzzers ---
#define BUZZER_A_PIN          21  // Via transistor
#define BUZZER_B_PIN          10  // Conectado direto

// ==============================
// --- Pino para Servo Motor (Trava de segurança) ---
#define SERVO_TRAVA_PIN       16  // Controle PWM

#endif // CONFIGURA_GERAL_H
