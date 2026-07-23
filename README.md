# STM32F411 LED Blinker (Interrupt-Driven)

An interrupt-driven LED blinker application for the STM32F411 microcontroller. This project demonstrates basic peripheral configuration including GPIO, External Interrupts (EXTI), and timers (TIM2) in an interrupt-based architecture.

## Overview

The application controls the user LED on the microcontroller board. The blinking frequency changes dynamically when the user button is pressed. The entire control flow is interrupt-driven; the main program loop remains empty, saving power and CPU cycles.

## Hardware Mapping

* **Microcontroller:** STM32F411xE (e.g., STM32 Nucleo-F411RE)
* **User LED:** Port A, Pin 5 (`PA5`)
* **User Button:** Port C, Pin 13 (`PC13`)

## Features

* **External Interrupts (EXTI):** The button on PC13 triggers an external interrupt (`EXTI13`) on the falling edge (button press).
* **Software Debouncing:** Implementation of a simple software debounce mechanism to prevent double triggers.
* **Timer Interrupts (TIM2):** `TIM2` controls the blinking frequency of the LED.
* **Blinking Modes:** Cycling through four states on button press:
  * `BLINK_OFF` (LED off)
  * `BLINK_SLOW` (500 ms)
  * `BLINK_MEDIUM` (250 ms)
  * `BLINK_FAST` (100 ms)

## Project Structure

```
├── Core/
│   ├── Inc/         # Header files
│   └── Src/         # Source code (main.c, interrupt handlers)
├── Drivers/         # CMSIS and HAL driver files
├── EWARM/           # IAR Embedded Workbench project files
└── Projekt.ioc      # STM32CubeMX configuration file
```

## Getting Started

### Prerequisites

* **IAR Embedded Workbench for ARM (EWARM)** or compatible toolchain
* **ST-Link debugger** (on-board the Nucleo)

### Building and Flashing

1. Open `EWARM/Project.eww` in IAR Embedded Workbench.
2. Build the project.
3. Connect your STM32F411 board to your PC.
4. Flash the code onto the board.
5. Press the blue User button (`PC13`) to toggle through the LED blinking speeds.
