# STM32 DHT11 Driver

A reusable and modular DHT11 driver developed for the STM32F429 Discovery board using STM32CubeIDE and the STM32 HAL library.

The driver implements the complete DHT11 one-wire communication protocol, including the start sequence, sensor response detection,bit-level data reception,
checksum verification, and error handling. GPIO direction switching is performed using direct register manipulation (MODER) for precise timing, while microsecond delays are generated using TIM2.

## Features

- Reusable `.c` / `.h` driver architecture
- Handle-based driver API
- Direct GPIO register manipulation for pin mode switching
- Timer-based microsecond delay using TIM2
- Temperature and humidity acquisition
- Checksum verification
- Error status reporting
- Hardware tested on STM32F429 Discovery

## Hardware Used

- STM32F429 Discovery Board
- DHT11 Temperature & Humidity Sensor Module

## API

- `DHT11_Init()`
- `DHT11_ReadData()`

## Status

✔ Hardware tested and verified.
