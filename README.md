# ESP32 DS1302 Driver

A register-level DS1302 real-time clock (RTC) driver implemented
in C using direct ESP32 hardware register access.

## Overview

This project explores low-level peripheral communication by
implementing the DS1302 three-wire serial communication protocol
without using high-level GPIO driver APIs.

The driver directly controls GPIO output states, pin direction
and input sampling through memory-mapped hardware registers.

A demonstration application reads time registers, converts
BCD-encoded values into decimal values and displays the
current time through the serial monitor.

## Features

- Direct memory-mapped GPIO register access
- Software-controlled serial communication
- Bidirectional GPIO management
- Microsecond-level clock timing
- LSB-first byte transmission and reception
- Individual register read and write operations
- DS1302 write protection control
- BCD-to-decimal conversion
- Continuous RTC time monitoring
- FreeRTOS-based demonstration application

## Tech Stack

- C
- ESP32
- ESP-IDF
- PlatformIO
- FreeRTOS
- DS1302 RTC
- Memory-mapped I/O
- Register-level GPIO programming

## Communication Architecture

Application → DS1302 Driver → GPIO Registers → DS1302 RTC

The communication interface uses three signals:

- CE: Chip enable
- SCLK: Serial clock
- I/O: Bidirectional serial data

The ESP32 generates clock pulses through direct GPIO register
writes and switches the data pin between input and output
operation during communication.

Data is transmitted and received least significant bit first.

## GPIO Configuration

- CE: GPIO15
- SCLK: GPIO16
- I/O: GPIO17

GPIO assignments are fixed in the current implementation.

## Driver Functions

- `ds1302_init()` - Initialises the GPIO interface.
- `ds1302_io_drive()` - Enables output driving on the data pin.
- `ds1302_io_release()` - Disables output driving on the data pin.
- `ds1302_clockPulse_read()` - Generates a read clock pulse.
- `ds1302_clockPulse_write()` - Generates a write clock pulse.
- `ds1302_read()` - Samples the data pin.
- `ds1302_readByte()` - Receives an eight-bit data value.
- `ds1302_write()` - Transmits an eight-bit data value.
- `ds1302_readReg()` - Reads a DS1302 register.
- `ds1302_writeReg()` - Writes to a DS1302 register.

## Repository Structure

```text
ESP32-DS1302-Driver/
├── include/
│   └── DS1302_driver.h
├── src/
│   ├── DS1302_driver.c
│   ├── main.c
│   └── CMakeLists.txt
├── CMakeLists.txt
├── platformio.ini
├── test_results.txt
├── .gitignore
└── README.md
```

## Hardware Requirements

- Compatible ESP32 development board
- DS1302 RTC module
- Connecting wires
- USB connection for programming and serial monitoring

## Demonstration Application

The demonstration application performs the following operations:

- Initialises the DS1302 communication interface.
- Configures RTC write protection.
- Reads the seconds, minutes and hours registers.
- Converts BCD-encoded register values into decimal values.
- Displays the current time through the serial monitor.
- Repeats the operation approximately once per second.

The application assumes that the RTC oscillator has already
been enabled and the clock is configured in 24-hour mode.

## Build and Run

1. Open the project using PlatformIO.
2. Confirm that the configured board matches the target hardware.
3. Connect the DS1302 module using the specified GPIO assignments.
4. Build and upload the firmware.
5. Open the serial monitor at 115200 baud.

## Testing

Hardware experiments were performed to investigate GPIO
communication, register access and RTC operation.

Recorded register values and hardware test observations are
documented in `test_results.txt`.

## Project Objectives

- Explore register-level microcontroller programming.
- Understand bidirectional serial communication.
- Implement a peripheral communication protocol from scratch.
- Explore GPIO direction control and signal timing.
- Develop reusable register read and write functions.
- Understand BCD-encoded RTC data.

## Development Status

This project is an experimental register-level device driver
developed for learning and hardware experimentation.

The current implementation focuses on basic register access
and time monitoring rather than complete DS1302 functionality.

Current limitations include:

- Fixed GPIO assignments
- Hardware-specific register addresses
- Limited error handling
- No dedicated burst-mode communication API
- No dedicated date or calendar management API
- No automated test suite
- Further validation of bidirectional data turnaround timing
  is required

Future development may include configurable GPIO assignments,
expanded RTC functionality and improved communication
reliability.
