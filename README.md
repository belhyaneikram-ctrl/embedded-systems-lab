# Embedded Systems & Applied Computing Lab

Arduino and ESP32 examples for learning embedded programming. These sketches were written as starting points for the project ideas and have not been tested on physical boards.

## Projects

### 1. LCD Platform Game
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

### 2. ESP32 Environmental Monitor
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

### 3. Distributed Sensor Data Aggregation
A local client sends batches of readings to two worker processes concurrently and combines their sums and counts into a weighted average.

[Open the Python example](distributed-systems/sensor_cluster.py)

Run these commands in three terminals from the distributed-systems folder:

    python sensor_cluster.py worker --port 8001
    python sensor_cluster.py worker --port 8002
    python sensor_cluster.py client

The workers run on localhost for a reproducible demonstration. The sample result is 22.60 C. Stop workers with Ctrl+C.

### 4. Sales Analytics ETL Pipeline
An illustrative ETL workflow loads sample CSV records into SQLite, aggregates monthly revenue and gross margin with SQL, and exports a CSV report.

[Open the Python example](business-intelligence/sales_bi.py)

From the business-intelligence folder run:

    python sales_bi.py > monthly_report.csv

Open the resulting CSV in Excel or a BI dashboard tool. The data is synthetic.

### 5. Arduino Electronics Teaching Bench
An interactive teaching sketch combines a DHT11 sensor, LCD, potentiometer-controlled LED and a button-controlled temperature alarm.

[Open the Arduino sketch](arduino-educational-bench/arduino-educational-bench.ino)

| Component | Arduino Uno |
| --- | --- |
| DHT11 data | D3 |
| LED with 220 ohm resistor | D9 |
| Button to GND | D2 |
| Buzzer | D8 |
| Potentiometer wiper | A0 |
| LCD SDA / SCL | A4 / A5 |

Connect module power and ground as appropriate. Install the Adafruit DHT and LiquidCrystal_I2C libraries. The button toggles the alarm, which sounds at 30 C or above. Adjust the LCD address if needed.

## Further work
- Add a documented data pipeline to store ESP32 readings in InfluxDB.
- Develop the Arduino Smart Assistant prototype with a Raspberry Pi and an educational interface.

## Validation
Check wiring and board compatibility before powering the circuit. The sketches still need compilation and hardware testing on the target boards.
