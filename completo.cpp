// Seguidor de línea negra con 2 sensores IR + L298N
// Sensor = 1 cuando está sobre la línea negra

// Sensores
const int SENSOR_IZQ = 3;
const int SENSOR_DER = 4;




// Motor izquierdo (IN1, IN2) y derecho (IN3, IN4)
const int IN1 = 5;
const int IN2 = 6;
const int IN3 = 9;
const int IN4 = 10;

// Ajustes de velocidad (0 a 255)
const int VEL_RECTO  = 150;  // ambas ruedas en línea recta
const int VEL_EXTERIOR = 170; // rueda de afuera al corregir
const int VEL_INTERIOR = 0;   // rueda de adentro al corregir (negativo = reversa)

// Si un motor gira al revés, pon true en lugar de cambiar cables
const bool INVERTIR_IZQ = false;
const bool INVERTIR_DER = false;

void setup() {
  pinMode(SENSOR_IZQ, INPUT);
  pinMode(SENSOR_DER, INPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  delay(2000);  // tiempo para colocar el robot en la pista
}

void loop() {
  bool izq = digitalRead(SENSOR_IZQ);  // 1 = línea negra
  bool der = digitalRead(SENSOR_DER);

  if (!izq && !der) {
    // La línea queda entre los dos sensores: avanzar recto
    motores(VEL_RECTO, VEL_RECTO);
  } else if (izq && !der) {
    // Línea hacia la izquierda: girar a la izquierda
    motores(VEL_INTERIOR, VEL_EXTERIOR);
  } else if (!izq && der) {
    // Línea hacia la derecha: girar a la derecha
    motores(VEL_EXTERIOR, VEL_INTERIOR);
  } else {
    // Ambos en negro (cruce o línea gruesa): seguir recto
    motores(VEL_RECTO, VEL_RECTO);
  }
}

// Velocidad con signo: positivo = adelante, negativo = reversa
void motores(int velIzq, int velDer) {
  if (INVERTIR_IZQ) velIzq = -velIzq;
  if (INVERTIR_DER) velDer = -velDer;
  mover(IN1, IN2, velIzq);
  mover(IN3, IN4, velDer);
}

void mover(int pinA, int pinB, int vel) {
  vel = constrain(vel, -255, 255);
  if (vel >= 0) {
    analogWrite(pinA, vel);
    analogWrite(pinB, 0);
  } else {
    analogWrite(pinA, 0);
    analogWrite(pinB, -vel);
  }
}