#include <Servo.h>  // Biblioteca do servo

// Define os pinos digitais usados pros servos
#define pinServ4 4
#define pinServ3 2
#define pinServ2 3
#define pinServ1 5

// Define os pinos analógicos usados para os potenciômetros
#define pot4 A3
#define pot3 A2
#define pot2 A1
#define pot1 A0

// Cria objetos do tipo Servo para controlar os motores
Servo serv1, serv2, serv3, serv4;

// Variáveis que armazenam os ângulos finais de cada motor
int motor1, motor2, motor3, motor4;

// Variáveis para controle de tempo de exibição no monitor serial
unsigned long mostradorTimer = 1;
const unsigned long intervaloMostrador = 1000; // 1 segundo

// Função que faz a média das leituras analógicas de um potenciômetro
int mediaLeitura(int pino) {
  long soma = 0;           // Variável para acumular as leituras
  const int nLeituras = 200; // Quantidade de vezes que vamos ler o valor

  // Faz 5 leituras consecutivas do pino analógico
  for (int i = 0; i < nLeituras; i++) {
    soma += analogRead(pino); // Soma os valores lidos
    delay(0); // Espera 5 milissegundos entre cada leitura (ajuda a estabilizar a leitura)
}

  // Retorna a média (soma total dividida pela quantidade de leituras)
  // Isso ajuda a "filtrar" pequenas variações e ruídos no sinal
  return soma / nLeituras;
  }

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600); // Inicia a comunicação serial a 9600 bps

  // Liga (associa) cada servo ao pino correspondente

  serv1.attach(pinServ1);
  serv2.attach(pinServ2);
  serv3.attach(pinServ3);
  serv4.attach(pinServ4);

}
void loop() {
  // put your main code here, to run repeatedly:
  // Lê os valores dos potenciômetros com suavização (média das leituras)

  int leitura1 = mediaLeitura(pot1);
  int leitura2 = mediaLeitura(pot2);
  int leitura3 = mediaLeitura(pot3);
  int leitura4 = mediaLeitura(pot4);


  // Isso ajusta os limites de movimento de cada motor individualmente

  motor1 = map(leitura1, 1019, 370, 80, 160);  // Motor 1 começa em 50 graus
  motor2 = map(leitura2, 518, 1021, 0, 180);   // Motor 2 vai de 0 a 180
  motor3 = map(leitura3, 900, 210, 110, 180); // Motor 3 começa em 110 graus
  motor4 = map(leitura4, 960, 301, 130, 162);  // Motor 4 começa em 80 graus

  // Envia os ângulos calculados para os servos, ajustando a posição da garra

  serv1.write(motor1);
  serv2.write(motor2);
  serv3.write(motor3);
  serv4.write(motor4);

  // A cada segundo (1000ms), mostra as leituras e ângulos no monitor serial
  if ((millis() - mostradorTimer) >= intervaloMostrador) {
    Serial.println("**********************************************");

    Serial.print("Pot1:");
    Serial.print(leitura1);
    Serial.print(" Angulo Motor1:");
    Serial.println(motor1);

    Serial.print("Pot2:");
    Serial.print(leitura2);
    Serial.print(" Angulo Motor2:");
    Serial.println(motor2);    

    Serial.print("Pot3:");
    Serial.print(leitura3);
    Serial.print(" Angulo Motor3:");
    Serial.println(motor3);

    Serial.print("Pot4:");
    Serial.print(leitura4);
    Serial.print(" Angulo Motor4:");
    Serial.println(motor4);

    // Atualiza o tempo da última exibição no serial
    mostradorTimer = millis();
  }

  delay(100); // Espera um pouco antes de repetir tudo

}


