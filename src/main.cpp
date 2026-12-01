#include <Arduino.h>

<<<<<<< Updated upstream


// Function declarations
int getIntFromUser(const char* message);
float getFloatFromUser(const char* message);
float add(float x, float y);
float multiply(float x, float y);

void setup() {
  Serial.begin(9600);
  while (!Serial) {
    ; // Wait for Serial Monitor to open
  }
}

void loop() {
  Serial.println("\n--- Calculator Menu ---");
  Serial.println("1. Addition (+)");
  Serial.println("2. Multiplication (*)");

  int choice = getIntFromUser("Choose an option (1 or 2): ");

  if (choice == 1) {
    float number1 = getFloatFromUser("Enter first number: ");
    float number2 = getFloatFromUser("Enter second number: ");
    float result = add(number1, number2);
    Serial.println("The result is: " + String(result));
  } else if (choice == 2) {
    float number1 = getFloatFromUser("Enter first number: ");
    float number2 = getFloatFromUser("Enter second number: ");
    float result = multiply(number1, number2);
    Serial.println("The result is: " + String(result));
  } else {
    Serial.println("Invalid choice! Please enter 1 or 2.");
  }
}

// Function definitions
float add(float x, float y) {
  return x + y;
}

float multiply(float x, float y) {
  return x * y;
  Serial.println("The result is: " + String(result));
}
=======
const int dataPin  = 4;
const int latchPin = 5;
const int clockPin = 6;
const int digitPins[4] = {8, 9, 10, 11};

// الگوی اعداد 0 تا 9 (بیت‌ها: DP G F E D C B A)
const byte numbers[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

int lastSecond = -1;

void setup() {
  
  pinMode(dataPin, OUTPUT);
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(digitPins[i], OUTPUT);
    digitalWrite(digitPins[i], LOW);
  }
}

void loop() {
  unsigned long totalSeconds = millis() / 1000;
  int minutes = (totalSeconds / 60) % 100;
  int seconds = totalSeconds % 60;

  // چاپ در ترمینال فقط یک بار در هر ثانیه
  if (seconds != lastSecond) {
    lastSecond = seconds;

    // خاموش کردن موقت ارقام موقع چاپ تا چشمک نزند
    for (int i = 0; i < 4; i++) {
      digitalWrite(digitPins[i], LOW);
    }

    if (minutes < 10) Serial.print("0");
    Serial.print(minutes);
    Serial.print(":");
    if (seconds < 10) Serial.print("0");
    Serial.println(seconds);
  }

  // جدا کردن ۴ رقم (MM.SS)
  int digits[4] = {
    minutes / 10,
    minutes % 10,
    seconds / 10,
    seconds % 10
  };

  // نمایش سریع هر ۴ رقم با همان delay(2) ساده
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      digitalWrite(digitPins[j], LOW);
    }

    byte pattern = numbers[digits[i]];
    if (i == 1) {
      pattern |= 0b10000000; // روشن کردن نقطه اعشار بعد از دقیقه
    }

    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, ~pattern); // علامت ~ برای مدل BS (آند مشترک)
    digitalWrite(latchPin, HIGH);

    digitalWrite(digitPins[i], HIGH);
    delay(2);
  }
}
>>>>>>> Stashed changes
