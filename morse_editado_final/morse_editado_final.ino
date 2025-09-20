// Importando biblioteca
#include <HCSR04.h>

// Definindo os pinos do sensor ultrassônico
byte trigPin = 9;   // Pino Trig do HC-SR04
byte echoPin = 10;  // Pino Echo do HC-SR04

// Definindo o pino do LED
const int ledPin = 7;

// Constantes para calibração
const int DISTANCIA_LIMITE = 20; // Distância em cm. Se a mão estiver mais perto que isso, detecta.
const int TEMPO_PISCADA = 100;     // Duração da piscada rápida (em ms)

void setup() {
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600); // Inicia comunicação serial para depuração
  HCSR04.begin(trigPin, echoPin); // Inicia o sensor ultrassônico
}

void loop() {
  double* distanciaCm = HCSR04.measureDistanceCm(); // Mede a distância e guarda na variavel

  // Imprime a distância no Monitor Serial (para depuração)
  Serial.print("Distancia: ");
  Serial.print(distanciaCm[0]);
  Serial.println(" cm");

  // --- Lógica de detecção e controle do LED ---
  if (distanciaCm[0] < DISTANCIA_LIMITE && distanciaCm[0] > 1) { // Se a mão estiver mais próximo da distância limite E a distância for maior que 1
    delay(500);
    double* distanciaCm = HCSR04.measureDistanceCm(); // Para o código por 500 milisegundos e mede novamente
    if (distanciaCm[0] < DISTANCIA_LIMITE) { // Se a mão ainda estiver próxima
        while (distanciaCm[0] < DISTANCIA_LIMITE) { // Enquanto ela estiver próxima
          digitalWrite(ledPin, HIGH);
          double* distanciaCm = HCSR04.measureDistanceCm(); // Mede constantemente, atualizando a variavel
        }
        digitalWrite(ledPin, LOW);
    }
    else { // Se a mão não estiver mais próxima
      digitalWrite(ledPin, HIGH);
      delay(TEMPO_PISCADA);
      digitalWrite(ledPin, LOW);
    }
  }
}