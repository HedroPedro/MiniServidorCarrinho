# 🚗 Mini Servidor Carrinho


Um projeto completo para controlar um carrinho robótico através de comandos HTTP, combinando a potência do ESP32 com a flexibilidade de um servidor Node.js.

---

## 📋 Índice

- [Sobre o Projeto](#-sobre-o-projeto)
- [Funcionalidades](#-funcionalidades)
- [Arquitetura](#-arquitetura)
- [Pré-requisitos](#-pré-requisitos)
- [Instalação](#-instalação)
- [Configuração](#-configuração)
- [Como Usar](#-como-usar)

---

## 🎯 Sobre o Projeto

O **Mini Servidor Carrinho** é um sistema de controle remoto que permite comandar um carrinho robótico através da rede WiFi.

## ✨ Funcionalidades

- ✅ Controle remoto via requisições HTTP
- ✅ Conexão WiFi estável com ESP32
- ✅ Comandos de movimento (frente, trás, esquerda, direita)
- ✅ Servidor Node.js 

---

## 🏗️ Arquitetura

O sistema é dividido em dois componentes principais:

```
┌─────────────────┐          HTTP/WiFi          ┌──────────────┐
│  Servidor Node  │ ◄─────────────────────────► │    ESP32     │
│                 │    Comandos (GET/POST)      │   Carrinho   │
└─────────────────┘                             └──────────────┘
        │                                              │
        │                                              ▼
        ▼                                      ┌───────────────┐
   [Cliente Web/App]                           │ Driver Motor  │
                                               │   (H-Bridge)  │
                                               └───────────────┘
                                                      │
                                                      ▼
                                               [Motores DC]
```

### Componentes:

1. **🖥️ Servidor Node.js**: Gerencia requisições e envia comandos para o carrinho
2. **📡 ESP32**: Recebe comandos WiFi e controla os motores através de GPIOs
4. **🔋 Motores DC**: Executam os movimentos do carrinho

---

## 📦 Pré-requisitos

### Software

- [Node.js](https://nodejs.org/) v10 ou superior
- [Arduino IDE](https://www.arduino.cc/en/software)
- Biblioteca ESP32 para Arduino IDE ([instalação](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html))

## 🚀 Instalação

### 1️⃣ Clone o repositório

```bash
git clone https://github.com/HedroPedro/MiniServidorCarrinho.git
cd MiniServidorCarrinho
```

### 2️⃣ Instale as dependências do servidor

```bash
npm install
```

---

## ⚙️ Configuração

### 🔧 Configurando o ESP32

1. Abra o arquivo `car/Car.ino` no Arduino IDE

2. **Configure sua rede WiFi:**
   ```cpp
    #define WIFI_SSID    "SUA_REDE_WIFI"
    #define WIFI_PSSWD   "SUA_SENHA_WIFI"
    #define WS_SERVER    "IP_DO_SERVIDOR_NODEJS"  ```

3. **Ajuste os pinos dos motores** conforme seu hardware:
   ```cpp

    #define LEFT_M0 SEU_PINO_AQUI
    #define LEFT_M1 SEU_PINO_AQUI
    #define RIGHT_M0 SEU_PINO_AQUI
    #define RIGHT_M1 SEU_PINO_AQUI
   ```

4. **Compile e faça upload** para o ESP32

5. **Abra o Monitor Serial** (115200 baud)

### 🖥️ Configurando o Servidor

1. Edite o arquivo `index.js` se necessário

2. Inicie o servidor:
   ```bash
   node index.js
   ```

---

## 🎮 Como Usar

### Iniciando o Sistema

1. **Ligue o carrinho** (ESP32 alimentado)
2. **Aguarde a conexão WiFi** (LED integrado pode indicar)
3. **Inicie o servidor Node.js**:
   ```bash
   node index.js
   ```
4. **Envie comandos** Envie comandos usando as teclas W, A, S, D para controlar o carrinho

## 📁 Estrutura do Projeto

```
MiniServidorCarrinho/
│
├── 📂 car/
│   └── 📄 Car.ino              # Firmware principal do ESP32
│
├── 📄 index.js                 # Servidor Node.js
├── 📄 package.json             # Dependências npm
├── 📄 .gitignore              # Arquivos ignorados pelo Git
└── 📄 README.md               # Este arquivo
```

---

### Exemplo de Envio

```json
{
  "cmd": "forward"
}
```

---
