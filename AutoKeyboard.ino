#define OSX 0
#define WINDOWS 1
#define UBUNTU 2

#include "USB.h"
#include "USBHIDKeyboard.h"
#include "WiFi.h"
#include "soc/periph_defs.h"

USBHIDKeyboard Keyboard;

const int BUTTON_PIN = 0;
const char *PHRASE = "Hello world";

#define BUTTON_WAKEUP_LEVEL 0

void setup()
{
  WiFi.mode(WIFI_OFF);
  setCpuFrequencyMhz(80);

  pinMode(BUILTIN_LED, OUTPUT);
  digitalWrite(BUILTIN_LED, HIGH);

  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Keyboard.begin();
  USB.begin();

  digitalWrite(BUILTIN_LED, LOW);
  delay(333);
  digitalWrite(BUILTIN_LED, HIGH);
  delay(333);
  digitalWrite(BUILTIN_LED, LOW);
}

void loop()
{
  digitalWrite(BUILTIN_LED, LOW);

  delay(100);
  handleButtonPress();
}

void handleButtonPress()
{
  if (digitalRead(BUTTON_PIN) == LOW)
  {
    analogWrite(BUILTIN_LED, 100);
    printWithKeyboard(PHRASE);
    delay(300);
    waitForButtonRelease();
    analogWrite(BUILTIN_LED, 0);
    digitalWrite(BUILTIN_LED, LOW);
  }
}

void waitForButtonRelease()
{
  while (digitalRead(BUTTON_PIN) == LOW)
  {
    delay(10);
  }
  delay(50);
}

void printWithKeyboard(const char *str)
{
  for (int i = 0; str[i] != '\0'; i++)
  {
    char currentChar = str[i];
    Keyboard.press(currentChar);
    delay(10);
    Keyboard.releaseAll();
    delay(10);
  }
}

bool checkButtonPressed()
{
  if (digitalRead(BUTTON_PIN) == LOW)
  {
    delay(50);
    if (digitalRead(BUTTON_PIN) == LOW)
    {
      return true;
    }
  }
  return false;
}