#define OSX     0
#define WINDOWS 1
#define UBUNTU  2

#include "USB.h"
#include "USBHIDKeyboard.h"
USBHIDKeyboard Keyboard;


const int BUTTON_PIN = 0; 
const char* PHRASE = "Hello world";
bool hasTyped = false;     // Flag to prevent repeated typing

void setup() {
  pinMode(BUILTIN_LED, OUTPUT);
  // analogWrite(BUILTIN_LED, 100);
  digitalWrite(BUILTIN_LED, HIGH);

  delay(1000);
  
  pinMode(BUTTON_PIN, INPUT_PULLUP); 

  Keyboard.begin();
  USB.begin();
  // Serial.begin(115200);

  delay(333);
  digitalWrite(BUILTIN_LED, LOW);
  delay(333);
  digitalWrite(BUILTIN_LED, HIGH);
  delay(333);
  digitalWrite(BUILTIN_LED, LOW);
}

void loop() {
  if(checkButtonPressed()){
    digitalWrite(BUILTIN_LED, HIGH);
    printWithKeyboard(PHRASE);
    delay(500);
    digitalWrite(BUILTIN_LED, LOW);
  }

  delay(100);
}


void printWithKeyboard(const char* str) {
  for (int i = 0; str[i] != '\0'; i++) {
    char currentChar = str[i];
    Keyboard.press(currentChar); 
    delay(10);
    Keyboard.releaseAll();
    delay(10);
  }
}

bool checkButtonPressed() {
  if (digitalRead(BUTTON_PIN) == LOW) { 
    delay(50); 
    if (digitalRead(BUTTON_PIN) == LOW) {
      return true;
    }
  }
  return false;
}