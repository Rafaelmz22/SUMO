#include <Arduino.h>
#include <MrtDuino.h>

const int triggerPin = 8;
const int echoPin = 7;

// Motores
MrtMotor motor1;
MrtMotor motor2;
MrtMotor motor3;
MrtMotor motor4;

// Función para leer distancia con el ultrasónico
long readUltrasonicDistance(int triggerPin, int echoPin) {
  pinMode(triggerPin, OUTPUT);
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  return pulseIn(echoPin, HIGH);
}

void setup() {
  Serial.begin(9600);
  // Detener motores al inicio
  motor1.runMotor(1, 0);
  motor2.runMotor(2, 0);
  motor3.runMotor(3, 0);
  motor4.runMotor(4, 0);1
  delay(500);
}

void loop() {
  // Leer distancia
  int distancia = readUltrasonicDistance(triggerPin, echoPin) * 0.034 / 2;
  Serial.print("Distancia detectada: ");
  Serial.print(distancia);
  Serial.println(" cm");

  if (distancia > 0 && distancia < 15) {
    Serial.println("¡Objeto cerca! Avanzando a toda velocidad");

    // Avanzar recto
    motor1.runMotor(1, 1023);
    motor2.runMotor(2, 1023);
    motor3.runMotor(3, 1023);
    motor4.runMotor(4, 1023);
  } else {
    Serial.println("Buscando... girando para escanear");

    // Giro suave para escanear
    motor1.runMotor(1, 500);
    motor2.runMotor(2, -500);
    motor3.runMotor(3, 500);
    motor4.runMotor(4, -500);
  }

  delay(200);
}
