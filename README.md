# ESP32 Alerta Automatico de Tempestade

Projeto academico de atividade extensionista para monitorar escurecimento local com um LDR, enviar dados ao Ubidots e manter um estado de alerta quando o risco for alto.

O ESP32 le um LDR simples de duas pernas por entrada analogica. A luminosidade local e usada como sinal climatico indireto: muita luz indica condicao normal, enquanto queda forte de luminosidade pode indicar nuvens densas, tempestade se aproximando ou outro escurecimento ambiental relevante.

> Uso demonstrativo e educacional. Este projeto nao substitui alertas oficiais da Defesa Civil, INMET, CPTEC/INPE ou autoridades locais.

## Estrutura

- `firmware/esp32-alerta-tempestade/`: sketch Arduino para ESP32.
- `firmware/esp32-alerta-tempestade/config.h`: configuracao de Wi-Fi, Ubidots, LDR e pinos.
- `firmware/esp32-alerta-tempestade/RiskLogic.h`: regras de classificacao do risco de tempestade.
- `tests/risk_logic_test.cpp`: testes locais da regra de risco.
- `docs/relatorio-academico.md`: texto base para entrega academica.

## Materiais

- ESP32 DevKit ou placa compativel.
- LDR simples de duas pernas.
- Resistor de 10k ohms para divisor de tensao.
- LED de atividade ou heartbeat.
- Botao push-button para leitura forcada.
- Jumpers e protoboard.
- Conta Ubidots.

## Ligacoes Sugeridas

| Componente | Pino ESP32 | Observacao |
| --- | --- | --- |
| LDR | GPIO 34 | Ponto central do divisor de tensao |
| Resistor 10k | GND | Entre GPIO34 e GND |
| LED/heartbeat | GPIO 2 | Pode usar o LED embutido |
| Botao de leitura forcada | GPIO 14 | Liga o pino ao GND; usa `INPUT_PULLUP` |

Ligacao do sensor:

```text
3V3 -> LDR -> GPIO34 -> resistor 10k -> GND
```

Com essa ligacao, mais luz tende a gerar leitura analogica maior no GPIO34, e mais escuridao tende a gerar leitura menor.

## Configuracao do Firmware

1. Abra `firmware/esp32-alerta-tempestade/config.h`.
2. Preencha:
   - `WIFI_SSID`
   - `WIFI_PASSWORD`
   - `UBIDOTS_TOKEN`
3. Ajuste, se necessario:
   - `LDR_ANALOG_PIN`
   - `LDR_RAW_DARK`
   - `LDR_RAW_BRIGHT`
   - limites `ATTENTION_DARKNESS_PERCENT`, `ALERT_DARKNESS_PERCENT` e `CRITICAL_DARKNESS_PERCENT`

A calibracao padrao considera leitura analogica baixa como escuro e leitura alta como claro:

```cpp
static const int LDR_RAW_DARK = 0;
static const int LDR_RAW_BRIGHT = 4095;
```

Se a sua montagem ou calibracao tiver comportamento inverso, inverta esses dois valores.

## Bibliotecas Arduino

Instale pela Arduino IDE:

- ESP32 board package da Espressif.
- `PubSubClient` por Nick O Leary.

As bibliotecas `WiFi` e `WiFiClient` fazem parte do suporte ESP32 para Arduino.

## Como Executar

1. Abra o arquivo `firmware/esp32-alerta-tempestade/esp32-alerta-tempestade.ino` na Arduino IDE.
2. Selecione a placa ESP32 em `Tools > Board`.
3. Selecione a porta serial correta.
4. Compile e envie o sketch.
5. Abra o Serial Monitor em `115200`.

O dispositivo deve mostrar:

- conexao Wi-Fi;
- leitura analogica do LDR;
- luminosidade e percentual de escuridao;
- nivel de risco calculado;
- publicacao MQTT no Ubidots.

## Variaveis Publicadas no Ubidots

O dispositivo usa o label definido por `DEVICE_LABEL`, por padrao `esp32-alerta-tempestade`.

| Variavel | Tipo | Descricao |
| --- | --- | --- |
| `storm_alert` | 0 ou 1 | Indica alerta ativo |
| `storm_risk` | 0 a 3 | 0 normal, 1 atencao, 2 alerta, 3 critico |
| `light_raw` | numero | Leitura analogica bruta do LDR |
| `light_percent` | numero | Luminosidade calculada, de 0 a 100 |
| `darkness_percent` | numero | Escuridao calculada, de 0 a 100 |
| `darkness_detected` | 0 ou 1 | Indica escurecimento acima do limite configurado |
| `sensor_ok` | 0 ou 1 | Resultado basico da leitura analogica do sensor |
| `wifi_rssi` | numero | Intensidade do sinal Wi-Fi em dBm |

## Configuracao no Ubidots

1. Crie uma conta ou acesse o Ubidots.
2. Copie seu token de API e cole em `UBIDOTS_TOKEN`.
3. Envie o firmware ao ESP32.
4. Verifique se o dispositivo `esp32-alerta-tempestade` aparece em `Data > Devices`.
5. Crie um Event:
   - Condicao: `storm_alert` igual a `1`.
   - Acao: enviar e-mail.
   - Mensagem sugerida:

```text
Alerta de tempestade em {{device.name}}.
Nivel de risco: {{last_value}}.
Verifique o dashboard e acompanhe canais oficiais da Defesa Civil.
```

Telegram e SMS tambem podem ser configurados no Ubidots conforme o plano da conta e os recursos habilitados.

## Criterio de Risco

O firmware usa o percentual de escuridao calculado a partir do LDR.

- `0 - normal`: muita luz ou nenhum escurecimento relevante.
- `1 - atencao`: pouca luz ou escurecimento moderado.
- `2 - alerta`: ambiente escuro.
- `3 - critico`: ambiente muito escuro.

O alerta local e o `storm_alert` entram em modo ativo quando `storm_risk >= 2`. Para evitar oscilacao, se um alerta ja estava ativo ele so desliga depois de uma leitura sem risco (`storm_risk == 0`).

## Testes Locais

Os testes da regra de risco podem ser executados em um computador com compilador C++:

```bash
g++ -std=c++17 tests/risk_logic_test.cpp -o /tmp/risk_logic_test
/tmp/risk_logic_test
```

Esses testes nao dependem do ESP32 e validam os principais cenarios: muita luz, escurecimento, escuro, muito escuro, falha de sensor e histerese do alerta.

## Referencias

- Ubidots ESP32 MQTT: https://help.ubidots.com/en/articles/748067-connect-an-esp32-devkitc-to-ubidots-over-mqtt
- Ubidots Events por e-mail: https://help.ubidots.com/en/articles/8550592-events-email-notifications
- Defesa Civil Alerta: https://www.gov.br/mdr/pt-br/assuntos/protecao-e-defesa-civil/defesa-civil-alerta
- CPTEC/INPE: https://www.cptec.inpe.br/
