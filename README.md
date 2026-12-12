# esp8266_experiments

**I2C vs. SPI Protocol & Signal Integrity Evaluation Using Dual BMP280 Sensors**

ESP8266 hardware and firmware testbed comparing I2C and SPI communication with two identical BMP280 pressure/temperature sensors. The repository tracks firmware experiments, oscilloscope and logic-analyzer captures, fault-recovery behavior, and automated test-sequencer scripts, linked into the cross-project **Hardware Lab** tracker.

> **Note:** Keep Wi-Fi credentials and local network secrets out of version control (use an untracked local config header such as `include/secrets.h` ignored by `.gitignore`).

---

## Hardware & Instrumentation Setup

| Component / Instrument | Role in Experiment | Notes / Configuration |
| :--- | :--- | :--- |
| **ESP8266** (e.g., NodeMCU / dev board) | Bus master, firmware runner, HTTP/Serial control interface | Verify 3.3 V logic/supply compatibility with BMP280 breakout boards |
| **2x BMP280 Sensors** | Identical target slaves for I2C and SPI comparisons | Distinct I2C addresses (`0x76` / `0x77` via `SDO`) or separate SPI `CS` lines |
| **Switchable Pull-Up Resistors & Fault Rig** | I2C rise-time testing and controlled bus-fault injection | Swappable pull-up values; GPIO-driven MOSFET/mux for stuck-line faults |
| **Oscilloscope** | Analog signal integrity & timing measurements | Measure `10%–90%` rise/fall times, RC curves, ringing, overshoot, and ground noise |
| **Logic Analyzer** | Digital protocol decode & timing verification | Measure address/command/ACK overhead, burst throughput, jitter, and sample-rate aliasing |
| **Host PC (Python Test Runner)** | Automated test sequencing & artifact logging | Drives test modes/faults over Serial/HTTP, checks pass/fail bounds, writes CSV/JSON logs |

---

## I2C vs. SPI Scope & Logic-Analyzer Tests

* **Protocol Overhead & Throughput:** Capture transactions on the logic analyzer to compare framing/addressing overhead, active bus time, single-register vs. multi-byte burst reads, and sensor oversampling/filter cadence.
* **I2C Pull-Up Rise Times:** Sweep I2C pull-up resistor values and probe waveforms on the oscilloscope to measure rising-edge `10%–90%` transition times and bus capacitance effects.
* **Clock Boundary & Signal Integrity:** Step I2C and SPI clock speeds upward to observe rising/falling edge distortion, ringing/overshoot, source-series termination effects, and bit/ACK errors.
* **Fault Injection & Bus Recovery:** Simulate stuck-low `SDA`/`SCL`, floating/disconnected leads, and power/CS glitches; verify 9-clock recovery + `STOP` sequences and non-blocking timeout state machines.
* **Timing Jitter & Sampling Limits:** Compare hardware vs. bit-banged transfers under active Wi-Fi load, and test logic-analyzer sample rates to observe missed edges and sampling aliasing.

---

## Milestones & Tracking

Tracked across the **Hardware Lab** project (replace `<your-org-or-user>` and `<project-number>` with your GitHub project URL):

* **Board / Project Link:** `https://github.com/orgs/<your-org-or-user>/projects/<project-number>` *(Hardware Lab)*
* **Milestone 1 — Core Lab & Baseline Report:** Repo/secrets hygiene, dual-BMP280 wiring, selectable I2C/SPI firmware, logic-analyzer overhead/throughput captures, pull-up rise-time sweep, clock boundary tests, fault/recovery basics, 9-clock I2C recovery state machine, and initial lab notes.
* **Milestone 2 — Stress, Fault Rig & Capture Depth:** Live web telemetry dashboard, GPIO-controlled fault injection, multi-master bus contention, cable-length/thermal sweeps, LittleFS/CSV logging, BMP280 burst vs. single-register benchmarks, hardware/bit-banged Wi-Fi jitter, signal-integrity termination tests, and logic-analyzer Nyquist sampling checks.
* **Milestone 3 — HIL Automation & Engineering Case Study:** Automated Python test sequencer with pass/fail checks, regression/calibration checks, and a consolidated failure-mode analysis and interview case study.

---

## Planned Repository Layout

```text
esp8266_experiments/
├── firmware/          # ESP8266 sketches/modules (I2C/SPI modes, recovery, web/serial API)
├── tools/             # Python HIL test sequencer, log parsers, and plotting scripts
├── captures/          # Oscilloscope & logic-analyzer exports, waveform notes, and CSV logs
├── docs/              # Lab notes, wiring tables, test plans, and failure-mode case study
└── README.md
