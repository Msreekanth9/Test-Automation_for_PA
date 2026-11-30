# Test-Automation_for_PA
# Power Amplifier Test Automation

An Arduino and Python based automated test setup for testing the sections of an RF power amplifier (PA) board. A microcontroller-driven jig controls the board over I2C and switches, and a Python application collects measurements and generates test sheets automatically.

> **Note:** This is a generalised, sanitised version of a project I developed during my apprenticeship. Instrument communication is **simulated** in this repository. Real measurement commands, test limits, frequencies and test data are **not included**.

---

## Problem

Testing each section of a power amplifier board by hand is slow, repetitive and easy to get wrong. Readings had to be noted manually and typed into test sheets.

## Solution

An automated test jig that:

- Controls the PA board sections from an Arduino Mega 2560
- Sets programmable control levels through an I2C digital potentiometer
- Monitors supply current, voltage and power in real time
- Switches TX/RX modes from software or manually on the jig
- Uses a Python application to take readings and generate test sheets

---

## Features

- I2C control of the filter section and other board sections
- AD5242 I2C digital potentiometer for programmable analog control
- INA260 I2C power monitor for supply current, voltage and power
- TX/RX switching through software and hardware switches
- Python GUI for running tests and viewing readings
- Automatic test sheet generation (CSV / Excel)
- Mock instrument layer so the project runs without real equipment

---

## System Overview

```
PC (Python GUI)
   |  serial / instrument interface
   |--------------> Test instrument <----> PA board (DUT)
   |
   '-- serial --> Arduino Mega 2560
                    |-- I2C --> AD5242 digital potentiometer
                    |-- I2C --> INA260 power monitor
                    |-- GPIO -> TX/RX switches (software + manual)
                    '-- Control lines -> filter / I2C sections
```

*(Add your block diagram image here: `docs/block_diagram.png`)*

---

## Hardware

| Component | Purpose |
|---|---|
| Arduino Mega 2560 | Main controller |
| AD5242 | Dual I2C digital potentiometer for programmable control levels |
| INA260 | I2C current, voltage and power monitor |
| TX/RX switches | Mode selection (software and manual) |
| PA board (DUT) | Device under test |
| Test instrument | Measurements (simulated in this repo) |

## Software and Tools

- Arduino IDE, Embedded C/C++
- Python 3 (PySerial, Tkinter or PyQt, openpyxl or pandas)
- I2C communication protocol

---

## Repository Structure

```
power-amplifier-test-automation/
├── README.md
├── arduino/          # Arduino code (I2C drivers, switch control)
├── python/
│   ├── gui.py            # Python GUI
│   ├── instrument.py     # MockInstrument (simulated readings)
│   └── report.py         # Test sheet generation
├── docs/             # Block diagram, flowchart, screenshots
├── hardware/         # Generic connection diagram, component list
└── .gitignore
```

---

## How It Works

1. The user selects a test in the Python GUI.
2. The PC sends commands to the Arduino over serial.
3. The Arduino configures the AD5242 and the board sections over I2C and sets TX/RX mode.
4. The INA260 reports supply current, voltage and power back to the Arduino.
5. The Python application takes the instrument readings (simulated here).
6. Results are saved automatically to a test sheet.

---

## Getting Started

**Requirements:** Arduino Mega 2560, Python 3.8+, Arduino IDE

```bash
git clone https://github.com/Msreekanth9/power-amplifier-test-automation.git
cd power-amplifier-test-automation
pip install -r requirements.txt
python python/gui.py
```

1. Upload the code in `arduino/` to the Arduino Mega 2560.
2. Connect the I2C devices (SDA/SCL pins on the Mega).
3. Run the Python GUI and select the serial port.

---

## Results

- Faster, repeatable testing compared with manual readings
- Automatic, consistent test sheet generation

---

## What I Learned

- I2C addressing, debugging and multi-device communication
- Interfacing sensors and digital potentiometers with a microcontroller
- Hardware and software integration for test automation
- Structuring Python code for instrument control and reporting

## Future Improvements

- Add more test sequences and pass/fail limits through a config file
- Live plotting of readings in the GUI
- Unit tests for the Python modules

---

## Author

**M Sreekanth**
Electronics and Communication Engineering
GitHub: [Msreekanth9](https://github.com/Msreekanth9)

**Martha TejaSree**
- [Electronics and Communication Engineering]
- GitHub: [Martha Tejasree](https://github.com/TejaSree-5)

## Disclaimer

This repository is for learning and portfolio purposes. It contains no confidential or restricted information.
