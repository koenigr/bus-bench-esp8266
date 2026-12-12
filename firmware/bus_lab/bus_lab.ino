#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>

// Keep local credentials in an untracked header (e.g., include/secrets.h)
// and avoid hardcoding network passwords in tracked source files.

enum class BusMode : uint8_t {
  I2C_MODE = 0,
  SPI_MODE = 1
};

static BusMode currentMode = BusMode::I2C_MODE;
static uint32_t busClockHz = 400000;

// Adjust pins to match your ESP8266 board and BMP280 breakout wiring
static const uint8_t PIN_SDA = 4;      // D2 on NodeMCU
static const uint8_t PIN_SCL = 5;      // D1 on NodeMCU
static const uint8_t PIN_CS_1 = 15;    // D8 on NodeMCU (BMP280 #1 CS in SPI mode)
static const uint8_t PIN_CS_2 = 2;     // D4 on NodeMCU (BMP280 #2 CS in SPI mode)

static const uint8_t BMP280_ADDR_1 = 0x76;
static const uint8_t BMP280_ADDR_2 = 0x77;
static const uint8_t BMP280_REG_ID = 0xD0;

void configureBus() {
  if (currentMode == BusMode::I2C_MODE) {
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(busClockHz);
    Serial.printf("[MODE] I2C initialized at %lu Hz\n", static_cast<unsigned long>(busClockHz));
  } else {
    pinMode(PIN_CS_1, OUTPUT);
    pinMode(PIN_CS_2, OUTPUT);
    digitalWrite(PIN_CS_1, HIGH);
    digitalWrite(PIN_CS_2, HIGH);
    SPI.begin();
    SPI.setFrequency(busClockHz);
    Serial.printf("[MODE] SPI initialized at %lu Hz\n", static_cast<unsigned long>(busClockHz));
  }
}

uint8_t readChipIdI2C(uint8_t addr) {
  Wire.beginTransmission(addr);
  Wire.write(BMP280_REG_ID);
  if (Wire.endTransmission(false) != 0) {
    return 0x00;
  }
  if (Wire.requestFrom(addr, static_cast<uint8_t>(1)) != 1) {
    return 0x00;
  }
  return Wire.read();
}

uint8_t readChipIdSPI(uint8_t csPin) {
  SPI.beginTransaction(SPISettings(busClockHz, MSBFIRST, SPI_MODE0));
  digitalWrite(csPin, LOW);
  SPI.transfer(BMP280_REG_ID | 0x80); // Bit 7 = 1 for SPI read
  uint8_t id = SPI.transfer(0x00);
  digitalWrite(csPin, HIGH);
  SPI.endTransaction();
  return id;
}

void runPollBenchmark(uint16_t iterations) {
  uint32_t tStartUs = micros();
  uint8_t id1 = 0;
  uint8_t id2 = 0;

  for (uint16_t i = 0; i < iterations; i++) {
    if (currentMode == BusMode::I2C_MODE) {
      id1 = readChipIdI2C(BMP280_ADDR_1);
      id2 = readChipIdI2C(BMP280_ADDR_2);
    } else {
      id1 = readChipIdSPI(PIN_CS_1);
      id2 = readChipIdSPI(PIN_CS_2);
    }
  }

  uint32_t elapsedUs = micros() - tStartUs;
  Serial.printf("BENCH,mode=%s,clk=%lu,iters=%u,us=%lu,id1=0x%02X,id2=0x%02X\n",
                currentMode == BusMode::I2C_MODE ? "I2C" : "SPI",
                static_cast<unsigned long>(busClockHz),
                iterations,
                static_cast<unsigned long>(elapsedUs),
                id1,
                id2);
}

void handleSerialCommand(const String& line) {
  String cmd = line;
  cmd.trim();

  if (cmd.equalsIgnoreCase("MODE I2C")) {
    currentMode = BusMode::I2C_MODE;
    configureBus();
  } else if (cmd.equalsIgnoreCase("MODE SPI")) {
    currentMode = BusMode::SPI_MODE;
    configureBus();
  } else if (cmd.startsWith("CLK ")) {
    uint32_t hz = static_cast<uint32_t>(cmd.substring(4).toInt());
    if (hz > 0) {
      busClockHz = hz;
      configureBus();
    }
  } else if (cmd.startsWith("RUN ")) {
    uint16_t iters = static_cast<uint16_t>(cmd.substring(4).toInt());
    runPollBenchmark(iters > 0 ? iters : 100);
  } else if (cmd.equalsIgnoreCase("PING")) {
    Serial.println("PONG");
  } else {
    Serial.println("ERR unknown command (try PING | MODE I2C | MODE SPI | CLK <hz> | RUN <n>)");
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("ESP8266 Bus Lab ready.");
  configureBus();
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    handleSerialCommand(line);
  }
}
