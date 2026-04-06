#include <Arduino.h>
#include <Wire.h>
#include <MrtDuino.h>

// ----- CONFIGURACIÓN DE UMBRAL PARA LECTURA DE SENSORES -----
int umbral = 590;

// ----- VARIABLES DE ZONAS -----
double Centro = 0;
double Izquierda = 0;
double Derecha = 0;
char readValue = 0;

// ----- SENSORES INFRARROJOS (PUERTOS MRT) -----
MrtAnalogInput irSensor1(1);  // Sensor extremo izquierdo
MrtAnalogInput irSensor2(2);  // Sensor izquierdo
MrtAnalogInput irSensor3(3);  // Sensor central
MrtAnalogInput irSensor4(4);  // Sensor derecho
MrtAnalogInput irSensor5(5);  // Sensor extremo derecho

// ----- SALIDAS LEDS -----
MrtDigitalOutput led9(9);
MrtDigitalOutput led10(10);
MrtDigitalOutput led11(11);

// ----- MOTORES -----
MrtMotor motor1;
MrtMotor motor2;

void setup() {
  Serial.begin(5200);

  Centro = 0;
  Izquierda = 0;
  Derecha = 0;
}

void loop() {
  // ----- LECTURA ANALÓGICA DE LOS 5 SENSORES (usar si deseas ver valores en consola) -----
  int l1 = analogRead(A3) > umbral; // IR1
  int l2 = analogRead(A1) > umbral; // IR2
  int l3 = analogRead(A2) > umbral; // IR3
  int l4 = analogRead(A9) > umbral; // IR4
  int l5 = analogRead(A0) > umbral; // IR5

  Serial.print("Ex_Izq: "); Serial.print(l1);
  Serial.print("   Izq: "); Serial.print(l2);
  Serial.print("  Centro: "); Serial.print(l3);
  Serial.print("  Der: "); Serial.print(l4);
  Serial.print("  Ex_Der: "); Serial.println(l5);

  // ----- MOVIMIENTO RECTO -----
  if (irSensor2.isDigitalSensed(1) && irSensor3.isDigitalSensed(1)) {
    motor1.runMotor(1, 90);
    motor2.runMotor(2, 90);
  }

  // ----- CORREGIR HACIA LA IZQUIERDA -----
  if (irSensor2.isDigitalSensed(0) && irSensor3.isDigitalSensed(1)) {
    motor1.runMotor(1, -250);
    motor2.runMotor(2, 200);
  }

  // ----- CORREGIR HACIA LA DERECHA -----
  if (irSensor2.isDigitalSensed(1) && irSensor3.isDigitalSensed(0)) {
    motor1.runMotor(1, 200);
    motor2.runMotor(2, -250);
  }

  // ----- ZONA IZQUIERDA DETECTADA -----
  if (irSensor1.isDigitalSensed(0) && irSensor2.isDigitalSensed(0) &&
      irSensor3.isDigitalSensed(1) && irSensor4.isDigitalSensed(1)) {

    led9.runSensor(1);
    Izquierda += 1;
    motor1.runMotor(1, 40);
    motor2.runMotor(2, 40);
    delay(200);
    led9.runSensor(0);
  }

  // ----- ZONA DERECHA DETECTADA -----
  if (irSensor2.isDigitalSensed(1) && irSensor3.isDigitalSensed(0) &&
      irSensor4.isDigitalSensed(0) && irSensor5.isDigitalSensed(0)) {

    led10.runSensor(1);
    Derecha += 1;
    motor1.runMotor(1, 40);
    motor2.runMotor(2, 40);
    delay(200);
    led10.runSensor(0);
  }

  // ----- ZONA CENTRAL DETECTADA -----
  if (irSensor1.isDigitalSensed(0) && irSensor2.isDigitalSensed(0) &&
      irSensor3.isDigitalSensed(0) && irSensor4.isDigitalSensed(0)) {

    led11.runSensor(1);
    Centro += 1;
    motor1.runMotor(1, 40);
    motor2.runMotor(2, 10);  // antes era motor10
    delay(200);
    led11.runSensor(0);
  }

  // ----- RUTINA ESPECIAL ZONA IZQUIERDA -----
  if (Izquierda == 1) {
    while (!irSensor3.isDigitalSensed(0)) {
      motor1.runMotor(1, -110);
      motor2.runMotor(2, 110);
      delay(150);
    }
    Izquierda += 1;
  }

  // ----- RUTINA ESPECIAL ZONA CENTRAL -----
  if (Centro == 1) {
    motor1.runMotor(1, -80);
    motor2.runMotor(2, -80);
    delay(400);

    while (!(irSensor1.isDigitalSensed(0) && irSensor2.isDigitalSensed(0) &&
             irSensor3.isDigitalSensed(0) && irSensor4.isDigitalSensed(0))) {
      motor1.runMotor(1, -80);
      motor2.runMotor(2, -80);
    }

    motor1.runMotor(1, 40);
    motor2.runMotor(2, 40);
    delay(400);

    while (!irSensor2.isDigitalSensed(0)) {
      motor1.runMotor(1, 110);
      motor2.runMotor(2, -110);
    }
    Centro += 1;
  }

  // ----- ESCUCHA DE SERIAL SI SE NECESITA -----
  if (Serial.available()) {
    readValue = Serial.read();
  }
}
