# Medições de tempo de resposta

As medições foram realizadas com o protótipo em execução no Wokwi e o cliente MQTT/HiveMQ conectado ao tópico do projeto.

## Tempo entre comando MQTT e ação do atuador

Foi medido o intervalo entre o envio dos comandos `ON` e `OFF` no tópico `mackenzie/horta/10729451/comandoBomba` e a mudança visual do LED azul, que representa a bomba d'água.

| Medição | Comando enviado | Tempo observado (s) |
|---|---|---:|
| 1 | ON | 0,66 |
| 2 | OFF | 0,78 |
| 3 | ON | 0,73 |
| 4 | OFF | 0,81 |
| **Média** | - | **0,75** |

## Tempo entre alteração do sensor e recebimento na plataforma MQTT

Foi medido o intervalo entre a alteração do potenciômetro, usado para simular a umidade do solo, e o recebimento da nova mensagem no cliente MQTT.

| Medição | Alteração simulada | Tempo observado (s) |
|---|---|---:|
| 1 | Umidade do solo simulada | 5,49 |
| 2 | Umidade do solo simulada | 5,99 |
| 3 | Umidade do solo simulada | 4,60 |
| 4 | Umidade do solo simulada | 4,08 |
| **Média** | - | **5,04** |

## Gráfico

O gráfico comparativo está disponível em `images/06_grafico_tempos_resposta.png`.
