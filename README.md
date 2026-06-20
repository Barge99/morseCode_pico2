# Bare-Metal Morse Code Translator v1.0

A high-performance, embedded C firmware application developed for the **Raspberry Pi Pico 2 (RP2350)**. This project captures raw terminal inputs over a serial connection, sanitizes character case logic on-the-fly, and translates the data stream into precise Morse code signals transmitted via the board's physical LED.

---

## 🛠️ Key Architectural Features & Optimizations

* **O(1) Constant-Time Lookup Table:** Intentionally utilizes a static 2D lookup table to map alphanumeric characters directly to Morse symbols. This design pattern replaces complex string parsing algorithms, significantly reducing CPU cycles and maintaining a lightweight memory footprint ideal for constrained hardware environments.
* **Non-Blocking Serial Polling:** Uses 0ms timeout cycles via `getchar_timeout_us(0)` to continuously poll the hardware register for keyboard inputs without stalling core execution.
* **Immediate Register Flushing:** Invokes `fflush(stdout)` immediately following character echo to bypass standard line-buffering, preventing stream caching and protecting the data pipeline from multi-keystroke corruption.
* **Modular Signal Encapsulation:** Decouples complex signaling patterns into dedicated helper functions (`dot()`, `dash()`, `space()`) utilizing precise binary hardware sleep cycles to control physical LED duty cycles.

---

## 🔌 Hardware Requirements

* **Microcontroller:** Raspberry Pi Pico 2 (RP2350 architecture)
* **Host Interface:** Micro-USB / USB-C data cable connected to a host machine running a Serial Terminal emulator (Baud Rate: `115200`).

---

## 🚀 How to Build and Flash

This project relies on the official **Raspberry Pi Pico SDK** and a CMake build toolchain.

### 1. Compile the Project
Open your local terminal environment and execute the following standard build commands:

```bash
mkdir build
cd build
cmake ..
make

2. Load the Firmware
Hold down the BOOTSEL button on your Raspberry Pi Pico 2 while plugging it into your host machine.

The device will mount as a mass storage volume named RP3-BOOT.

Locate the compiled morseCode.uf2 file inside your local build/ directory and drag-and-drop it directly onto the mounted volume.

The board will automatically reboot and initialize the application.

Note: A deliberate 10-second boot-delay is programmed into initialization to allow the host operating system's serial monitor sufficient time to enumerate and attach to the COM port.

🔮 Future Roadmap: Version 2.0
The next phase of this project will transition the architecture into a completely standalone physical consumer device by removing dependence on a host laptop terminal:

Input Interface: Integrating a hardware push-button interface utilizing an optimized timing algorithm and software debouncing routines to capture human-entered Morse code.

Output Interface: Interfacing a 128x64 SSD1306 OLED display using the I2C Serial Communication Protocol to translate physical taps back into clear text on an external screen.