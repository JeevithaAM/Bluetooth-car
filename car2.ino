#include <SoftwareSerial.h>

// Bluetooth module pins (HC-05/06)
SoftwareSerial BT(10, 11); // TX, RX

// Motor driver pins
int ENA = 5;   // Left motor speed (PWM)
int ENB = 6;   // Right motor speed (PWM)
int IN1 = 7;   // Left motor forward
int IN2 = 8;   // Left motor backward
int IN3 = 9;   // Right motor forward
int IN4 = 4;   // Right motor backward

// Variables
char command;   
int Speed = 180;   // Default motor speed

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

 stopCar();

}

void loop() {
  if (BT.available()) {
    command = BT.read();
    Serial.print("Command: ");
    Serial.println(command);

    handleCommand(command);
  }

}

// ---------------------- Handle Command ----------------------
void handleCommand(char cmd) {
Serial.print("Command:");
Serial.println(cmd);

  switch (cmd) {
    case 'F': // Forward
     
        forward();
        break;

    case 'B': // Backward
      backward();
      break;

    case 'L': // Left
      left();
      break;

    case 'R': // Right
      right();
      break;

    case 'S': // Stop
      stopCar();
     
      break;

    // Speed control (slider)
    case '0': Speed = 100; break;
    case '1': Speed = 140; break;
    case '2': Speed = 153; break;
    case '3': Speed = 165; break;
    case '4': Speed = 178; break;
    case '5': Speed = 191; break;
    case '6': Speed = 204; break;
    case '7': Speed = 216; break;
    case '8': Speed = 229; break;
    case '9': Speed = 242; break;
    case 'q': Speed = 255; break;
  }
}

// ---------------------- Motor Functions ----------------------
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
}

void left() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
}

void right() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
