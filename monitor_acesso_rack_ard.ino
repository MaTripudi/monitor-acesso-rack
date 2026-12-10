#include <Servo.h>
#include <DHT.h>

// Definição dos pinos
#define PIN_TRIG 9
#define PIN_ECHO 10
#define PIN_DHT 2
#define PIN_SERVO 6
#define LED_VERDE 4
#define LED_VERMELHO 5
#define BUZZER 3

// Configuração do sensor DHT11
#define DHTTYPE DHT11
DHT dht(PIN_DHT, DHTTYPE);

Servo travaServo;

// Parâmetros críticos do sistema
const int DISTANCIA_ALERTA = 15; // em centímetros
const float TEMP_CRITICA = 30.0; // em graus Celsius

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  
  travaServo.attach(PIN_SERVO);
  travaServo.write(0); // Posição inicial: Travado (0 graus)
  
  Serial.println("=== SISTEMA DE MONITORAMENTO INICIADO ===");
}

void loop() {
  // 1. Leitura da Distância (Ultrassônico)
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  
  long duracao = pulseIn(PIN_ECHO, HIGH);
  int distancia = duracao * 0.034 / 2;

  // 2. Leitura de Temperatura (DHT11)
  float temperatura = dht.readTemperature();

  // Exibe telemetria no Monitor Serial (ótimo para mostrar no vídeo!)
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.print(" cm | Temp: ");
  Serial.print(temperatura);
  Serial.println(" °C");

  // 3. Lógica de Decisão (Atuação)
  bool intrusao = (distancia > 0 && distancia < DISTANCIA_ALERTA);
  bool superaquecimento = (!isnan(temperatura) && temperatura >= TEMP_CRITICA);

  if (intrusao || superaquecimento) {
    // ESTADO DE ALERTA
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_VERMELHO, HIGH);
    tone(BUZZER, 1000); // Som de alerta
    travaServo.write(90); // Aciona mecanismo (ex: abre ventilação ou bloqueia)
    
    if (intrusao) Serial.println("[ALERTA] Aproximacao nao autorizada detectada!");
    if (superaquecimento) Serial.println("[CRITICO] Temperatura acima do limite!");
    
  } else {
    // ESTADO NORMAL (OPERAÇÃO SEGURA)
    digitalWrite(LED_VERDE, HIGH);
    digitalWrite(LED_VERMELHO, LOW);
    noTone(BUZZER);
    travaServo.write(0); // Retorna à posição padrão
  }

  delay(300); // Pequena pausa para estabilidade
}