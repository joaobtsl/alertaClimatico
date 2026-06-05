# Sistema de Envio de Mensagens de Alertas e Riscos Ambientais com ESP32

## 1. Introducao

Eventos de tempestade podem causar alagamentos, quedas de energia, danos materiais e riscos diretos a populacao. Em muitas comunidades, a informacao existe em canais oficiais, mas nem sempre chega rapidamente a todos os moradores ou responsaveis por espacos coletivos. Este projeto propoe um prototipo de baixo custo, baseado em ESP32, para monitorar chuva local com sensor RDL e emitir alertas automaticos.

O sistema le dados do sensor de chuva instalado no proprio local, classifica o risco de tempestade e publica o resultado em uma plataforma IoT. Quando o risco passa de um limite definido, o estado de alerta tambem fica ativo no dispositivo e no Ubidots. A solucao tem carater educacional e demonstrativo, servindo como apoio a conscientizacao, nao como substituto para alertas oficiais.

## 2. Problema

O problema tratado e a necessidade de um mecanismo simples para acompanhar sinais locais de chuva forte e notificar responsaveis de forma automatica. A proposta atende cenarios como escolas, associacoes de bairro, pequenos comercios ou ambientes comunitarios que desejam acompanhar condicoes ambientais proximas e ter um alerta local ou remoto.

## 3. Justificativa

O ESP32 foi escolhido por ser uma placa acessivel, com Wi-Fi integrado e boa compatibilidade com plataformas de Internet das Coisas. O Ubidots foi escolhido porque permite receber variaveis de dispositivos, montar dashboards e criar eventos de notificacao. O sensor RDL foi adotado por permitir uma leitura local e simples de chuva, sem depender de consulta a API meteorologica externa.

O PDF da atividade orienta pesquisa sobre sistemas de envio de mensagens de alertas e riscos ambientais e apresenta referencias como CPTEC/INPE e Defesa Civil Alerta. Este prototipo se conecta a esse tema ao propor uma implementacao pratica de monitoramento e comunicacao automatizada.

## 4. Solucoes Existentes

Entre as solucoes relevantes estao os sistemas oficiais de Defesa Civil, alertas meteorologicos nacionais e plataformas de previsao do tempo. A Defesa Civil Alerta busca comunicar a populacao em situacoes de risco. O CPTEC/INPE fornece previsoes e monitoramento meteorologico para o Brasil. Plataformas IoT como Ubidots permitem criar dashboards e eventos a partir de dados enviados por sensores ou dispositivos conectados.

O projeto nao compete com esses servicos. Ele funciona como uma camada demonstrativa e local, usando um sensor de chuva e exibindo o estado de risco em um dispositivo fisico e em um painel IoT.

## 5. Arquitetura Proposta

O fluxo principal e:

1. O ESP32 conecta-se ao Wi-Fi.
2. O firmware le a entrada analogica do sensor RDL.
3. Se configurada, a saida digital do sensor tambem e lida para indicar chuva detectada.
4. A regra de risco avalia `rain_percent`, `rain_detected` e `sensor_ok`.
5. O ESP32 publica as variaveis no Ubidots por MQTT.
6. O Ubidots exibe os dados em dashboard e pode disparar Events.
7. O estado de alerta fica ativo quando o risco e alto.

## 6. Regras de Classificacao

O risco e dividido em quatro niveis:

| Nivel | Nome | Criterio resumido |
| --- | --- | --- |
| 0 | Normal | Sem chuva detectada |
| 1 | Atencao | Chuva detectada ou intensidade moderada |
| 2 | Alerta | Intensidade alta de chuva |
| 3 | Critico | Intensidade critica de chuva |

O campo `storm_alert` recebe `1` quando o nivel e `2` ou `3`. Para evitar oscilacao, se um alerta ja estava ativo, ele permanece ativo enquanto ainda houver algum sinal de risco e so volta para `0` em uma leitura sem risco.

## 7. Materiais e Implementacao

O prototipo utiliza ESP32 DevKit, sensor RDL de chuva, LED de atividade ou heartbeat e botao de leitura forcada. O firmware foi desenvolvido para Arduino IDE e usa a biblioteca PubSubClient. As credenciais de Wi-Fi e Ubidots ficam no arquivo `config.h`, junto com os pinos do sensor e os limites de risco.

As variaveis enviadas ao Ubidots incluem nivel de risco, alerta ativo, leitura analogica bruta, percentual de chuva, chuva detectada, estado do sensor e intensidade do sinal Wi-Fi. No Ubidots, o usuario pode criar um Event para enviar e-mail quando `storm_alert` for igual a `1`.

## 8. Limitacoes

O prototipo depende de energia eletrica, conectividade Wi-Fi e disponibilidade do Ubidots. A leitura do sensor RDL deve ser calibrada conforme o modulo e a instalacao fisica, pois a umidade, inclinacao e exposicao da placa influenciam a leitura. Tambem seria importante incluir caixa de protecao, bateria, watchdog, validacao com fontes oficiais e testes em campo antes de qualquer uso real.

## 9. Possiveis Melhorias

Melhorias futuras incluem sensores de pressao atmosferica e umidade, bateria de emergencia, display OLED, configuracao via portal web, envio de confirmacao de recebimento, historico local e comparacao entre a leitura do sensor e alertas meteorologicos oficiais.

## 10. Conclusao

O projeto demonstra como microcontroladores e plataformas IoT podem apoiar a comunicacao de riscos ambientais. Com poucos componentes e servicos acessiveis, o ESP32 consegue ler um sensor local, classificar risco, registrar dados em nuvem e manter um estado de alerta. A proposta reforca a importancia de sistemas de comunicacao preventiva, ao mesmo tempo em que reconhece que decisoes de seguranca devem seguir canais oficiais.

## Referencias

- Ubidots. Connect an ESP32-DevKitC to Ubidots over MQTT. https://help.ubidots.com/en/articles/748067-connect-an-esp32-devkitc-to-ubidots-over-mqtt
- Ubidots. Events: Email Notifications. https://help.ubidots.com/en/articles/8550592-events-email-notifications
- Defesa Civil Alerta. https://www.gov.br/mdr/pt-br/assuntos/protecao-e-defesa-civil/defesa-civil-alerta
- CPTEC/INPE. https://www.cptec.inpe.br/
