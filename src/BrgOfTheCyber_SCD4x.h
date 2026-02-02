#ifndef __BRG_OF_THE_CYBER_SCD4X_H__
#define __BRG_OF_THE_CYBER_SCD4X_H__

#include <Arduino.h>
#include <Wire.h>

#define BRG_SCD4X_ADDRESS 0x62

// Основные команды
#define BRG_SCD4X_COMMAND_START_PERIODIC_MEASUREMENT  0x21b1
#define BRG_SCD4X_COMMAND_READ_MEASUREMENT            0xec05
#define BRG_SCD4X_COMMAND_STOP_PERIODIC_MEASUREMENT   0x3f86
#define BRG_SCD4X_COMMAND_GET_DATA_READY_STATUS       0xe4b8

class BOTC_SCD4x
{
public:
  BOTC_SCD4x();
  
  // Простая инициализация
  bool begin();
  
  // Остановка измерений
  bool stopPeriodicMeasurement();
  
  // Проверка готовности данных
  bool getDataReadyStatus();
  
  // Чтение измерения
  bool readMeasurement();
  
  // Получение CO2
  uint16_t getCO2();

private:
  TwoWire *_i2cPort = NULL;
  
  // Данные CO2
  uint16_t co2 = 0;
  
  // Отправка команды
  bool sendCommand(uint16_t command);
  
  // Проверка CRC
  uint8_t computeCRC8(uint8_t data[], uint8_t len);
};

#endif