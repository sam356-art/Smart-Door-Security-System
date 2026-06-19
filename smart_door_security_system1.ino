#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int doorPin = A0;
const int armPin = A1;

const int ledPin = 13;
const int buzzerPin = 8;

bool armed = false;
bool lastArmButton = HIGH;

void setup() {
  pinMode(doorPin, INPUT_PULLUP);
  pinMode(armPin, INPUT_PULLUP);

  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("SMART SECURITY");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM READY");

  delay(2000);
  lcd.clear();
}

void loop() {

  bool armButton = digitalRead(armPin);
  
  if (armButton == LOW && lastArmButton == HIGH) {

    armed = !armed;

    lcd.clear();

    if (armed) {
      lcd.setCursor(0, 0);
      lcd.print("ARMING...");
      lcd.setCursor(0, 1);
      lcd.print("PLEASE WAIT");

      delay(2000);
      lcd.clear();
    } else {
      lcd.setCursor(0, 0);
      lcd.print("SYSTEM");
      lcd.setCursor(0, 1);
      lcd.print("DISARMED");

      delay(1000);
      lcd.clear();
    }

    delay(250); 
  }

  lastArmButton = armButton;

  bool doorOpen = digitalRead(doorPin);

  if (!armed) {

    lcd.setCursor(0, 0);
    lcd.print("SYSTEM READY   ");
    lcd.setCursor(0, 1);
    lcd.print("DISARMED       ");

    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  else {

    if (doorOpen == HIGH) {

      lcd.setCursor(0, 0);
      lcd.print("INTRUSION ALERT");
      lcd.setCursor(0, 1);
      lcd.print("DOOR OPEN      ");

      digitalWrite(ledPin, HIGH);

      digitalWrite(buzzerPin, HIGH);
      delay(200);
      digitalWrite(buzzerPin, LOW);
      delay(200);

    } else {

      lcd.setCursor(0, 0);
      lcd.print("SYSTEM ARMED   ");
      lcd.setCursor(0, 1);
      lcd.print("DOOR SAFE      ");

      digitalWrite(ledPin, LOW);
      digitalWrite(buzzerPin, LOW);
    }
  }
}