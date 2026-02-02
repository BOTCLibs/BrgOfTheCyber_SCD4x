[![latest](https://img.shields.io/badge/release-v1.0.0-00DD00)](https://github.com/BOTCLibs/BrgOfTheCyber_SCD4x/releases/latest)
[![Foo](https://img.shields.io/badge/%E2%82%BD%24%E2%82%AC%20Support-Autor-blue.svg?style=flat-square)](https://new.donatepay.ru/@m0ll1s)
[![Foo](https://img.shields.io/badge/README-РУССКИЙ-blueviolet.svg?style=flat-square)](https://github-com.translate.goog/BOTCLibs/BrgOfTheCyber_SCD4x?_x_tr_sl=en&_x_tr_tl=ru)  


# BrgOfTheCyber_SCD4x
A simplified library for working with the carbon dioxide microcircuit. SCD40(41)
- Displays only the value CO2 (ppm)

*— This is an automatic translation, may be incorrect in some places. See sources and examples!*

### Compatibility
Compatible with all Arduino platforms.

### Dependencies
- Wire (for external SCD40(41))

## Content
- [Usage](#usage)
- [Versions](#versions)
- [Install](#install)
- [Bugs and feedback](#feedback)

<a id="usage"></a>

## Usage
### Query functions
Processing a request for SCD40(41) and outputting its ppm value:

```cpp
  BOTC_SCD4x();
  
  // Simple initialization
  bool begin();
  
  // Stop measurement
  bool stopPeriodicMeasurement();
  
  // Checking data readiness
  bool getDataReadyStatus();
  
  // Reading the measurement
  bool readMeasurement();
  
  // Getting the CO2
  uint16_t getCO2();
```

### Air quality
Simple air quality assessment.

```cpp
Serial.print(F("Air quality: "));                  // Displaying the message "Air quality: "
if (CO2 < 800) {                                   // If the CO2 level is less than 800 ppm, then:
Serial.println(F("Excellent"));                    // Displaying the message "Excellent"
} else if (CO2 < 1200) {                           // If the CO2 level is less than 1200 ppm, then:
Serial.println(F("Good"));                         // Displaying the message "Good"
} else if (CO2 < 2000) {                           // If the CO2 level is less than 2000 ppm, then:
Serial.println(F("Satisfactory"));                 // Displaying the message "Satisfactory"
} else {                                           // Else:
Serial.println(F("Bad - needs ventilation!"));     // Displaying the message "Bad - needs ventilation!"
}   
```

### BrgOfTheCyber_SCD4x
Initializing the library SCD4x:

```cpp
#include <Wire.h>
#include "BrgOfTheCyber_SCD4x.h"

BOTC_SCD4x scd4x;  // Initializing
```

## Examples
### BOTC_SCD4x_Simple

```cpp
#include <Wire.h>                                       // Подключаем библиотеку для работы с шиной I2C.
#include "BrgOfTheCyber_SCD4x.h"                        // Подключаем библиотеку для работы с внешними RTC модулями.

BOTC_SCD4x scd4x;                                       // Инициализация объекта для модуля SCD40(41).

uint16_t CO2 = 0;                                       // Объявление глобальной переменной. (Значения ppm)

void setup() {
  Serial.begin(9600);                                   // Инициализирует последовательное соединение и задаём скорость передачи данных.
  Wire.begin();                                         // Инициализирует шину I2C.

  Serial.println("Демонстрация работы модуля SCD40(41):");
  
  if (!scd4x.begin()) {                                 // Инициализация модуля SCD40 или SCD41, если модуль не найден, тогда:
    Serial.println("Ошибка: SCD40(41) не найден!");     // Вывод сообщения "Ошибка: SCD40(41) не найден!".
    while(1);                                           // Бесконечный цикл при ошибке.
  }
  
  delay(5000);                                          // Задержка 5000ms (5s)
}

void loop() {
  if (scd4x.readMeasurement()) {                        // Если показатели с модуля считаны, тогда:
    CO2 = scd4x.getCO2();                               // Присваиваем значения CO2 в переменную.
    Serial.print("CO2: ");                              // Вывод сообщения "CO2: "
    Serial.print(CO2);                                  // Выводим значение переменной.
    Serial.println(" ppm");                             // Вывод сообщения " ppm"
  }
  
  delay(2000);                                          // Задержка 2000ms (2s)
}
```

### BOTC_SCD4x

```cpp
#include <Wire.h>                                               // Подключаем библиотеку для работы с шиной I2C.
#include "BrgOfTheCyber_SCD4x.h"                                // Подключаем библиотеку для работы с внешними RTC модулями.

BOTC_SCD4x scd4x;                                               // Инициализация объекта для модуля SCD40(41).

uint16_t CO2 = 0;                                               // Объявление глобальной переменной. (Значения ppm)

void setup() {
  Serial.begin(9600);                                           // Инициализирует последовательное соединение и задаём скорость передачи данных.
  Wire.begin();                                                 // Инициализирует шину I2C.

  Serial.println("Демонстрация работы модуля SCD40(41):");
  
  if (!scd4x.begin()) {                                         // Инициализация модуля SCD40(41), если модуль не найден, тогда:
    Serial.println("Ошибка: SCD40(41) не найден!");             // Вывод сообщения "Ошибка: SCD40(41) не найден!".
    while(1);                                                   // Бесконечный цикл при ошибке.
  }
}

void loop() {
  static uint32_t Timer = 0;                                    // Объявление локальной переменной. (Таймер)
  
  if (millis() - Timer >= 1000) {                               // Если отсчитанное время >= 1000 ms, тогда:

    Timer = millis();                                           // Сброс Таймера.

    if (scd4x.getDataReadyStatus()) {                           // Если показатели с модуля готовы к чтению, тогда:
      if (scd4x.readMeasurement()) {                            // Если показатели с модуля считаны, тогда:
        CO2 = scd4x.getCO2();                                   // Присваиваем значения CO2 в переменную.
        Serial.print(F("Текущий уровень CO2: "));               // Вывод сообщения "Текущий уровень CO2: "
        Serial.print(CO2);                                      // Выводим значение переменной.
        Serial.println(F(" ppm"));                              // Вывод сообщения " ppm"
                
        // Простая оценка качества воздуха
        Serial.print(F("Качество воздуха: "));                  // Вывод сообщения "Качество воздуха: "
        if (CO2 < 800) {                                        // Если уровень CO2 меньше 800 ppm, тогда:
        Serial.println(F("Отличное"));                          // Вывод сообщения "Отличное"
        } else if (CO2 < 1200) {                                // Если уровень CO2 меньше 1200 ppm, тогда:
        Serial.println(F("Хорошее"));                           // Вывод сообщения "Хорошее"
        } else if (CO2 < 2000) {                                // Если уровень CO2 меньше 2000 ppm, тогда:
        Serial.println(F("Удовлетворительное"));                // Вывод сообщения "Удовлетворительное"
        } else {                                                // Иначе:
        Serial.println(F("Плохое - требуется проветривание!")); // Вывод сообщения "Плохое - требуется проветривание!"
        }       
      }
    }
  }
}
```

<a id="versions"></a>

## Версии
- v1.0.0

<a id="install"></a>

## Install
- The library can be found by the name **BrgOfTheCyber_SCD4x** and installed via the library manager in:
    - Arduino IDE
    - Arduino IDE v2
- [Download the library](https://github.com/BOTCLibs/BrgOfTheCyber_SCD4x/archive/refs/heads/main.zip) as a .zip archive for manual installation:
    - Unzip and place in *C:\Program Files (x86)\Arduino\libraries* (Windows x64)
    - Unzip and place in *C:\Program Files\Arduino\libraries* (Windows x32)
    - Unzip and place in *Documents/Arduino/libraries/*
    - (Arduino IDE) automatic installation from .zip: *Sketch/Include library/Add .ZIP library...* and specify the downloaded archive

### Update
- I recommend always updating the library: new versions fix errors and bugs, as well as perform optimizations and add new features.
- Using the IDE library manager: find the library as you did during installation and click "Update"
- Manually: **Delete the folder containing the old version** , then replace it with the new one. Don't "replace" it, as sometimes new versions delete files that will remain when replaced and can cause errors!

<a id="feedback"></a>

## Bugs and feedback
If you find any bugs, it's best to immediately write to us by email. [brgcraft@ya.ru](mailto:brgcraft@ya.ru)  
The library is open for further development!

When reporting bugs or incorrect library operation, please be sure to include the following:
- Arduino IDE version
- Library version
- What microcontroller or SDK version is used if you have ESP.
- Do the built-in examples work correctly when they use functions and constructs that cause a bug in your code?
- If you created your own code using this library, then describe: what code was loaded, what was expected, what was the output.
- Please include the minimum code in which the bug is observed.