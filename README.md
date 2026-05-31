# Sistema inteligente de irrigação com IoT para hortas urbanas comunitárias

Este repositório contém a documentação e o código-fonte do protótipo simulado no Wokwi para um sistema inteligente de irrigação com Internet das Coisas (IoT). O projeto utiliza uma ESP32 simulada, sensores virtuais, atuador representado por LED/relé e comunicação com a internet via protocolo MQTT.

## 1. Funcionamento geral

O sistema simula uma horta urbana comunitária monitorada por IoT. A ESP32 lê periodicamente os dados de um potenciômetro, utilizado para representar o sensor de umidade do solo, e de um sensor DHT22, utilizado para representar temperatura e umidade relativa do ar.

Quando a umidade do solo simulada fica abaixo do limite definido no código, o sistema interpreta que o solo está seco e aciona o atuador de irrigação. Como se trata de uma simulação online, a bomba d'água é representada por um LED azul e por um módulo relé. Quando o LED está aceso, considera-se que a irrigação foi acionada.

Além do modo automático, o sistema permite controle por MQTT. O usuário pode publicar comandos em um tópico específico para ligar, desligar ou retornar a bomba ao modo automático.

## 2. Como reproduzir a simulação

1. Acesse o Wokwi.
2. Crie um novo projeto com ESP32.
3. Copie o conteúdo dos arquivos `sketch.ino`, `diagram.json` e `libraries.txt` deste repositório para os respectivos arquivos do projeto no Wokwi.
4. Execute a simulação.
5. Abra o monitor serial para acompanhar a conexão Wi-Fi, a conexão MQTT, as leituras dos sensores e o acionamento do atuador.
6. Abra um cliente MQTT web, como o HiveMQ WebSocket Client.
7. Assine o tópico:

```text
mackenzie/horta/10729451/#
```

8. Altere o potenciômetro no Wokwi para simular solo seco ou solo úmido.
9. Verifique as mensagens chegando no cliente MQTT.
10. Publique comandos no tópico de controle para testar o acionamento remoto da bomba.

## 3. Hardware simulado

| Elemento | Representação na simulação | Função |
|---|---|---|
| ESP32 | ESP32 DevKit no Wokwi | Unidade central de processamento, leitura dos sensores, controle do atuador e comunicação MQTT |
| Sensor de umidade do solo | Potenciômetro | Simular a variação de umidade do substrato |
| Sensor de temperatura e umidade do ar | DHT22 | Simular a leitura das condições ambientais |
| Módulo relé | Relay Module | Representar o estágio de acionamento elétrico da irrigação |
| Bomba d'água | LED azul | Representar visualmente o acionamento da irrigação |
| Broker MQTT | broker.hivemq.com | Intermediar a troca de mensagens entre ESP32 e cliente MQTT |

## 4. Tópicos MQTT

| Tópico | Direção | Descrição |
|---|---|---|
| `mackenzie/horta/10729451/dados` | ESP32 → Broker | Publica um JSON com umidade do solo, temperatura, umidade do ar, estado da bomba e modo de operação |
| `mackenzie/horta/10729451/umidadeSolo` | ESP32 → Broker | Publica apenas o percentual de umidade do solo |
| `mackenzie/horta/10729451/temperatura` | ESP32 → Broker | Publica a temperatura lida no DHT22 |
| `mackenzie/horta/10729451/umidadeAr` | ESP32 → Broker | Publica a umidade relativa do ar |
| `mackenzie/horta/10729451/statusIrrigacao` | ESP32 → Broker | Publica o status do atuador de irrigação |
| `mackenzie/horta/10729451/statusConexao` | ESP32 → Broker | Publica o status de conexão da ESP32 simulada |
| `mackenzie/horta/10729451/comandoBomba` | Cliente MQTT → ESP32 | Recebe comandos remotos para ligar, desligar ou ativar o modo automático |
| `mackenzie/horta/10729451/ackComando` | ESP32 → Broker | Retorna confirmação ou erro de comando recebido |

## 5. Comandos MQTT

Publique no tópico:

```text
mackenzie/horta/10729451/comandoBomba
```

Com os seguintes payloads:

```text
ON
OFF
AUTO
```

- `ON`: liga a bomba em modo manual.
- `OFF`: desliga a bomba em modo manual.
- `AUTO`: retorna ao modo automático, no qual a bomba é acionada conforme a umidade do solo.

## 6. Software desenvolvido

O código foi desenvolvido em Arduino/C++ para a ESP32. As principais bibliotecas utilizadas são:

- `WiFi.h`: conexão da ESP32 simulada à rede Wi-Fi do Wokwi.
- `PubSubClient.h`: comunicação MQTT.
- `DHTesp.h`: leitura do sensor DHT22 no ambiente ESP32.

O software executa as seguintes etapas:

1. Inicializa os pinos dos sensores e do atuador.
2. Conecta a ESP32 à rede Wi-Fi simulada do Wokwi.
3. Conecta ao broker MQTT público.
4. Assina o tópico de comando da bomba.
5. Lê os sensores periodicamente.
6. Publica os dados nos tópicos MQTT.
7. Aciona ou desliga o atuador conforme a umidade simulada do solo ou conforme comando recebido por MQTT.

## 7. Comunicação e protocolo

O projeto utiliza comunicação via internet por TCP/IP e protocolo MQTT. O MQTT segue o modelo publish/subscribe, no qual a ESP32 publica dados em tópicos e o cliente MQTT assina esses tópicos para receber as mensagens. Para controle remoto, o cliente publica mensagens no tópico de comando e a ESP32, inscrita nesse tópico, recebe o comando e atualiza o estado do atuador.

## 8. Medições de tempo de resposta

As medições devem ser feitas durante a simulação e registradas no relatório final:

- Tempo entre o envio de comando MQTT e o acionamento visual do atuador.
- Tempo entre a alteração do sensor no Wokwi e o recebimento da mensagem no cliente MQTT.

Recomenda-se realizar quatro medições para o sensor e quatro medições para o atuador, calcular a média e gerar gráficos para inserir na seção de Resultados.

## 9. Estrutura do repositório

```text
.
├── sketch.ino
├── diagram.json
├── libraries.txt
├── README.md
├── docs/
│   ├── hardware.md
│   ├── interfaces_mqtt.md
│   └── medicoes.md
└── images/
    └── inserir-capturas-aqui.txt
```

## 8. Medições realizadas

Foram realizadas quatro medições para o atuador e quatro medições para o sensor de umidade do solo simulado.

| Tipo | Média obtida |
|---|---:|
| Atuador LED/Bomba | 0,75 s |
| Sensor de umidade do solo | 5,04 s |

Os detalhes das medições estão em `docs/medicoes.md`.

## 9. Imagens dos resultados

As capturas de tela utilizadas na documentação estão na pasta `images/`. Elas mostram a montagem no Wokwi, o LED ligado/desligado, a comunicação MQTT pelo HiveMQ e o gráfico com os tempos de resposta.
