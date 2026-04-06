#include <Arduino.h>
#include <Wire.h>
#include <MrtDuino.h>


char readValue=0;
MrtAnalogInput irSensor1(1);
MrtAnalogInput irSensor2(2);
MrtAnalogInput irSensor3(3);
// Declaración de los 4 motores
MrtMotor motor1;
MrtMotor motor2;
MrtMotor motor3;
MrtMotor motor4;

const int triggerPin = 8;
const int echoPin = 7;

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
}

void loop() {

  while((irSensor1.isDigitalSensed(1)) & ((irSensor2.isDigitalSensed(1)) & (irSensor3.isDigitalSensed(1)))){
  const int umbral = 40; // cm
  bool enemigoDetectado = false;

  
    int distancia = readUltrasonicDistance(triggerPin, echoPin) * 0.034 / 2;

    if (distancia > 0 && distancia < umbral) {
      // Atacar - Usar los 4 motores
      Serial.println("¡Enemigo detectado! Atacando...");
      motor1.runMotor(1, 250);  // Motor frontal izquierdo
      motor2.runMotor(2, 250);  // Motor frontal derecho
      motor3.runMotor(3, 250);  // Motor trasero izquierdo
      motor4.runMotor(4, 250);  // Motor trasero derecho
      enemigoDetectado = true;
    } else {
      // Girar 90 grados en su eje - Usar solo 2 motores (los traseros)
      Serial.println("Girando para escanear...");
      motor1.runMotor(1, 800);   // Motor trasero izquierdo adelante
      motor2.runMotor(2, -800);
      motor3.runMotor(3, 800);   // Motor trasero izquierdo adelante
      motor4.runMotor(4, -800);  // Motor trasero derecho atrás
      delay(300);  // Ajusta este tiempo según cuánto tarda en girar 90°
      
      // Detener todos los motores
      motor1.runMotor(1, 0);
      motor2.runMotor(2, 0);
      motor3.runMotor(3, 0);
      motor4.runMotor(4, 0);
      delay(500);
    }
  
  delay(200); 

  }

  if(irSensor1.isDigitalSensed(0)){
        motor1.runMotor(1, 0);
      motor2.runMotor(2, 0); 
        motor3.runMotor(3,0);
        motor4.runMotor(4,0);
        delay(1000*1);
        motor3.runMotor(3,-50);
        motor4.runMotor(4,-50);
        delay(1000*1);
    }
    if(irSensor2.isDigitalSensed(0)){
      motor1.runMotor(1, 0);
      motor2.runMotor(2, 0); 
        motor3.runMotor(3,0);
        motor4.runMotor(4,0);
        delay(1000*1);
        motor3.runMotor(3,-50);
        motor4.runMotor(4,-50);
        delay(1000*1);
    }
    if(irSensor3.isDigitalSensed(0)){
      motor1.runMotor(1, 0);
      motor2.runMotor(2, 0); 
        motor3.runMotor(3,0);
        motor4.runMotor(4,0);
        delay(1000*1);
        motor3.runMotor(3,-50);
        motor4.runMotor(4,-50);
        delay(1000*1);
    }

    if(Serial.available()){
         readValue=Serial.read();
    }
   // Esperar un poco antes de otro ciclo
}
