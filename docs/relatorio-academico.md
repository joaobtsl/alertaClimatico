# Sistema de Envio de Mensagens de Alertas e Riscos Ambientais com ESP32

## 1. Introducao

Eventos de tempestade podem causar alagamentos, quedas de energia, danos materiais e riscos diretos a populacao. Em muitas comunidades, a informacao existe em canais oficiais, mas nem sempre chega rapidamente a todos os moradores ou responsaveis por espacos coletivos. Este projeto propoe um prototipo de baixo custo, baseado em ESP32, para monitorar previsoes meteorologicas de uma regiao e emitir alertas automaticos.

O sistema consulta dados climaticos pela internet, classifica o risco de tempestade e publica o resultado em uma plataforma IoT. Quando o risco passa de um limite definido, o dispositivo tambem aciona aviso local com LED e buzzer. A solucao tem carater educacional e demonstrativo, servindo como apoio a conscientizacao, nao como substituto para alertas oficiais.

## 2. Problema

O problema tratado e a necessidade de um mecanismo simples para acompanhar risco de tempestade em uma regiao especifica e notificar responsaveis de forma automatica. A proposta atende cenarios como escolas, associacoes de bairro, pequenos comercios ou ambientes comunitarios que desejam acompanhar condicoes climaticas e ter um alerta visual/sonoro local.

## 3. Justificativa

O ESP32 foi escolhido por ser uma placa acessivel, com Wi-Fi integrado e boa compatibilidade com plataformas de Internet das Coisas. O Ubidots foi escolhido porque permite receber variaveis de dispositivos, montar dashboards e criar eventos de notificacao. A API Open-Meteo foi adotada por disponibilizar previsoes em JSON por coordenadas, sem exigir chave de API para uso nao comercial.

O PDF da atividade orienta pesquisa sobre sistemas de envio de mensagens de alertas e riscos ambientais e apresenta referencias como CPTEC/INPE e Defesa Civil Alerta. Este prototipo se conecta a esse tema ao propor uma implementacao pratica de monitoramento e comunicacao automatizada.

## 4. Solucoes Existentes

Entre as solucoes relevantes estao os sistemas oficiais de Defesa Civil, alertas meteorologicos nacionais e plataformas de previsao do tempo. A Defesa Civil Alerta busca comunicar a populacao em situacoes de risco. O CPTEC/INPE fornece previsoes e monitoramento meteorologico para o Brasil. Plataformas IoT como Ubidots permitem criar dashboards e eventos a partir de dados enviados por sensores ou dispositivos conectados.

O projeto nao compete com esses servicos. Ele funciona como uma camada demonstrativa e local, usando previsao publica e exibindo o estado de risco em um dispositivo fisico e em um painel IoT.

## 5. Arquitetura Proposta

O fluxo principal e:

1. O ESP32 conecta-se ao Wi-Fi.
2. O firmware consulta a API Open-Meteo usando latitude e longitude configuradas.
3. O JSON retornado e interpretado pelo ESP32.
4. A regra de risco avalia codigos meteorologicos, precipitacao, probabilidade de chuva e rajadas de vento.
5. O ESP32 publica as variaveis no Ubidots por MQTT.
6. O Ubidots exibe os dados em dashboard e pode disparar Events.
7. O ESP32 aciona LED e buzzer quando ha alerta.

## 6. Regras de Classificacao

O risco e dividido em quatro niveis:

| Nivel | Nome | Criterio resumido |
| --- | --- | --- |
| 0 | Normal | Sem chuva, rajadas ou codigos de tempestade relevantes |
| 1 | Atencao | Chuva moderada, probabilidade alta ou rajadas moderadas |
| 2 | Alerta | Trovoada, chuva intensa ou rajadas fortes |
| 3 | Critico | Trovoada forte, granizo ou rajadas criticas |

O campo `storm_alert` recebe `1` quando o nivel e `2` ou `3`. Para evitar oscilacao, se um alerta ja estava ativo, ele permanece ativo enquanto ainda houver algum sinal de risco e so volta para `0` em uma leitura sem risco.

## 7. Materiais e Implementacao

O prototipo utiliza ESP32 DevKit, LED, resistor, buzzer ativo e botao. O firmware foi desenvolvido para Arduino IDE e usa as bibliotecas ArduinoJson e PubSubClient. As credenciais de Wi-Fi e Ubidots ficam no arquivo `config.h`, junto com a regiao monitorada e os limites de risco.

As variaveis enviadas ao Ubidots incluem nivel de risco, alerta ativo, codigo meteorologico, precipitacao prevista, rajada de vento, estado da API e intensidade do sinal Wi-Fi. No Ubidots, o usuario pode criar um Event para enviar e-mail quando `storm_alert` for igual a `1`.

## 8. Limitacoes

O prototipo depende de internet, energia eletrica, disponibilidade da API meteorologica e conectividade com o Ubidots. A previsao por API nao garante deteccao imediata de eventos muito localizados. O uso de `WiFiClientSecure.setInsecure()` simplifica o teste academico, mas em uma versao de producao seria recomendavel validar certificados TLS corretamente. Tambem seria importante incluir caixa de protecao, bateria, watchdog, sensores locais e validacao com fontes oficiais.

## 9. Possiveis Melhorias

Melhorias futuras incluem integracao com sensores de chuva, pressao atmosferica e umidade, bateria de emergencia, display OLED, geocodificacao por nome da cidade, configuracao via portal web, envio de confirmacao de recebimento e comparacao entre multiplas fontes meteorologicas.

## 10. Conclusao

O projeto demonstra como microcontroladores e plataformas IoT podem apoiar a comunicacao de riscos ambientais. Com poucos componentes e servicos acessiveis, o ESP32 consegue consultar previsoes, classificar risco, registrar dados em nuvem e emitir alerta local. A proposta reforca a importancia de sistemas de comunicacao preventiva, ao mesmo tempo em que reconhece que decisoes de seguranca devem seguir canais oficiais.

## Referencias

- Open-Meteo. Free Weather API. https://open-meteo.com/
- Ubidots. Connect an ESP32-DevKitC to Ubidots over MQTT. https://help.ubidots.com/en/articles/748067-connect-an-esp32-devkitc-to-ubidots-over-mqtt
- Ubidots. Events: Email Notifications. https://help.ubidots.com/en/articles/8550592-events-email-notifications
- Defesa Civil Alerta. https://www.gov.br/mdr/pt-br/assuntos/protecao-e-defesa-civil/defesa-civil-alerta
- CPTEC/INPE. https://www.cptec.inpe.br/
