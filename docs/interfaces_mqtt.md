# Interfaces, protocolos e módulos de comunicação

A comunicação do projeto ocorre por meio de Wi-Fi simulado no Wokwi e protocolo MQTT sobre TCP/IP.

## Broker MQTT

Broker utilizado no código:

```text
broker.hivemq.com
porta 1883
```

## Tópico base

```text
mackenzie/horta/10729451
```

## Publicações realizadas pela ESP32

- `mackenzie/horta/10729451/dados`
- `mackenzie/horta/10729451/umidadeSolo`
- `mackenzie/horta/10729451/temperatura`
- `mackenzie/horta/10729451/umidadeAr`
- `mackenzie/horta/10729451/statusIrrigacao`
- `mackenzie/horta/10729451/statusConexao`
- `mackenzie/horta/10729451/ackComando`

## Comandos recebidos pela ESP32

Tópico:

```text
mackenzie/horta/10729451/comandoBomba
```

Payloads aceitos:

- `ON`: liga o atuador.
- `OFF`: desliga o atuador.
- `AUTO`: retorna ao modo automático.
