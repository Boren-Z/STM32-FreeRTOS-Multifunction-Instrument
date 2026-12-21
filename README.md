# STM32F103 FreeRTOS Multifunction Instrument

<img width="1860" height="1300" alt="WhatsApp Image 2026-12-21 at 18 49 46" src="https://github.com/user-attachments/assets/f3b7cfa4-2f91-4ff3-9f4c-7330f08dd561" />

A handheld bench instrument built on the STM32F103RCT6 with FreeRTOS and the STM32 HAL: a **digital multimeter**, an **adjustable DC power supply**, a **single-channel oscilloscope** and a **DAC signal generator**, all sharing one SPI LCD and six buttons.

This is the third project in a series, and each one moved to a more structured execution model. The [Furuta inverted pendulum](https://github.com/Boren-Z/stm32-furuta-inverted-pendulum) ran its control loop inside a timer interrupt and polled everything else. The [STM32 self-balancing robot](https://github.com/Boren-Z/stm32-balance-car-ola) ran several jobs on a hand-written bare-metal foreground/background scheduler. This project is built on FreeRTOS.

---

## Engineering Highlights

**From "everything in `main`" to instance-oriented programming.** The way I structure code changed along with the series. The early [Furuta inverted pendulum](https://github.com/Boren-Z/stm32-furuta-inverted-pendulum) project was written in logical order with everything in `main`. The [STM32 self-balancing robot](https://github.com/Boren-Z/stm32-balance-car-ola) introduced the layered OLA architecture. This project goes one step further, to programming around **instances**, in three layers:

| Layer | Where | Role |
|---|---|---|
| **Instance-driver layer** | `Drivers/Key_Driver`, `Drivers/Buzzer_Driver` | Describes what a *kind* of device has in common, as a handle struct holding the pin and port plus function pointers for its callbacks. Contains no knowledge of any particular key or buzzer. |
| **Instance layer** | `User/Keys`, `User/Buzzer` | Creates the concrete devices. For example, `key1.c` fills in a handle for KEY1 and binds the callback saying what KEY1 does. |
| **Task layer** | `User/Task` | The only layer that calls the FreeRTOS API. This is where instances interact: a key press gives the buzzer's semaphore and sets repaint bits in the LCD's event group. |

Adding a seventh key means writing one more instance file. Neither the driver nor the tasks need to change.

| Task | Priority | Role |
|---|---|---|
| `KEY` | 3 | Scans the six keys every 10 ms (debounce included) and runs their callbacks |
| `LCD` | 2 | The only task that draws; sleeps until a repaint bit is set |
| `BUZZER` | 1 | Key-click feedback, driven by a counting semaphore so that rapid presses are not lost |
| `LED` | 1 | Heartbeat |

Other highlights, covered in detail in the feature sections below:

- **Repaint on demand**: the LCD is driven by an event group instead of redrawing the full screen on a timer
- **DMA transfer of LCD pixel data**, synchronised with a binary semaphore
- **VDDA measured from the internal reference** rather than assumed to be 3.3 V
- **Forced trigger** implemented as a software timer that raises a software EXTI
- **Optimal sampling rate**, computed from time/div and mapped onto PSC/ARR
- Dynamic memory uses FreeRTOS's **heap_4** scheme, which merges adjacent free blocks and so limits fragmentation

---

## Features

### LCD and UI

<img width="640" height="360" alt="lcd" src="https://github.com/user-attachments/assets/2a67247b-9201-4649-a04e-ac3a04c96e43" />

The whole interface is laid out by hand on the SPI LCD as a set of independent widgets. The waveform area sits on the left. The right-hand column holds four control panels: **RUN TYPE**, **SCALE**, **VERNIER** and **SIGNAL**. The cursor readouts and the current scale run across the top, and the **PWR** and **DMM** readings across the bottom. Each widget is drawn as a light-grey card with a blue title bar. The panel that has key focus, and the item being adjusted within it, are highlighted in purple.

- **Repaint on demand.** No widget is redrawn unless its state changed. Each widget owns one bit in an event group, and whoever changes its state sets that bit: the key task, or an ADC/DMA interrupt. The LCD task blocks on `xEventGroupWaitBits` and repaints only the widgets whose bits are set.
- **DMA pixel transfer.** Pixel data goes out with `HAL_SPI_Transmit_DMA`, and the LCD task then blocks on a binary semaphore that `HAL_SPI_TxCpltCallback` gives from the ISR. While a block is being transferred, the CPU is free to run other tasks.
- **Built from basic primitives.** From the third-party LCD library, the UI uses only basic drawing calls: set position, set colour, fill a rectangle, print text and print numbers. Every panel and label is assembled from these, together with my own colour scheme (the four `CARD_*_COLOUR` definitions).
- The oscilloscope's waveform area (grid, trace and cursor lines) is drawn by the library call `lcd_draw_waveform`. Everything fed into it is this project's own work: waveform capture and voltage conversion, time/div and V/div selection, the sampling rate, cursor positions, and the calculation and display of the cursor readouts (X1/X2/Y1/Y2, ΔX, ΔY).
- The library reaches the hardware only through four callbacks that the LCD task supplies: backlight, reset, send command and send data.

### Digital Multimeter

<img width="2048" height="1536" alt="dmm" src="https://github.com/user-attachments/assets/086cbc0b-afbc-4e30-849a-2947d1bba5dd" />
*10 kΩ*
<img width="981" height="820" alt="220v" src="https://github.com/user-attachments/assets/c5bce625-6c17-405c-a89b-756219d6999f" />
*220 Ω*
<img width="1600" height="1060" alt="1 5V" src="https://github.com/user-attachments/assets/390ca5e5-b825-4384-984b-20657c4df341" />
*1.5 V battery*

Measures DC voltage (2 V / 10 V / 50 V) and resistance (1 kΩ / 10 kΩ / 100 kΩ / 1 MΩ). The range is selected in hardware. The MCU reads which range is active over GPIO and applies the matching divider formula, then displays the result.

- **Fully hardware-triggered sampling.** TIM2 produces a TRGO every 100 ms, which starts an ADC1 *injected-group* conversion. Starting a conversion takes no CPU time; the result is processed in the injected-conversion-complete interrupt.
- **Measuring VDDA instead of assuming 3.3 V.** The same injected group also samples the internal 1.20 V reference, and the actual analog supply is computed from it: `VDDA = 4095 / raw_Vrefint × 1.20`. Every other channel, including the oscilloscope samples, is scaled against the measured VDDA. This removed most of the reading drift caused by supply ripple and regulator tolerance.

### Adjustable Power Supply

<img width="480" height="268" alt="pwr_small" src="https://github.com/user-attachments/assets/0cf59f98-fd3a-47c3-9432-ce9aebba0ff3" />

An adjustable DC output, 3 V – 18 V, able to power external loads. The output voltage is set with a hardware thumbwheel. The MCU samples the output through a 1:13 divider and shows the voltage live in the **PWR** label.

### Signal Generator

<img width="902" height="645" alt="WhatsApp Image 2026-12-21 at 18 09 07" src="https://github.com/user-attachments/assets/d38f5ed9-5c4d-470b-bec6-bc640f1a3342" />
*Sinwave*

<img width="1074" height="766" alt="Square" src="https://github.com/user-attachments/assets/a64881f2-32f8-4076-bf67-6da726eb716c" />
*Square*

<img width="952" height="697" alt="Saw" src="https://github.com/user-attachments/assets/de1db7b2-2d6f-4d66-8595-f5c4705dd49d" />
*Saw*

Outputs sine, triangle or square waves (or OFF) at preset frequencies from 50 Hz to 50 kHz. Shape and frequency are selected in software from the **SIGNAL** panel.

- The DAC is driven by circular DMA, clocked by TIM5. Every time the shape or frequency changes, the waveform table is regenerated.
- Each period normally uses 1000 points. Above 500 Hz that would exceed the 500 kSa/s limit, so the update rate is clamped and the point count per period is reduced instead. TIM5 uses the same PSC/ARR search as the oscilloscope.


### Oscilloscope

<img width="1186" height="853" alt="5Khzsquare" src="https://github.com/user-attachments/assets/38558ea3-50aa-4e4b-b1fc-3127f93bf234" />
*5 KHz Square*

<img width="1154" height="847" alt="200microsec scalar" src="https://github.com/user-attachments/assets/3efd9df3-0fe9-4d58-8f8a-fbef8abf87e3" />
*5 KHz Square with 200 microsecond scalarin X-Axis*

<img width="1325" height="929" alt="500mv scalar" src="https://github.com/user-attachments/assets/f5fe980b-2113-4506-a495-2c639846a3aa" />
*5 KHz Square with 500 mV scalar in Y-Axis*



Single-channel capture of 1024 samples. Time/div runs from 10 µs to 500 ms, V/div starts at 1 mV, and there are two X cursors and two Y cursors with on-screen readouts. The trigger level is set with a hardware thumbwheel; the MCU reads it and passes it to the waveform display.

- **Hardware edge trigger.** A trigger edge on PA3 (EXTI3) starts ADC1 + DMA, clocked by TIM3, to capture one buffer. The EXTI line is disabled during the capture, so that further edges cannot restart the DMA. It is re-enabled in the conversion-complete callback, after both the EXTI and NVIC pending flags are cleared.
- **Forced trigger with a software timer.** A pure edge trigger would freeze the screen whenever there is no periodic input. A 100 ms auto-reload FreeRTOS software timer generates a *software* EXTI3 event, so forced and real triggers go through the same capture path. Every real trigger calls `xTimerResetFromISR`, so the forced trigger only fires after 100 ms without an edge.
- **Optimal sampling rate.** Changing time/div recomputes the sampling rate so that the 1024 samples exactly span the 8 horizontal divisions on screen: `rate = 1024 / (8 × time/div)`, capped at 500 kSa/s. The rate is turned into TIM3 settings by searching for the smallest prescaler (PSC) whose auto-reload value (ARR) still fits in 16 bits. An update event is then forced so that the new PSC takes effect immediately.

---

## Hardware

- **MCU**: STM32F103RCT6 (Cortex-M3, 72 MHz)
- **Display**: SPI LCD on SPI1 with DMA (PB3 SCK, PB5 MOSI, PB4 RST, PC12 D/C, PB6 backlight)
- **ADC1**:
  - **Injected group**, triggered by TIM2 TRGO every 100 ms: DMM input (IN9), internal Vrefint, power-supply output and trigger level
  - **Regular group**, triggered by TIM3 with DMA: oscilloscope samples
- **Oscilloscope trigger**: PA3 (EXTI3)
- **DAC**: channel 1 (PA4), clocked by TIM5 with circular DMA
- **Input**: KEY1–KEY4, UP, DOWN
- **Other**: buzzer (PC8), status LED, USART1 debug output

---

## Controls

| Key | Action |
|---|---|
| KEY1 | Focus **RUN TYPE** panel |
| KEY2 | Focus **SCALE** panel (press again to switch between X and Y) |
| KEY3 | Focus **VERNIER** panel (cycles X1 → X2 → Y1 → Y2) |
| KEY4 | Focus **SIGNAL** panel (switch between shape and frequency) |
| UP / DOWN | Adjust the focused item |

The power-supply voltage, the signal-generator amplitude and the trigger level are set with the hardware thumbwheels.

---

## Build

Built with **CMake + Ninja** and the **arm-none-eabi-gcc** toolchain. The project was generated by STM32CubeMX (`FreeRTOS.ioc`) and uses the HAL. It works with the VS Code STM32 extension or the plain command line:

```bash
cmake --preset Debug
cmake --build --preset Debug
```

Flash `build/Debug/FreeRTOS.elf` via ST-Link (SWD).

> The LCD library (`Drivers/lcd.a`, `lcd.h`, `lcd_tool.exe`) is not included in this repository.

---

## Repository Structure

```
├── Core/                 CubeMX-generated init, main.c (task creation), ISRs
├── FreeRTOS/             FreeRTOS kernel (heap_4, ARM_CM3 port)
├── Drivers/
│   ├── Key_Driver/       Instance driver: generic key (handle + callback)
│   ├── Buzzer_Driver/    Instance driver: generic buzzer
│   ├── STM32F1xx_HAL_Driver/, CMSIS/
│   └── lcd.a, lcd.h, lcd_tool.exe   Third-party LCD library (only the CARD_* colours in lcd.h are mine)
├── User/
│   ├── Task/             Task layer: key, LCD, buzzer
│   ├── Keys/, Buzzer/    Instance layer: concrete keys and buzzer
│   ├── DMM/              Multimeter and power-supply measurement
│   ├── Oscilloscope/     Triggered capture, sampling-rate control
│   ├── Signal_Generator/ DAC waveform tables, output-rate control
│   └── GUI/              One module per on-screen widget
├── cmake/, CMakeLists.txt, CMakePresets.json
└── FreeRTOS.ioc
```

---

## Roadmap

- [ ] Make **STEP** (single-shot) run mode functional
- [ ] Use task notifications to optimise the key task and to replace the semaphores
- [ ] Defensive programming against race conditions: protect shared state with mutexes, or by suspending the scheduler
