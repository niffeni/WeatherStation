#define SOFTWARE_VERSION "0.1.0"

#include <Wire.h>                 // Библиотека для работы по I2C
#include <OneWire.h>              // Библиотека для работы по 1-Wire

#include <LiquidCrystal_I2C.h>    // Библиотека для работы с LCD 1602 I2C
#include <DallasTemperature.h>    // Библиотека для работы с DS18B20

#define ONE_WIRE_BUS 2            // Сигнальный пин DS18B20

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensor(&oneWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);         // Адрес, столбцы и строки дисплея

const int LED_GREEN = 6;
const int LED_RED = 8;
const int SPK = 9;

bool error = false;

float temperature;

float ReadTemperature(){                    // Функция опроса датчика
  sensor.requestTemperatures();
  return sensor.getTempCByIndex(0);
}

void beepError(){                           // Функция писка бипера при ошибке
  digitalWrite(SPK, HIGH);
  delay(100);
  digitalWrite(SPK, LOW);
}

void setup(){
  Serial.begin(9600);

  lcd.init();                               // Инициализация дисплея
  lcd.backlight();                          // Включение подсветки

  lcd.setCursor(0, 0);
  lcd.print("Initialization");              // Вывод надписи "Initialization" во время прогрева датчика

  sensor.begin();                           // Начало работы с датчиком
  sensor.setResolution(12);                 // Разрешение датчика 12 бит

  for(int i = 0; i < 3; i++){               // Прогрев датчиков - 3 холостых опроса.
    temperature = ReadTemperature();
    delay(1000);
  }

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  pinMode(SPK, OUTPUT);

  lcd.clear();                              // Очистка дисплей перед выводом измеренных данных
}

void loop(){
  temperature = ReadTemperature();          // Опрос датчика

  if(temperature == DEVICE_DISCONNECTED_C){ // Обработка ошибок
    if(error == false){
      lcd.clear();
      beepError();
      error = true;
    }
    
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Error:");
    lcd.setCursor(0, 1);
    lcd.print("Check DS18B20");

    Serial.println("DS18B20 не найден или отключен!");
  }

  else{                                     // Если ошибок нет
    if(error == true){
      lcd.clear();
      error = false;
    }

    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
    Serial.print("Temp C: ");
    Serial.println(temperature, 1);

    lcd.setCursor(0, 0);
    lcd.print("Temp C: ");
    lcd.print(temperature, 1);
    lcd.print("   ");
  }

  delay(2500);                              // Задержка 2,5 секунды
}