# Portable Medicine Cooler with ESP32

An embedded systems project that monitors and controls the temperature of a small portable medicine cooler. The system is designed for temperature-sensitive medical products such as insulin, vaccines, and other medicines that require safe storage during transportation.

## Project Overview

The Portable Medicine Cooler uses an ESP32 microcontroller, a DS18B20 digital temperature sensor, a TEC1-12706 Peltier cooling module, an OLED display, LEDs, and a buzzer alert system. The ESP32 continuously reads the internal temperature and controls the Peltier module using PWM through a MOSFET driver. The OLED display shows the current temperature, target temperature, cooling power percentage, and alert status in real time.

## Features

- Real-time temperature monitoring with DS18B20
- Automatic Peltier cooling control using ESP32 PWM
- OLED display for live temperature and system status
- Red/green LED status indicators
- Buzzer alert for unsafe temperature or sensor failure
- Fan support for heat dissipation
- 12V external power operation
- Modular design suitable for future Wi-Fi/Bluetooth monitoring

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main microcontroller |
| DS18B20 | Digital temperature sensor |
| TEC1-12706 Peltier Module | Cooling element |
| IRF520 MOSFET Module | Peltier switching / PWM control |
| SSD1306 OLED Display | Real-time user feedback |
| XL4015 Buck Converter | Voltage regulation |
| Cooling Fan | Heat dissipation |
| Buzzer | Temperature alert |
| Red LED | Alert indicator |
| Green LED | Safe status indicator |
| 12V Adapter | External power supply |

## Pin Configuration

| ESP32 Pin | Component |
|---|---|
| GPIO 4 | DS18B20 Data |
| GPIO 25 | MOSFET / Peltier PWM |
| GPIO 26 | Fan control |
| GPIO 27 | Buzzer |
| GPIO 32 | Red LED |
| GPIO 33 | Green LED |
| I2C SDA/SCL | OLED Display |

## Control Logic

The system targets a medicine storage temperature of **5°C**.

| Temperature Condition | System Behavior |
|---|---|
| Temperature ≤ 5°C | Low Peltier power |
| 5°C < Temperature < 10°C | Linear PWM scaling |
| Temperature ≥ 10°C | Maximum cooling and alert |
| Temperature < 2°C | Low-temperature alert |
| Sensor disconnected | Alert and full cooling |

## Project Images

### Prototype

![Prototype](images/prototype.jpg)

### OLED Display

![OLED Display](images/oled_display.jpg)

## Software Requirements

Install the following Arduino libraries before uploading the code:

- OneWire
- DallasTemperature
- Adafruit GFX Library
- Adafruit SSD1306

The final Arduino sketch is located in:

```text
code/medicine_cooler.ino
```

## How to Run

1. Open `code/medicine_cooler.ino` in Arduino IDE.
2. Select the correct ESP32 board.
3. Install the required libraries.
4. Connect the ESP32 via USB.
5. Upload the code.
6. Open Serial Monitor at `115200 baud`.
7. Power the cooling system using the external 12V supply.

## Testing and Debugging Notes

During development, the main issues were MOSFET wiring, DS18B20 invalid readings, ESP32 upload errors, OLED initialization problems, and high-current wiring problems. These were solved by correcting the wiring, checking pull-up resistors, reducing upload speed to 115200, verifying I2C connections, and using thicker wires for high-current components.

## Reports

The project reports are included in the `reports/` folder:

- Stage 1: Project Proposal
- Stage 2: Hardware Design
- Stage 3: Hardware and Software Integration

## Team Members

- Mahmut Örnek
- İbrahim Aliyev
- Rashid İsaoğlu

## Technologies Used

ESP32, Embedded C, Arduino Framework, PWM Control, DS18B20, OLED Display, Peltier Cooling, MOSFET Driver

## License

This project is licensed under the MIT License.
