# posix-sockets-demo


[![C](https://img.shields.io/badge/C-C17-blue.svg)](https://en.wikipedia.org/wiki/C17_(C_standard_revision))
[![Linux](https://img.shields.io/badge/Plataforma-Linux-FCC624.svg)](https://kernel.org/)
[![POSIX](https://img.shields.io/badge/API-POSIX-2ea44f.svg)](https://pubs.opengroup.org/onlinepubs/9699919799/)
[![TCP/UDP](https://img.shields.io/badge/Protocolos-TCP%20%7C%20UDP-orange.svg)](https://en.wikipedia.org/wiki/Internet_protocol_suite)
[![Status](https://img.shields.io/badge/Status-Educacional-important.svg)](#)
[![Build](https://img.shields.io/badge/Build-Makefile-lightgrey.svg)](./Makefile)
[![License](https://img.shields.io/badge/Licen%C3%A7a-MIT-black.svg)](./LICENSE)

O **posix-sockets-demo** é um projeto educacional para estudo de comunicação em rede em **Linux**, usando a API de sockets **POSIX**. O repositório contém duas implementações paralelas:

- uma versão **TCP**, orientada a conexão;
- uma versão **UDP**, orientada a datagramas.

O foco do projeto é **aprendizado**. Por isso, o código foi escrito com comentários explicativos e com uma estrutura simples o suficiente para facilitar leitura, depuração e comparação entre os dois protocolos.

## Objetivo

Este projeto serve para estudar, na prática:

- criação de sockets com `socket()`;
- montagem de endereços com `sockaddr_in`;
- diferenças entre **TCP** e **UDP**;
- uso de chamadas como `bind()`, `listen()`, `accept()`, `connect()`, `send()`, `recv()`, `sendto()` e `recvfrom()`;
- conversões de ordem de bytes com `htons()`, `htonl()` e `ntohs()`;
- conversão de endereços com `inet_pton()` e `inet_ntop()`;
- envio e recepção de mensagens simples no terminal.

## Requisitos

Para compilar em Linux, você precisa de:

- compilador `gcc` ou `clang`;
- `make`;
- suporte à compilação em **C17**;
- opcionalmente, `gdb` para depuração.

## Compilação

Para compilar tudo:

```bash
make all
```

Para compilar apenas TCP:

```bash
make tcp
```

Para compilar apenas UDP:

```bash
make udp
```

Os binários serão gerados na pasta `build/`.

## Como executar

## Fluxo TCP

### 1. Inicie o servidor TCP

```bash
./build/server-tcp
```

O programa pedirá a **porta local** em que ficará escutando.

### 2. Inicie o cliente TCP

```bash
./build/client-tcp
```

Informe:

- o IP do servidor, por exemplo `127.0.0.1`;
- a porta configurada no servidor.

### 3. Envie mensagens

Digite as mensagens no cliente. O servidor exibirá o conteúdo recebido.

Para encerrar, digite:

```text
#sair
```

## Fluxo UDP

### 1. Inicie o servidor UDP

```bash
./build/server-udp
```

Informe a **porta local** que ficará aguardando datagramas.

### 2. Inicie o cliente UDP

```bash
./build/client-udp
```

Informe:

- o IP do servidor UDP;
- a porta configurada no servidor.

### 3. Envie mensagens

Cada mensagem digitada no cliente é enviada como um **datagrama UDP independente**.  
O servidor exibirá:

- o IP de origem;
- a porta de origem;
- o conteúdo recebido.

Para encerrar, digite:

```text
#sair
```

## Depuração

O `Makefile` também possui alvos para abrir os binários no `gdb`:

```bash
make debug-server-tcp
make debug-client-tcp
make debug-server-udp
make debug-client-udp
```

## Diferenças observáveis entre TCP e UDP neste projeto

### TCP

- exige conexão entre cliente e servidor;
- usa `listen()`, `accept()` e `connect()`;
- mantém uma sessão ativa de comunicação;
- é adequado quando a entrega confiável é prioridade.

### UDP

- não estabelece conexão formal;
- usa `sendto()` e `recvfrom()`;
- cada envio é independente;
- é mais simples no fluxo, mas não garante entrega, ordem ou retransmissão.

## Conceitos que vale observar no código

Ao ler os arquivos, vale prestar atenção especialmente nestes pontos:

- por que `sockaddr_in` é usado para preencher endereços IPv4;
- por que as funções da API recebem `struct sockaddr *` ou `const struct sockaddr *`;
- por que portas e endereços precisam de conversão de ordem de bytes;
- por que o UDP usa `recvfrom()` para descobrir quem enviou a mensagem;
- por que o servidor UDP usa `inet_ntop()` para exibir o IP do remetente;
- por que o TCP precisa aceitar conexão antes de receber dados;
- por que a string `#sair` foi transformada em constante nomeada.

## Limitações intencionais

Este projeto é uma **demo educacional**, então algumas simplificações são deliberadas:

- não há tratamento avançado de timeout;
- não há múltiplos clientes simultâneos;
- não há retransmissão ou confirmação no UDP;
- o protocolo de aplicação é apenas texto simples;
- o foco está em clareza didática, não em arquitetura de produção.

## Licença

Este projeto está licenciado sob a licença MIT. Veja o arquivo `LICENSE`.
