# 🤝 Contributing to Vortex-U

First off, thank you for considering contributing to Vortex-U! This project is dedicated to pushing the hardware limits of the ESP32-U for Wi-Fi security research.

## Development Standards

To maintain the high-velocity performance of the **Vortex Engine**, all contributions must adhere to the following hardware-software constraints verified during v1.0.0 testing:

### 1. Timing & Injection
* **Delay Threshold**: The internal `delayMicroseconds` should not drop below **100µs**. Lower values risk saturating the radio DMA and causing hardware hangs.
* **Burst Ratio**: The current optimal burst is **256 packets** per cycle. Increasing this may trigger the Task Watchdog Timer (TWDT) on Core 0.

### 2. Dual-Core Integrity
* **Core Isolation**: The injection engine must remain pinned to **Core 0**. 
* **OS Yielding**: Every burst sequence must include a `vTaskDelay` (minimum 1ms) to allow the IDLE task to reset the watchdog and prevent system reboots.

## Performance Verification
If you are submitting a PR that modifies the injection logic, please include a **Performance Matrix** in your description using the following template:

| Frequency | Avg PPS (New) | Avg PPS (v1.0.0) | Stability (Minutes) |
| :--- | :--- | :--- | :--- |
| 80 MHz | | ~8,212 | |
| 160 MHz | | ~8,945 | |
| 240 MHz | | ~9,238 | |

*Note: All PPS metrics must be derived from internal hardware telemetry.*

## Pull Request Process
1. **Branching**: Create a feature branch (e.g., `feature/turbo-mode`).
2. **Testing**: Verify that your changes do not prevent the system from operating through a **Deep Hybrid Reset** (switching MHz modes).
3. **Documentation**: Update `TECHNICAL.md` if you introduce new hardware register queries or core-specific logic.

## Safety Warning
This tool is for **authorized educational use only**. Contributions that facilitate illegal activity or bypass ethical safeguards will be rejected.
