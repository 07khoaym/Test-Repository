#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

#define LED_OPEN 26
#define LED_CLOSED 25

#define REED_OPEN 22
#define REED_CLOSED 23

#define PD_LAMP 19
#define OAS_READ 32

unsigned long previousMillis = 0;
unsigned long currentMillis;
const unsigned long interval = 100;

enum States
{
  OPEN,
  CLOSED,
  TRANSITIONING
};

States DoorState;

void setup()
{
  Serial.begin(115200);

  pinMode(LED_OPEN, OUTPUT);
  pinMode(LED_CLOSED, OUTPUT);
  pinMode(REED_OPEN, INPUT_PULLUP);
  pinMode(REED_CLOSED, INPUT_PULLUP);

  pinMode(PD_LAMP, INPUT);
  pinMode(OAS_READ, INPUT_PULLUP);
}

void loop()
{
  currentMillis = millis();

  if (currentMillis - previousMillis >= interval)
  {
    previousMillis = currentMillis;

    Serial.print("\r");
    Serial.print("OAS: ");
    Serial.print(digitalRead(OAS_READ));
  }

  if (!digitalRead(REED_OPEN))
  {
    DoorState = OPEN;
  }

  if (!digitalRead(REED_CLOSED))
  {
    DoorState = CLOSED;
  }

  if (digitalRead(REED_OPEN) && digitalRead(REED_CLOSED))
  {
    DoorState = TRANSITIONING;
  }

  switch (DoorState)
  {
  case OPEN:
    digitalWrite(LED_OPEN, HIGH);
    digitalWrite(LED_CLOSED, LOW);
    break;

  case CLOSED:
    digitalWrite(LED_OPEN, LOW);
    digitalWrite(LED_CLOSED, HIGH);
    break;

  case TRANSITIONING:
    digitalWrite(LED_OPEN, LOW);
    digitalWrite(LED_CLOSED, LOW);
    break;

  default:
    break;
  }
}