# EscolaAberta# 🌱 ESP32 Agro — Monitor de Umidade do Solo

Sistema de monitoramento de umidade do solo desenvolvido com **ESP32**, utilizando um sensor de umidade e um **LED RGB** para indicar visualmente o estado do solo.

O projeto também disponibiliza um **painel web**, hospedado diretamente no ESP32, que permite visualizar a umidade atual, o estado do solo e o histórico de momentos em que o solo ficou seco.

---

## 📌 Sobre o Projeto

O **ESP32 Agro** foi desenvolvido para auxiliar no monitoramento de condições do solo em projetos de agricultura, jardinagem e automação.

O sistema realiza leituras periódicas do sensor de umidade e classifica o solo em três estados:

| Umidade     | Estado           | LED      |
| ----------- | ---------------- | -------- |
| Até 30%     | 🔴 SECO          | Vermelho |
| 31% a 79%   | 🟢 ADEQUADO      | Verde    |
| 80% ou mais | 🔵 MUITO MOLHADO | Azul     |

Quando o solo entra no estado **SECO**, o sistema registra o evento no histórico.

---

## ⚙️ Funcionamento

O ESP32 realiza uma leitura do sensor a cada **2 segundos**.

O valor analógico recebido pelo sensor é convertido para uma porcentagem de umidade utilizando os valores definidos durante a calibração:

```cpp
const int VALOR_SECO = 2500;
const int VALOR_MOLHADO = 1100;
```

A conversão é feita através da função:

```cpp
umidadePorcentagem = map(
  valorBruto,
  VALOR_SECO,
  VALOR_MOLHADO,
  0,
  100
);
```

O resultado é limitado entre **0% e 100%**.

---

## 🔴🟢🔵 LED RGB

O LED RGB funciona como indicador visual do estado do solo.

### 🔴 Solo seco

Quando a umidade é igual ou inferior a 30%:

```cpp
setCorLed(255, 0, 0);
```

O LED fica **vermelho**.

### 🟢 Solo adequado

Quando a umidade está entre 31% e 79%:

```cpp
setCorLed(0, 255, 0);
```

O LED fica **verde**.

### 🔵 Solo muito molhado

Quando a umidade é igual ou superior a 80%:

```cpp
setCorLed(0, 0, 255);
```

O LED fica **azul**.

---

## 📊 Painel Web

O ESP32 cria um servidor web utilizando a biblioteca `WebServer`.

Após conectar ao Wi-Fi, o endereço IP do ESP32 é exibido no Monitor Serial:

```text
Conectado! IP: 192.168.x.x
```

Digite esse endereço no navegador de um dispositivo conectado à mesma rede Wi-Fi.

O painel apresenta:

* 💧 Porcentagem atual de umidade
* 🌱 Estado atual do solo
* 📊 Barra visual de umidade
* ⚠️ Histórico de eventos de solo seco

A página é atualizada automaticamente a cada **5 segundos**.

---

## 🔗 API

O projeto também possui uma rota que retorna os dados atuais em formato JSON:

```text
/status
```

Exemplo de resposta:

```json
{
  "umidade": 45,
  "estado": "ADEQUADO",
  "eventos": 2
}
```

Essa API pode ser utilizada posteriormente por outros sistemas, aplicativos ou dashboards.

---

## 🧰 Componentes

* ESP32
* Sensor de umidade do solo
* LED RGB
* Resistores para o LED RGB
* Jumpers
* Protoboard
* Cabo USB

---

## 🔌 Ligações

### Sensor de Umidade

O pino analógico do sensor deve ser conectado ao:

```text
ESP32 GPIO 34
```

No código:

```cpp
#define SENSOR_PIN 34
```

### LED RGB

| Cor         | GPIO |
| ----------- | ---: |
| 🔴 Vermelho |   25 |
| 🟢 Verde    |   26 |
| 🔵 Azul     |   27 |

Definidos no código:

```cpp
#define LED_R_PIN 25
#define LED_G_PIN 26
#define LED_B_PIN 27
```

> ⚠️ Caso esteja utilizando um LED RGB de **ânodo comum**, é necessário inverter os valores das cores. O código já possui suporte para essa configuração.

---

