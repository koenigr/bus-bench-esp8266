# ESP8266 I2C vs. SPI Lab Notes

## Test Environment
* **MCU:** ESP8266 board (`3.3 V` logic level)
* **Sensors:** Dual BMP280 modules (I2C addresses `0x76` / `0x77` or dual `CS` pins in SPI mode)
* **Pull-Up Resistors (I2C):** *Record exact values tested, e.g., `2.2 kOhm`, `4.7 kOhm`, `10 kOhm`*
* **Oscilloscope / Probe Setup:** *Record bandwidth limit, probe attenuation (`10x`), and ground lead connection*
* **Logic Analyzer Setup:** *Record sample rate (e.g., `24 MS/s` or `100 MS/s`) and digital threshold (`3.3 V` CMOS)*

---

## Experiment Log

### 1. I2C Pull-Up Rise-Time Sweep
* **Setup / Conditions:**
* **Measured `10%–90%` Rise Time:**
* **Capture File:**
* **Notes / Takeaways:**

### 2. Clock Frequency Boundary & Signal Integrity
* **I2C Clock Sweep & First Error / Distortion Point:**
* **SPI Clock Sweep & First Error / Distortion Point:**
* **Ringing / Overshoot / Termination Notes:**
* **Capture File:**

### 3. Protocol Overhead, Burst Reads & Throughput
* **I2C Observed Throughput & Overhead:**
* **SPI Observed Throughput & Overhead:**
* **Single-Register vs. Burst Read Comparison:**
* **Capture File:**

### 4. Fault Injection & Bus Recovery
* **Fault Simulated (`SDA` stuck low, `SCL` stuck low, disconnect, glitch):**
* **Recovery Mechanism (9-clock + `STOP`, reset, timeout):**
* **Time to Recover & Post-Recovery Bus State:**
* **Capture File:**

### 5. Wi-Fi Jitter, Logic-Analyzer Sampling & HIL Checks
* **Wi-Fi Active vs. Idle Timing Notes:**
* **Low vs. High Sample-Rate Artifacts:**
* **Automated Test Runner Pass/Fail Summary:**
