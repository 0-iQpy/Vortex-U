# Vortex-U Technical Specifications

This document outlines the low-level architecture and hardware-software interaction that enables **Vortex-U v1.0.0** to achieve its verified performance metrics.

## 1. Dual-Core Task Allocation
Vortex-U leverages the ESP32’s dual-core architecture to prevent high-velocity radio activity from blocking system-critical functions.

* **Core 0 (Injection Engine)**: Dedicated entirely to the "Vortex Engine" loop. It operates independently of the main Arduino `loop()` to ensure zero-latency frame delivery.
* **Core 1 (System Controller)**: Manages the WebServer, WebUI requests, and real-time MHz switching logic.

## 2. The Vortex Engine Architecture
The engine bypasses standard OSI layers by communicating directly with the Wi-Fi Layer 2 (Data Link Layer).

### Injection Logic
* **Buffer Saturation**: A **256-packet burst** ensures the radio’s DMA (Direct Memory Access) buffer remains saturated for consistent throughput.
* **Timing Optimization**: A reduced `delayMicroseconds` of **100µs** minimizes radio idle time, pushing average throughput past **9,000 PPS**.
* **Sanity Bypass**: A custom `bypass.cpp` wrapper overrides the SDK's sanity checks, preventing the hardware from discarding crafted management frames.



## 3. Clock Management & Reset Logic
Vortex-U implements a **Deep Hybrid Reset** sequence to reconfigure the hardware for different operational modes.

1. **De-init**: The `esp_wifi_deinit()` call clears the previous radio state.
2. **Frequency Shift**: `setCpuFrequencyMhz()` reconfigures the PLL clock domains.
3. **Re-init**: The Wi-Fi stack is re-initialized under the new clock domain to ensure timing stability.

## 4. Hardware Telemetry
The system queries hardware registers directly rather than relying on software-defined variables.
* **MHz Detector**: Uses `getCpuFrequencyMhz()` to provide verified telemetry in the serial logs.
* **Atomic Counter**: The `total_sent` variable is `volatile` to ensure accurate cross-core reading between the injection and debug tasks.

## 5. Known Behaviors
* **Error 12308**: During reset, the system may report `netstack cb reg failed`. This is non-critical as the Vortex Engine operates independently of high-level netstack callbacks.
