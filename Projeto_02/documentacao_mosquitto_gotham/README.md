# Documentação do Mosquitto — Projeto 2 (Gotham)

Esta pasta reúne a documentação e as cópias dos arquivos de configuração utilizados
no broker MQTT Mosquitto da simulação com os dois ESP32 (Node A e Node B).

## Estrutura

```text
documentacao_mosquitto_gotham/
├── README.md
└── configuracoes/
    ├── mosquitto.conf
    └── gotham.conf
```

## Ambiente

- Broker: Eclipse Mosquitto
- Versão observada: 2.0.22
- Ambiente de execução: Ubuntu no WSL2
- Porta MQTT: `1883`
- Arquivo principal no ambiente: `/etc/mosquitto/mosquitto.conf`
- Configuração específica do projeto: `/etc/mosquitto/conf.d/gotham.conf`

## Arquivos de configuração

### `configuracoes/mosquitto.conf`

Cópia do arquivo principal `/etc/mosquitto/mosquitto.conf`.

Ele habilita a persistência, define o local de armazenamento dos dados,
direciona os logs para arquivo e inclui os arquivos adicionais da pasta
`/etc/mosquitto/conf.d/`.

### `configuracoes/gotham.conf`

Cópia de `/etc/mosquitto/conf.d/gotham.conf`.

Define o listener MQTT na porta `1883`, associado a todas as interfaces
(`0.0.0.0`), e permite conexões anônimas.

## Observação de segurança

A opção `allow_anonymous true` foi utilizada no ambiente de simulação.
Ela permite conexões sem usuário e senha e não deve ser exposta diretamente
à internet ou utilizada sem avaliação de segurança em uma rede de produção.

## Observação sobre esta pasta

Os arquivos dentro de `configuracoes/` são cópias para documentação e versionamento.
Eles não são aplicados automaticamente ao Mosquitto só por estarem neste repositório.
O arquivo de backup `gothan.conf.save`, encontrado no ambiente, não foi incluído
porque não faz parte da configuração carregada pelo `include_dir`.
