// mcp4921_test.ino
// Sample sketch: sets the output of an MCP4921 12-bit SPI DAC.
// Board: Arduino Mega 2560 (MOSI = pin 51, SCK = pin 52). CS pin is an example.
//
// Serial commands (9600 baud, line ending = Newline):
//   2048    -> set DAC code (0 to 4095)
//   v2.5    -> set output voltage in volts (0 to VREF)

#include <SPI.h>

const int CS_PIN = 53;          // chip select (example pin)
const float VREF = 5.0;         // reference voltage on the DAC's VREF pin

void writeDAC(uint16_t code) {
  if (code > 4095) code = 4095;

  // 16-bit command: 0011 xxxx xxxx xxxx
  // bit15 = 0 (DAC A), bit14 = 0 (unbuffered), bit13 = 1 (gain 1x), bit12 = 1 (output on)
  uint16_t command = 0x3000 | code;

  digitalWrite(CS_PIN, LOW);
  SPI.transfer(command >> 8);
  SPI.transfer(command & 0xFF);
  digitalWrite(CS_PIN, HIGH);
}

void setup() {
  Serial.begin(9600);

  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);

  SPI.begin();
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));

  writeDAC(0);

  Serial.println("MCP4921 DAC test");
  Serial.println("Type a code (0-4095) or a voltage like v2.5");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() == 0) return;

    uint16_t code;

    if (input.charAt(0) == 'v' || input.charAt(0) == 'V') {
      float volts = input.substring(1).toFloat();
      if (volts < 0 || volts > VREF) {
        Serial.println("ERR: voltage must be 0 to VREF");
        return;
      }
      code = (uint16_t)((volts / VREF) * 4095.0 + 0.5);
    } else {
      long value = input.toInt();
      if (value < 0 || value > 4095) {
        Serial.println("ERR: code must be 0 to 4095");
        return;
      }
      code = (uint16_t)value;
    }

    writeDAC(code);

    float outVolts = VREF * code / 4096.0;
    Serial.print("DAC code ");
    Serial.print(code);
    Serial.print(" -> approx ");
    Serial.print(outVolts, 3);
    Serial.println(" V");
  }
}
