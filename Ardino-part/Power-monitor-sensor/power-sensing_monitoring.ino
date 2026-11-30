// ina260_test.ino
// Sample sketch: reads voltage, current and power from an INA260 over I2C.
// Board: Arduino Mega 2560 (SDA = pin 20, SCL = pin 21)

#include <Adafruit_INA260.h>

Adafruit_INA260 ina260 = Adafruit_INA260();

void setup() {
  Serial.begin(9600);
  while (!Serial) { }

  Serial.println("INA260 power monitor test");

  // Default I2C address is 0x40 (A0 and A1 both tied to GND)
  if (!ina260.begin()) {
    Serial.println("INA260 not found. Check wiring and I2C address.");
    while (1) { }
  }

  ina260.setMode(INA260_MODE_CONTINUOUS);
  ina260.setAveragingCount(INA260_COUNT_16);   // smoother readings

  Serial.println("INA260 ready");
  Serial.println("Voltage(V), Current(mA), Power(mW)");
}

void loop() {
  float voltage_V  = ina260.readBusVoltage() / 1000.0;  // mV -> V
  float current_mA = ina260.readCurrent();
  float power_mW   = ina260.readPower();

  Serial.print(voltage_V, 3);
  Serial.print(", ");
  Serial.print(current_mA, 1);
  Serial.print(", ");
  Serial.println(power_mW, 1);

  delay(500);
}
