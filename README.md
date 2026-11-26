# WeatherStation
A simple weather station based on Arduino Nano, designed to measure temperature and display the results on an LCD 1602 with an I2C interface.

The project is being created as a DIY device and is gradually being expanded with additional sensors and functions.

## Features
- Temperature measurement using **DS18B20**
- Temperature output to **LCD1602 I2C**
- Red/green LED indication of sensor status
- One-time buzzer alert on sensor error

## Components
| Component | Purpose |
|---|---|
| Arduino Nano | Main control board |
| DS18B20 | Temperature measurement |
| LCD1602 I2C | Data display |
| Red LED | Error indication — DS18B20 disconnected / sensor error |
| Green LED | Normal operation indication |
| Active buzzer | One-time audible alert on sensor error |


## Connection diagram
### DS18B20

| DS18B20 | Arduino Nano |
|---|---|
| VCC | 5V |
| GND | GND |
| DATA | D2 |

A pull-up resistor **4.7 kOhm** to VCC is used for the DATA line.

### LCD1602 I2C

| LCD1602 I2C | Arduino Nano |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

The display address is 0x27.

### Red LED

| Red LED | Arduino Nano |
|---|---|
| SIGNAL | D8 |
| GND | GND |

A current-limiting resistor **220 Ohm** is used for the red LED.

### Green LED

| Green LED | Arduino Nano |
|---|---|
| SIGNAL | D6 |
| GND | GND |

A current-limiting resistor **4.7 kOhm** is used for the green LED.

### Active buzzer

| Buzzer | Arduino Nano |
|---|---|
| SIGNAL | D9 |
| GND | GND |


## Required libraries

The following libraries are used to run the project:
- [OneWire](https://github.com/PaulStoffregen/OneWire)
- [DallasTemperature](https://github.com/milesburton/Arduino-Temperature-Control-Library)
- [LiquidCrystal_I2C](https://github.com/johnrickman/LiquidCrystal_I2C)

## License

This project is distributed under the [MIT](LICENSE).