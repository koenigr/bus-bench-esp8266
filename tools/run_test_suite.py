import csv
import time
from datetime import datetime, timezone
from pathlib import Path
import serial


def send_and_read(ser: serial.Serial, command: str, timeout_s: float = 2.0) -> list[str]:
    ser.reset_input_buffer()
    ser.write((command.strip() + "\n").encode("utf-8"))
    deadline = time.monotonic() + timeout_s
    lines: list[str] = []

    while time.monotonic() < deadline:
        raw = ser.readline()
        if not raw:
            continue
        text = raw.decode("utf-8", errors="replace").strip()
        if text:
            lines.append(text)
            if text.startswith("BENCH,") or text in {"PONG"} or text.startswith("[MODE]"):
                if text.startswith("BENCH,") or text == "PONG":
                    break
    return lines


def evaluate_pass_fail(bench_line: str, max_us: int) -> tuple[str, str]:
    # Expected format: BENCH,mode=I2C,clk=400000,iters=100,us=...,id1=0x58,id2=0x58
    parts = dict(item.split("=", 1) for item in bench_line.split(",")[1:] if "=" in item)
    try:
        elapsed_us = int(parts.get("us", "0"))
    except ValueError:
        return "FAIL", "invalid_timing"

    if elapsed_us <= 0:
        return "FAIL", "zero_or_missing_us"
    if elapsed_us > max_us:
        return "FAIL", f"elapsed_us={elapsed_us}_exceeds_{max_us}"
    return "PASS", f"elapsed_us={elapsed_us}"


def run_suite(port: str, baudrate: int, out_csv: Path) -> None:
    test_cases = [
        {"name": "i2c_400k_100", "commands": ["MODE I2C", "CLK 400000", "RUN 100"], "max_us": 250000},
        {"name": "spi_2m_100", "commands": ["MODE SPI", "CLK 2000000", "RUN 100"], "max_us": 100000},
    ]

    out_csv.parent.mkdir(parents=True, exist_ok=True)
    fieldnames = ["timestamp_utc", "test_case", "status", "detail", "raw_response"]

    with serial.Serial(port=port, baudrate=baudrate, timeout=0.2) as ser, out_csv.open(
        "w", newline="", encoding="utf-8"
    ) as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        time.sleep(1.5)  # Allow ESP8266 serial reset if triggered on port open

        for case in test_cases:
            collected: list[str] = []
            for cmd in case["commands"]:
                collected.extend(send_and_read(ser, cmd))

            bench_lines = [ln for ln in collected if ln.startswith("BENCH,")]
            if bench_lines:
                status, detail = evaluate_pass_fail(bench_lines[-1], case["max_us"])
            else:
                status, detail = "FAIL", "no_bench_output"

            writer.writerow(
                {
                    "timestamp_utc": datetime.now(timezone.utc).isoformat(),
                    "test_case": case["name"],
                    "status": status,
                    "detail": detail,
                    "raw_response": " | ".join(collected),
                }
            )
            print(f"[{status}] {case['name']}: {detail}")


if __name__ == "__main__":
    # Replace COM3 / /dev/ttyUSB0 with your actual serial device before running
    run_suite(
        port="/dev/ttyUSB0",
        baudrate=115200,
        out_csv=Path("captures/test_run_template.csv"),
    )
