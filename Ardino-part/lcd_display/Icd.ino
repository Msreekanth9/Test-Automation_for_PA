// lcd_test.ino
// Sample sketch: shows text and a changing dummy reading on a 16x2 LCD.
// Board: Arduino Mega 2560. Pin numbers are examples only.

#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

float dummyVoltage = 0.0;

void setup() {
  lcd.begin(16, 2);
  lcd.print("PA Test Jig");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Dummy value that increases from 0.00 to 5.00 V, then restarts
  dummyVoltage += 0.25;
  if (dummyVoltage > 5.0) dummyVoltage = 0.0;

  lcd.setCursor(0, 0);
  lcd.print("Voltage:        ");  // clears the old text
  lcd.setCursor(9, 0);
  lcd.print(dummyVoltage, 2);
  lcd.print(" V");

  lcd.setCursor(0, 1);
  lcd.print("Status: OK      ");

  delay(500);
}
