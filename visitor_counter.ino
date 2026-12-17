#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int irPin1 = 2; // Entry Sensor
const int irPin2 = 3; // Exit Sensor

const int greenLed = 8; // Permanent Power ON LED
const int led1 = 9;     // Entry Sensor LED
const int led2 = 10;    // Exit Sensor LED

int in_count = 0;
int out_count = 0;
int current_count = 0;

const unsigned long timeout = 1500;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(irPin1, INPUT_PULLUP);
  pinMode(irPin2, INPUT_PULLUP);

  pinMode(greenLed, OUTPUT);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);

  // Green LED ko permanent ON rakhein
  digitalWrite(greenLed, HIGH);

  // Step 1: Welcome Screen (2 seconds)
  lcd.setCursor(4, 0);
  lcd.print("WELCOME!");
  delay(2000);
  lcd.clear();

  // Step 2: Visitor Counter Initializing (2 seconds)
  lcd.setCursor(0, 0);
  lcd.print("VISITOR COUNTER");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  updateDisplay();
}

void loop() {
  // Dono sensor LEDs ko live sensor state ke hisaab se ON/OFF rakhein
  digitalWrite(led1, digitalRead(irPin1) == LOW ? HIGH : LOW);
  digitalWrite(led2, digitalRead(irPin2) == LOW ? HIGH : LOW);

  // Entry: IR1 first, then IR2
  if (digitalRead(irPin1) == LOW) {
    digitalWrite(led1, HIGH);
    unsigned long startTime = millis();
    
    while (millis() - startTime < timeout) {
      digitalWrite(led1, digitalRead(irPin1) == LOW ? HIGH : LOW);
      digitalWrite(led2, digitalRead(irPin2) == LOW ? HIGH : LOW);

      if (digitalRead(irPin2) == LOW) {
        in_count++;
        updateDisplay();
        break;
      }
    }

    while (digitalRead(irPin1) == LOW || digitalRead(irPin2) == LOW) {
      digitalWrite(led1, digitalRead(irPin1) == LOW ? HIGH : LOW);
      digitalWrite(led2, digitalRead(irPin2) == LOW ? HIGH : LOW);
    }
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
  }

  // Exit: IR2 first, then IR1
  else if (digitalRead(irPin2) == LOW) {
    digitalWrite(led2, HIGH);
    unsigned long startTime = millis();
    
    while (millis() - startTime < timeout) {
      digitalWrite(led1, digitalRead(irPin1) == LOW ? HIGH : LOW);
      digitalWrite(led2, digitalRead(irPin2) == LOW ? HIGH : LOW);

      if (digitalRead(irPin1) == LOW) {
        if (current_count > 0) {
          out_count++;
          updateDisplay();
        }
        break;
      }
    }

    while (digitalRead(irPin1) == LOW || digitalRead(irPin2) == LOW) {
      digitalWrite(led1, digitalRead(irPin1) == LOW ? HIGH : LOW);
      digitalWrite(led2, digitalRead(irPin2) == LOW ? HIGH : LOW);
    }
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
  }
}

void updateDisplay() {
  current_count = in_count - out_count;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IN:");
  lcd.print(in_count);
  lcd.print(" OUT:");
  lcd.print(out_count);

  lcd.setCursor(0, 1);
  lcd.print("Current:");
  lcd.print(current_count);
}