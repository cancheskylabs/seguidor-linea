// Prueba de motores: solo hacia adelante
const int IN1 = 5;   // motor izquierdo
const int IN2 = 6;
const int IN3 = 9;   // motor derecho
const int IN4 = 10;

const int VELOCIDAD = 200;  // 0 a 255

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  delay(2000);  // tiempo para soltar el robot antes de que arranque
}

void loop() {
  // Adelante
  analogWrite(IN1, VELOCIDAD);
  analogWrite(IN2, 0);
  analogWrite(IN3, VELOCIDAD);
  analogWrite(IN4, 0);
  delay(3000);

  // Parar
  analogWrite(IN1, 0);
  analogWrite(IN2, 0);
  analogWrite(IN3, 0);
  analogWrite(IN4, 0);
  delay(2000);
}