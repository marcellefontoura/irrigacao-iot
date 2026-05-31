#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"

// =======================
// Projeto: Irrigação inteligente simulada no Wokwi
// Plataforma: ESP32
// Comunicação: MQTT via internet TCP/IP
// =======================

// Rede Wi-Fi simulada do Wokwi
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// Broker MQTT público
const char* MQTT_BROKER = "broker.hivemq.com";
const uint16_t MQTT_PORT = 1883;

// Altere o RA, se necessário, para deixar o tópico único
const char* BASE_TOPIC = "mackenzie/horta/10729451";

// Pinos da simulação
const int PINO_UMIDADE_SOLO = 34; // Potenciômetro simulando sensor de umidade do solo
const int PINO_DHT = 15;          // DHT22 simulando temperatura e umidade do ar
const int PINO_RELE = 26;         // Relé simulando estágio de acionamento
const int PINO_LED_BOMBA = 27;    // LED azul simulando bomba d'água

// Limite de acionamento automático da irrigação
const int LIMITE_UMIDADE_SOLO = 40; // abaixo de 40%: solo seco

WiFiClient espClient;
PubSubClient mqttClient(espClient);
DHTesp dhtSensor;

bool modoAutomatico = true;
bool bombaLigada = false;
unsigned long ultimaPublicacao = 0;
const unsigned long INTERVALO_PUBLICACAO = 2000;

String topico(const char* subtopico) {
  return String(BASE_TOPIC) + "/" + subtopico;
}

void publicar(const char* subtopico, const String& mensagem, bool retain = false) {
  if (mqttClient.connected()) {
    mqttClient.publish(topico(subtopico).c_str(), mensagem.c_str(), retain);
  }
}

void controlarBomba(bool ligar, const char* motivo) {
  bombaLigada = ligar;
  digitalWrite(PINO_RELE, ligar ? HIGH : LOW);
  digitalWrite(PINO_LED_BOMBA, ligar ? HIGH : LOW);

  String status = ligar ? "ligada" : "desligada";
  String payload = "{";
  payload += "\"bomba\":\"" + status + "\",";
  payload += "\"motivo\":\"" + String(motivo) + "\",";
  payload += "\"modo\":\"" + String(modoAutomatico ? "automatico" : "manual") + "\",";
  payload += "\"tempoMs\":" + String(millis());
  payload += "}";

  publicar("statusIrrigacao", payload, true);
  Serial.println("Atuador atualizado: " + payload);
}

void tratarMensagemMQTT(char* topic, byte* payload, unsigned int length) {
  String mensagem = "";
  for (unsigned int i = 0; i < length; i++) {
    mensagem += (char)payload[i];
  }
  mensagem.trim();
  mensagem.toUpperCase();

  Serial.print("Comando MQTT recebido em ");
  Serial.print(millis());
  Serial.print(" ms | Tópico: ");
  Serial.print(topic);
  Serial.print(" | Payload: ");
  Serial.println(mensagem);

  if (mensagem == "ON" || mensagem == "LIGAR") {
    modoAutomatico = false;
    controlarBomba(true, "comando_mqtt_on");
  } else if (mensagem == "OFF" || mensagem == "DESLIGAR") {
    modoAutomatico = false;
    controlarBomba(false, "comando_mqtt_off");
  } else if (mensagem == "AUTO") {
    modoAutomatico = true;
    publicar("ackComando", "Modo automático ativado", false);
  } else {
    publicar("ackComando", "Comando invalido. Use ON, OFF ou AUTO.", false);
  }
}

void conectarWiFi() {
  Serial.print("Conectando ao Wi-Fi do Wokwi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println(" conectado!");
  Serial.print("IP simulado: ");
  Serial.println(WiFi.localIP());
}

void conectarMQTT() {
  while (!mqttClient.connected()) {
    String clientId = "esp32-horta-" + String(random(0xffff), HEX);
    Serial.print("Conectando ao broker MQTT como ");
    Serial.println(clientId);

    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("Conectado ao broker MQTT.");
      mqttClient.subscribe(topico("comandoBomba").c_str());
      publicar("statusConexao", "ESP32 simulada conectada ao broker MQTT", true);
    } else {
      Serial.print("Falha MQTT, rc=");
      Serial.print(mqttClient.state());
      Serial.println(". Nova tentativa em 2 segundos.");
      delay(2000);
    }
  }
}

void publicarLeituras() {
  int leituraBrutaSolo = analogRead(PINO_UMIDADE_SOLO);
  int umidadeSolo = map(leituraBrutaSolo, 0, 4095, 0, 100);
  TempAndHumidity dadosDHT = dhtSensor.getTempAndHumidity();

  float temperatura = dadosDHT.temperature;
  float umidadeAr = dadosDHT.humidity;

  if (modoAutomatico) {
    if (umidadeSolo < LIMITE_UMIDADE_SOLO) {
      controlarBomba(true, "solo_seco");
    } else {
      controlarBomba(false, "solo_umido");
    }
  }

  String payload = "{";
  payload += "\"umidadeSolo\":" + String(umidadeSolo) + ",";
  payload += "\"leituraBrutaSolo\":" + String(leituraBrutaSolo) + ",";
  payload += "\"temperatura\":" + String(temperatura, 1) + ",";
  payload += "\"umidadeAr\":" + String(umidadeAr, 1) + ",";
  payload += "\"bomba\":\"" + String(bombaLigada ? "ligada" : "desligada") + "\",";
  payload += "\"modo\":\"" + String(modoAutomatico ? "automatico" : "manual") + "\",";
  payload += "\"tempoMs\":" + String(millis());
  payload += "}";

  publicar("dados", payload, false);
  publicar("umidadeSolo", String(umidadeSolo), false);
  publicar("temperatura", String(temperatura, 1), false);
  publicar("umidadeAr", String(umidadeAr, 1), false);

  Serial.println("Leituras publicadas: " + payload);
}

void setup() {
  Serial.begin(115200);

  pinMode(PINO_UMIDADE_SOLO, INPUT);
  pinMode(PINO_RELE, OUTPUT);
  pinMode(PINO_LED_BOMBA, OUTPUT);
  controlarBomba(false, "inicializacao");

  dhtSensor.setup(PINO_DHT, DHTesp::DHT22);

  conectarWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(tratarMensagemMQTT);
  conectarMQTT();
}

void loop() {
  if (!mqttClient.connected()) {
    conectarMQTT();
  }
  mqttClient.loop();

  if (millis() - ultimaPublicacao >= INTERVALO_PUBLICACAO) {
    ultimaPublicacao = millis();
    publicarLeituras();
  }
}
