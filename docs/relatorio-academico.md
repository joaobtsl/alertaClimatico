# Sistema de Envio de Mensagens de Alertas e Riscos Ambientais com ESP32

## 1. Introducao

Eventos de tempestade podem causar alagamentos, quedas de energia, danos materiais e riscos diretos a populacao. Em muitas comunidades, a informacao existe em canais oficiais, mas nem sempre chega rapidamente a todos os moradores ou responsaveis por espacos coletivos. Este projeto propoe um prototipo de baixo custo, baseado em ESP32, para monitorar escurecimento local com LDR e emitir alertas automaticos.

O sistema le a luminosidade local por um sensor LDR instalado no proprio ambiente, classifica o risco de tempestade a partir do percentual de escuridao e publica o resultado em uma plataforma IoT. O LDR nao detecta chuva diretamente; ele funciona como um sinal climatico indireto, pois nuvens densas e tempestades podem reduzir rapidamente a luminosidade. A solucao tem carater educacional e demonstrativo, servindo como apoio a conscientizacao, nao como substituto para alertas oficiais.

## 2. Problema

O problema tratado e a necessidade de um mecanismo simples para acompanhar sinais ambientais locais e notificar responsaveis de forma automatica. A proposta atende cenarios como escolas, associacoes de bairro, pequenos comercios ou ambientes comunitarios que desejam acompanhar escurecimento repentino como possivel indicio de mudanca climatica.

## 3. Justificativa

O ESP32 foi escolhido por ser uma placa acessivel, com Wi-Fi integrado e boa compatibilidade com plataformas de Internet das Coisas. O Ubidots foi escolhido porque permite receber variaveis de dispositivos, montar dashboards e criar eventos de notificacao. O LDR foi adotado por ser um sensor simples, barato e suficiente para demonstrar a coleta de luminosidade local por entrada analogica, sem depender de consulta a API meteorologica externa.

O PDF da atividade orienta pesquisa sobre sistemas de envio de mensagens de alertas e riscos ambientais e apresenta referencias como CPTEC/INPE e Defesa Civil Alerta. Este prototipo se conecta a esse tema ao propor uma implementacao pratica de monitoramento e comunicacao automatizada.

## 4. Solucoes Existentes

Entre as solucoes relevantes estao os sistemas oficiais de Defesa Civil, alertas meteorologicos nacionais e plataformas de previsao do tempo. A Defesa Civil Alerta busca comunicar a populacao em situacoes de risco. O CPTEC/INPE fornece previsoes e monitoramento meteorologico para o Brasil. Plataformas IoT como Ubidots permitem criar dashboards e eventos a partir de dados enviados por sensores ou dispositivos conectados.

O projeto nao compete com esses servicos. Ele funciona como uma camada demonstrativa e local, usando um sensor de luminosidade e exibindo o estado de risco em um dispositivo fisico e em um painel IoT.

## 5. Arquitetura Proposta

O fluxo principal e:

1. O ESP32 conecta-se ao Wi-Fi.
2. O firmware le a entrada analogica do LDR no GPIO34.
3. A leitura bruta e convertida em `light_percent` e `darkness_percent`.
4. A regra de risco avalia `darkness_percent`, `darkness_detected` e `sensor_ok`.
5. O ESP32 publica as variaveis no Ubidots por MQTT.
6. O Ubidots exibe os dados em dashboard e pode disparar Events.
7. O estado de alerta fica ativo quando o risco e alto.

A ligacao usada para o LDR e um divisor de tensao simples:

```text
3V3 -> LDR -> GPIO34 -> resistor 10k -> GND
```

## 6. Regras de Classificacao

O risco e dividido em quatro niveis:

| Nivel | Nome | Criterio resumido |
| --- | --- | --- |
| 0 | Normal | Muita luz ou nenhum escurecimento relevante |
| 1 | Atencao | Pouca luz ou escurecimento moderado |
| 2 | Alerta | Ambiente escuro |
| 3 | Critico | Ambiente muito escuro |

O campo `storm_alert` recebe `1` quando o nivel e `2` ou `3`. Para evitar oscilacao, se um alerta ja estava ativo, ele permanece ativo enquanto ainda houver algum sinal de risco e so volta para `0` em uma leitura sem risco.

## 7. Materiais e Implementacao

O prototipo utiliza ESP32 DevKit, LDR simples de duas pernas, resistor de 10k ohms, LED de atividade ou heartbeat e botao de leitura forcada. O firmware foi desenvolvido para Arduino IDE e usa a biblioteca PubSubClient. As credenciais de Wi-Fi e Ubidots ficam no arquivo `config.h`, junto com o pino do LDR e os limites de risco.

As variaveis enviadas ao Ubidots incluem nivel de risco, alerta ativo, leitura analogica bruta, percentual de luminosidade, percentual de escuridao, escurecimento detectado, estado do sensor e intensidade do sinal Wi-Fi. No Ubidots, o usuario pode criar um Event para enviar e-mail quando `storm_alert` for igual a `1`.

## 8. Limitacoes

O prototipo depende de energia eletrica, conectividade Wi-Fi e disponibilidade do Ubidots. A leitura do LDR deve ser calibrada conforme o componente, a posicao fisica, a iluminacao artificial e a exposicao ao ambiente. Como o LDR mede luminosidade, ele nao confirma chuva ou tempestade sozinho; a interpretacao deve ser tratada como indicio indireto e demonstrativo. Tambem seria importante incluir caixa de protecao, bateria, watchdog, validacao com fontes oficiais e testes em campo antes de qualquer uso real.

## 9. Possiveis Melhorias

Melhorias futuras incluem sensores de chuva, pressao atmosferica e umidade, bateria de emergencia, display OLED, configuracao via portal web, envio de confirmacao de recebimento, historico local e comparacao entre a leitura do LDR e alertas meteorologicos oficiais.

## 10. Conclusao

O projeto demonstra como microcontroladores e plataformas IoT podem apoiar a comunicacao de riscos ambientais. Com poucos componentes e servicos acessiveis, o ESP32 consegue ler luminosidade local, classificar risco por escurecimento, registrar dados em nuvem e manter um estado de alerta. A proposta reforca a importancia de sistemas de comunicacao preventiva, ao mesmo tempo em que reconhece que decisoes de seguranca devem seguir canais oficiais.

## Referencias

- Ubidots. Connect an ESP32-DevKitC to Ubidots over MQTT. https://help.ubidots.com/en/articles/748067-connect-an-esp32-devkitc-to-ubidots-over-mqtt
- Ubidots. Events: Email Notifications. https://help.ubidots.com/en/articles/8550592-events-email-notifications
- Defesa Civil Alerta. https://www.gov.br/mdr/pt-br/assuntos/protecao-e-defesa-civil/defesa-civil-alerta
- CPTEC/INPE. https://www.cptec.inpe.br/