## 📚 Bibliotecas

O projeto utiliza as seguintes bibliotecas:

```cpp
#include <WiFi.h>
#include <WebServer.h>
```

Essas bibliotecas são utilizadas para:

* Conectar o ESP32 à rede Wi-Fi;
* Criar o servidor HTTP;
* Disponibilizar o painel web;
* Disponibilizar a API `/status`.

---

## 🚀 Como executar

### 1. Clone o repositório

```bash
git clone https://github.com/SEU-USUARIO/esp32-agro.git
```

### 2. Abra o projeto

Abra o arquivo:

```text
esp32-agro.ino
```

utilizando a **Arduino IDE**.

### 3. Configure o Wi-Fi

Altere estas linhas:

```cpp
const char* ssid = "esp32agro";
const char* password = "senha1234";
```

Coloque o nome e a senha da sua rede Wi-Fi.

### 4. Selecione a placa

Na Arduino IDE:

```text
Ferramentas
→ Placa
→ ESP32
```

Selecione o modelo correspondente ao seu ESP32.

### 5. Faça o upload

Conecte o ESP32 ao computador através do cabo USB e envie o código.

### 6. Abra o Monitor Serial

Utilize:

```text
115200 baud
```

Você verá algo parecido com:

```text
Conectando ao Wi-Fi...
Conectado! IP: 192.168.1.100
Servidor web iniciado.

Valor bruto: 1850 | Umidade: 59% | Estado: ADEQUADO
```

### 7. Acesse o painel

Digite o IP mostrado pelo ESP32 no navegador:

```text
http://192.168.1.100
```

O endereço será diferente dependendo da sua rede.

---

## 📈 Histórico de Solo Seco

O sistema registra automaticamente os momentos em que o solo passa para o estado **SECO**.

O histórico possui capacidade para:

```cpp
const int MAX_EVENTOS = 30;
```

Ou seja, são armazenados até **30 eventos**.

Quando o limite é atingido, os eventos mais antigos são removidos para dar espaço aos novos.

O sistema também evita registrar o mesmo evento repetidamente enquanto o solo continua seco.

---

## 🧪 Calibração do Sensor

Os valores utilizados atualmente são:

```cpp
const int VALOR_SECO = 2500;
const int VALOR_MOLHADO = 1100;
```

Esses valores podem variar dependendo do sensor utilizado.

Para obter uma calibração mais precisa:

1. Coloque o sensor em uma condição considerada seca;
2. Observe o valor no Monitor Serial;
3. Anote o valor;
4. Coloque o sensor em solo bem úmido;
5. Observe novamente o valor;
6. Atualize `VALOR_SECO` e `VALOR_MOLHADO`.

---

## 📁 Estrutura do Projeto

```text
esp32-agro/
│
├── esp32-agro.ino
└── README.md
```

---

## 🔮 Possíveis Melhorias

Algumas funcionalidades que podem ser adicionadas futuramente:

* [ ] Envio de notificações quando o solo estiver seco
* [ ] Controle automático de uma bomba de água
* [ ] Gráfico histórico de umidade
* [ ] Armazenamento dos dados em banco de dados
* [ ] Integração com Firebase
* [ ] Aplicativo para celular
* [ ] Sensor de temperatura e umidade do ambiente
* [ ] Relatórios de umidade
* [ ] Controle remoto da irrigação
* [ ] Relógio de tempo real (RTC)
* [ ] Armazenamento dos eventos mesmo após desligar o ESP32

---

## 🎯 Objetivo

O objetivo do projeto é desenvolver uma solução simples e acessível para **monitoramento de umidade do solo**, utilizando IoT e automação para facilitar o acompanhamento das condições de uma plantação ou ambiente de cultivo.

---

## 👨‍💻 Tecnologias Utilizadas

* **C++**
* **Arduino IDE**
* **ESP32**
* **Wi-Fi**
* **HTML**
* **CSS**
* **JSON**
* **WebServer**
* **Sensor de Umidade do Solo**
* **LED RGB**

---

## 📄 Licença

Este projeto pode ser utilizado para fins educacionais e de estudo.

---

⭐ **Se este projeto foi útil para você, considere deixar uma estrela no repositório!**
