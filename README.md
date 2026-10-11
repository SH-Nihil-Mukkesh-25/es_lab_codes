# Embedded Systems Lab Codes (STM32F401CCU6)

Bare-metal register-level C implementations for peripheral interfacing and interrupts on the **STM32F401CCU6** ("Black Pill") ARM Cortex-M4 microcontroller.

---

## 📋 Overview

This repository contains lab evaluation programs and reference implementations focusing on direct hardware register manipulation without hardware abstraction libraries (HAL). 

Key topics covered:
- **Universal Synchronous/Asynchronous Receiver-Transmitter (USART)**: USART1, USART2, and USART6 serial communication and command processing.
- **Analog-to-Digital Converter (ADC)**: Single-channel continuous conversion using ADC1 to sample a potentiometer.
- **External Interrupts (EXTI)**: Edge-triggered interrupt handling via SYSCFG and the ARM Cortex-M NVIC.

---

## 🗂️ Repository Structure

```
.
├── Interrupt/
│   └── EXTI Interrupt.c                  # Dual-button external interrupt (PA6 & PB10) controlling LED (PC14)
├── USART/
│   ├── usart1.c                          # USART1 serial communication with onboard LED control & echo
│   ├── usart2.c                          # USART2 serial communication with onboard LED control & echo
│   ├── usart6.c                          # USART6 serial communication with onboard LED control & echo
│   └── potentiometer_adc.c               # ADC1 (PA0) reading potentiometer voltage & streaming over USART2
├── STM32F401CCU6_USART_4_Questions.txt   # Reference guide, register notes, and lab practice problems
├── .gitignore                            # Build artifacts and IDE-specific ignores
└── README.md                             # Project documentation
```

---

## 🛠️ Hardware Specifications

- **Microcontroller**: STM32F401CCU6 (ARM Cortex-M4 with FPU, up to 84 MHz)
- **Board**: STM32F401 Black Pill
- **Clock**: 16 MHz internal High-Speed Internal (HSI) oscillator
- **Onboard LED**: Pin `PC13` (**Active-LOW**: `LOW` = LED ON, `HIGH` = LED OFF)

---

## 📌 Pinout & Peripheral Mapping

### 1. Serial Communication (USART)

| Peripheral | TX Pin | RX Pin | Alternate Function | Bus Clock Register | Baud Rate (`BRR` @ 16 MHz) |
|------------|--------|--------|-------------------|--------------------|----------------------------|
| **USART1** | `PA9`  | `PA10` | AF7 (`0x07`)      | `RCC->APB2ENR` (bit 4) | `0x0683` (9600 baud) |
| **USART2** | `PA2`  | `PA3`  | AF7 (`0x07`)      | `RCC->APB1ENR` (bit 17)| `0x0683` (9600 baud) |
| **USART6** | `PC6`  | `PC7`  | AF8 (`0x08`)      | `RCC->APB2ENR` (bit 5) | `0x0683` (9600 baud) |

*Serial Terminal Settings: `9600 baud`, `8 Data Bits`, `No Parity`, `1 Stop Bit` (8-N-1).*

### 2. ADC & Potentiometer

| Peripheral | Channel | Pin | Mode | Purpose |
|------------|---------|-----|------|---------|
| **ADC1**   | IN0     | `PA0` | Analog (`MODER = 11`) | Reads variable voltage from potentiometer wiper |

### 3. External Interrupts (EXTI)

| Input / Output | Pin | Configuration | Function |
|----------------|-----|---------------|----------|
| **Button 1**   | `PA6`  | Input with internal Pull-Up | Falling edge triggers EXTI Line 6 (`EXTI9_5_IRQn`) &rarr; Turn LED ON |
| **Button 2**   | `PB10` | Input with internal Pull-Up | Falling edge triggers EXTI Line 10 (`EXTI15_10_IRQn`) &rarr; Turn LED OFF |
| **External LED** | `PC14` | GPIO Output | Controlled via Button 1 and Button 2 interrupts |

---

## 💡 Module Descriptions

### 1. USART Interfacing (`USART/usart1.c`, `usart2.c`, `usart6.c`)
- Polls `USART_SR_RXNE` (bit 5) to receive incoming characters.
- Executes commands:
  - Sends `'A'` &rarr; Turns LED ON.
  - Sends `'B'` &rarr; Turns LED OFF.
- Echoes the received byte back via `USART_DR` after checking `USART_SR_TXE` (bit 7).

### 2. Potentiometer with ADC & USART (`USART/potentiometer_adc.c`)
- Configures `PA0` in analog mode.
- Enables `ADC1` in continuous conversion mode.
- Converts 12-bit ADC readings (`0` to `4095`) into ASCII strings.
- Transmits values over `USART2` (`PA2` TX) to display readings on a serial monitor.

### 3. External Interrupts (`Interrupt/EXTI Interrupt.c`)
- Routes GPIO lines `PA6` and `PB10` to EXTI lines 6 and 10 via `SYSCFG->EXTICR`.
- Unmasks interrupt lines in `EXTI->IMR` and sets falling trigger in `EXTI->FTSR`.
- Configures NVIC priorities with `NVIC_SetPriority()` and enables interrupts using `NVIC_EnableIRQ()`.
- Implements ISR handlers `EXTI9_5_IRQHandler()` and `EXTI15_10_IRQHandler()` with pending bit clearing in `EXTI->PR`.

---

## 🚀 How to Build and Flash

### Using Keil MDK-ARM (uVision)
1. Create a new uVision project and select target `STM32F401CCUx`.
2. Add the CMSIS core files and the desired `.c` file to the project target.
3. In **Options for Target** &rarr; **Debug**, select **ST-Link Debugger**.
4. Click **Build (F7)** followed by **Download (F8)**.

### Using STM32CubeIDE
1. Create an empty STM32 project targeting `STM32F401CCU6`.
2. Copy the source files into the `Core/Src` directory.
3. Build the project using `Ctrl + B` and flash with the ST-Link probe.

---

## 👤 Author

- GitHub: [@SH-Nihil-Mukkesh-25](https://github.com/SH-Nihil-Mukkesh-25)
- Repository: [es_lab_codes](https://github.com/SH-Nihil-Mukkesh-25/es_lab_codes.git)
