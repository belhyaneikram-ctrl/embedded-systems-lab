# Embedded Systems Lab

Arduino and ESP32 examples for learning embedded programming. These sketches were written as starting points for the project ideas and have not been tested on physical boards.

## Projects

### 1. Arduino LCD Runner
A joystick-controlled platform game on a 16×2 I2C LCD. Press the joystick button to start or retry. Press it again or move the Y axis upward to jump. Each obstacle cleared adds one point.

[Open the sketch](arduino-lcd-runner/arduino-lcd-runner.ino)

**Hardware** — Arduino Uno, I2C LCD 16×2, joystick module, jumper wires.

| Connection | Arduino Uno |
| --- | --- |
| LCD SDA / SCL | A4 / A5 |
| LCD VCC / GND | 5V / GND |
| Joystick VCC / GND | 5V / GND |
| Joystick Y / SW | A1 / D2 |

**Run**
1. Install a LiquidCrystal_I2C library that supports lcd.init() in Arduino IDE.
2. Open the sketch and select Arduino Uno and the correct port.
3. Upload and press the joystick button. Adjust the LCD address (default 0x27) or joystick threshold if your module differs.

### 2. ESP32 DHT11 Monitor
Reads temperature and humidity every three seconds and prints CSV data to the serial monitor. This is a starting point for a future InfluxDB integration.

[Open the sketch](esp32-dht11-monitor/esp32-dht11-monitor.ino)

**Hardware** — ESP32, DHT11 module, jumper wires.

| DHT11 | ESP32 |
| --- | --- |
| DATA | GPIO 4 |
| VCC | 3V3 |
| GND | GND |

**Run**
1. Install the ESP32 board package and Adafruit DHT sensor library in Arduino IDE.
2. Connect the sensor and upload the sketch to your board.
3. Open Serial Monitor at 115200 baud. A bare DHT11 may need a pull-up resistor on DATA.

## Further work
- Add a documented data pipeline to store ESP32 readings in InfluxDB.
- Develop the Arduino Smart Assistant prototype with a Raspberry Pi and an educational interface.

## Validation
Check wiring and board compatibility before powering the circuit. The sketches still need compilation and hardware testing on the target boards.
