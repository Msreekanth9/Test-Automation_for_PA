// keypad_test.ino
// Sample sketch: reads a 4x5 matrix keypad on an Arduino Mega 2560.
// Type digits, press '#' to confirm the number, '*' to clear.
// Pin numbers are examples only - change them to match your wiring.

#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 5;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A', 'B'},
  {'4', '5', '6', 'C', 'D'},
  {'7', '8', '9', 'E', 'F'},
  {'*', '0', '#', 'G', 'H'}
};

byte rowPins[ROWS] = {22, 23, 24, 25};
byte colPins[COLS] = {26, 27, 28, 29, 30};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String entry = "";

void setup() {
  Serial.begin(9600);
  Serial.println("Keypad test ready");
  Serial.println("Type digits, # = confirm, * = clear");
}

void loop() {
  char key = keypad.getKey();

  if (key == NO_KEY) return;

  if (key >= '0' && key <= '9') {
    entry += key;
    Serial.print("Entry: ");
    Serial.println(entry);
  }
  else if (key == '*') {
    entry = "";
    Serial.println("Entry cleared");
  }
  else if (key == '#') {
    if (entry.length() > 0) {
      int value = entry.toInt();
      Serial.print("Value confirmed: ");
      Serial.println(value);
      entry = "";
    } else {
      Serial.println("Nothing entered");
    }
  }
  else {
    Serial.print("Function key pressed: ");
    Serial.println(key);
  }
}
