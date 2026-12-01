#include <Arduino.h>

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
int getIntFromUser(const char* message) {
  Serial.print(message);
  while (Serial.available() == 0) {
    // Wait for user input
  }
  String input = Serial.readStringUntil('\n');
  input.trim();
  Serial.println(input);
  return input.toInt();
}

float getFloatFromUser(const char* message) {
  Serial.print(message);
  while (Serial.available() == 0) {
    // Wait for user input
  }
  String input = Serial.readStringUntil('\n');
  input.trim();
  Serial.println(input);
  return input.toFloat();
}

float add(float x, float y) {
  return x + y;
}

float multiply(float x, float y) {
  return x * y;
}