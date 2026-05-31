# Descrição do hardware utilizado

O projeto foi desenvolvido em ambiente simulado no Wokwi, sem montagem física. A plataforma adotada foi a ESP32 DevKit, escolhida por possuir conectividade Wi-Fi integrada e ser adequada a projetos de Internet das Coisas.

## Componentes simulados

- ESP32 DevKit: responsável pelo processamento, conexão Wi-Fi, comunicação MQTT e controle do atuador.
- Potenciômetro: representa o sensor de umidade do solo. Ao alterar o valor do potenciômetro, simula-se a variação entre solo seco e solo úmido.
- DHT22: representa o sensor de temperatura e umidade relativa do ar.
- Módulo relé: representa o circuito de acionamento da bomba.
- LED azul: representa a mini bomba d'água. LED aceso significa irrigação ligada; LED apagado significa irrigação desligada.

Como o protótipo é simulado, não houve uso de peças impressas em 3D, caixa física, medidas de montagem ou componentes hidráulicos reais.
