#include <Servo.h>

int trigPin = 3;
int echoPin = 2;
const float soundSpeed = 0.0343; // velocidad del sonido en cm/us
Servo miServo;
const int servoPin = 4;

bool plumillaAbierta = false;      // estado actual de la plumilla
unsigned long tiempoApertura = 0;  // cuándo se abrió la plumilla

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);

  miServo.attach(servoPin);
  miServo.write(175); // plumilla cerrada
}

long medirDistancia() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  return duration * soundSpeed / 2; // distancia en cm
}

void loop() {

  long distance = medirDistancia();

  Serial.print("Distancia: ");
  Serial.print(distance);
  Serial.println(" cm");

  // --- Lógica de apertura ---
  if (!plumillaAbierta && distance > 0 && distance <= 10) {
    Serial.println("Abriendo plumilla");
    miServo.write(95);
    plumillaAbierta = true;
    tiempoApertura = millis();  // guardar el momento de apertura
  }

  // --- Lógica de cierre después de 10 segundos ---
  if (plumillaAbierta) {

    // si ya pasó el tiempo de mantener abierta
    if (millis() - tiempoApertura >= 5000) {

      // solo cerrar si ya NO hay objeto cerca
      if (distance > 10 || distance == 0) {
        Serial.println("Cerrando plumilla");
        miServo.write(175);
        plumillaAbierta = false;
      } else {
        Serial.println("Objeto aún presente, manteniendo abierta");
      }
    }
  }

  delay(200);
}
