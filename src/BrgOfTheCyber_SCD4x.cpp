#include "BrgOfTheCyber_SCD4x.h"

BOTC_SCD4x::BOTC_SCD4x()
{
  // Конструктор
}

bool BOTC_SCD4x::begin()
{
  _i2cPort = &Wire;
  _i2cPort->begin();
  
  // Остановка предыдущих измерений
  stopPeriodicMeasurement();
  delay(500);
  
  // Запуск периодических измерений
  return sendCommand(BRG_SCD4X_COMMAND_START_PERIODIC_MEASUREMENT);
}

bool BOTC_SCD4x::stopPeriodicMeasurement()
{
  _i2cPort->beginTransmission(BRG_SCD4X_ADDRESS);
  _i2cPort->write(BRG_SCD4X_COMMAND_STOP_PERIODIC_MEASUREMENT >> 8);
  _i2cPort->write(BRG_SCD4X_COMMAND_STOP_PERIODIC_MEASUREMENT & 0xFF);
  
  if (_i2cPort->endTransmission() != 0)
    return false;
  
  delay(500);
  return true;
}

bool BOTC_SCD4x::getDataReadyStatus()
{
  _i2cPort->beginTransmission(BRG_SCD4X_ADDRESS);
  _i2cPort->write(BRG_SCD4X_COMMAND_GET_DATA_READY_STATUS >> 8);
  _i2cPort->write(BRG_SCD4X_COMMAND_GET_DATA_READY_STATUS & 0xFF);
  
  if (_i2cPort->endTransmission() != 0)
    return false;
  
  delay(1);
  
  _i2cPort->requestFrom((uint8_t)BRG_SCD4X_ADDRESS, (uint8_t)3);
  
  if (_i2cPort->available())
  {
    uint8_t data[2];
    data[0] = _i2cPort->read();
    data[1] = _i2cPort->read();
    uint8_t crc = _i2cPort->read();
    
    uint8_t expectedCRC = computeCRC8(data, 2);
    if (crc != expectedCRC)
      return false;
    
    uint16_t response = (uint16_t)data[0] << 8 | data[1];
    
    // Если младшие 11 бит не равны 0 → данные готовы
    return ((response & 0x07FF) != 0x0000);
  }
  
  return false;
}

bool BOTC_SCD4x::readMeasurement()
{
  if (!getDataReadyStatus())
    return false;

  _i2cPort->beginTransmission(BRG_SCD4X_ADDRESS);
  _i2cPort->write(BRG_SCD4X_COMMAND_READ_MEASUREMENT >> 8);
  _i2cPort->write(BRG_SCD4X_COMMAND_READ_MEASUREMENT & 0xFF);
  
  if (_i2cPort->endTransmission() != 0)
    return false;
  
  delay(1);
  
  _i2cPort->requestFrom((uint8_t)BRG_SCD4X_ADDRESS, (uint8_t)9);
  
  if (_i2cPort->available())
  {
    uint8_t bytes[9];
    for (int i = 0; i < 9; i++)
    {
      bytes[i] = _i2cPort->read();
    }
    
    // Проверка CRC для CO2 (первые 3 байта)
    uint8_t co2Data[2] = {bytes[0], bytes[1]};
    uint8_t co2CRC = bytes[2];
    
    if (computeCRC8(co2Data, 2) != co2CRC)
      return false;
    
    // Конвертация байтов CO2 в значение
    co2 = (uint16_t)bytes[0] << 8 | bytes[1];
    
    // Игнорируем температуру и влажность (байты 3-8)
    
    return true;
  }
  
  return false;
}

uint16_t BOTC_SCD4x::getCO2()
{
  return co2;
}

bool BOTC_SCD4x::sendCommand(uint16_t command)
{
  _i2cPort->beginTransmission(BRG_SCD4X_ADDRESS);
  _i2cPort->write(command >> 8);
  _i2cPort->write(command & 0xFF);
  
  return (_i2cPort->endTransmission() == 0);
}

uint8_t BOTC_SCD4x::computeCRC8(uint8_t data[], uint8_t len)
{
  uint8_t crc = 0xFF;
  
  for (uint8_t x = 0; x < len; x++)
  {
    crc ^= data[x];
    
    for (uint8_t i = 0; i < 8; i++)
    {
      if ((crc & 0x80) != 0)
        crc = (uint8_t)((crc << 1) ^ 0x31);
      else
        crc <<= 1;
    }
  }
  
  return crc;
}