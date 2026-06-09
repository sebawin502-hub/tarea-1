#include <Servo.h>

// Definición de Pines
const int potPin = A0;
const int botonPin = 2;
const int servoPin = 9;
const int ledExito = 4;
const int ledError = 5;

Servo miServo;

// Variables para Debouncing por software
int estadoBotonActual;
int estadoBotonAnterior = HIGH; // HIGH porque usamos INPUT_PULLUP
unsigned long ultimoTiempoRebote = 0;
unsigned long retardoRebote = 50; // 50 milisegundos para ignorar el rebote

// Variables de Lógica del Sistema
const int umbralMin = 500; // Clave mínima
const int umbralMax = 720; // Clave máxima

void setup() {
  Serial.begin(9600);
  
  // Configuración de pines
  pinMode(botonPin, INPUT_PULLUP);
  pinMode(ledExito, OUTPUT);
  pinMode(ledError, OUTPUT);
  
  miServo.attach(servoPin);
  miServo.write(0); // Posición inicial (cerradura bloqueada)
}

void loop() {
  int lecturaBoton = digitalRead(botonPin);

  // Inicio de lógica de Debouncing
  if (lecturaBoton != estadoBotonAnterior) {
    ultimoTiempoRebote = millis();
  }

  if ((millis() - ultimoTiempoRebote) > retardoRebote) {
    if (lecturaBoton != estadoBotonActual) {
      estadoBotonActual = lecturaBoton;

      // Si se presiona el botón (pasa a LOW por el PULLUP)
      if (estadoBotonActual == LOW) {
        verificarClave();
      }
    }
  }
  estadoBotonAnterior = lecturaBoton;
}

// Función que evalúa la condición de umbral
void verificarClave() {
  int valorPot = analogRead(potPin);
  Serial.print("Intentando abrir con valor: ");
  Serial.println(valorPot);

  if (valorPot >= umbralMin && valorPot <= umbralMax) {
    abrirCaja();
  } else {
    errorCaja();
  }
}

// Funciones de control de actuadores
void abrirCaja() {
  Serial.println("¡Acceso Concedido!");
  miServo.write(90); // Gira el servo (Abre pestillo)
  digitalWrite(ledExito, HIGH);
  digitalWrite(ledError, LOW);
  
  delay(3000); // Mantiene abierto 3 segundos
  
  miServo.write(0); // Cierra automáticamente
  digitalWrite(ledExito, LOW);
  Serial.println("Caja cerrada.");
}

void errorCaja() {
  Serial.println("Error: Clave incorrecta.");
  digitalWrite(ledError, HIGH);
  digitalWrite(ledExito, LOW);
  
  delay(1000); // Muestra error por 1 segundo
  
  digitalWrite(ledError, LOW);
}