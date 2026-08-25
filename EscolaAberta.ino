#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// =====================================================
// CONFIGURAÇÃO DOS SENSORES
// =====================================================

// Sensor de umidade do solo
#define SENSOR_PIN 34

// DHT11
#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);


// =====================================================
// CALIBRAÇÃO DO SENSOR DE SOLO
// =====================================================

const int VALOR_SECO = 2500;
const int VALOR_MOLHADO = 1100;

const int LIMITE_SECO = 30;
const int LIMITE_MUITO_MOLHADO = 80;


// =====================================================
// CONFIGURAÇÃO DO WI-FI
// =====================================================

const char* ssid = "esp32agro";
const char* password = "senha1234";

WebServer server(80);


// =====================================================
// VARIÁVEIS
// =====================================================

int umidadePorcentagem = 0;
int valorBrutoSolo = 0;

float temperatura = 0;
float umidadeAr = 0;

String estadoSolo = "";

bool soloEstavaSeco = false;


// =====================================================
// HISTÓRICO DE EVENTOS SECOS
// =====================================================

const int MAX_EVENTOS = 30;

String eventosSecos[MAX_EVENTOS];
int quantidadeEventos = 0;


// =====================================================
// HISTÓRICO DAS LEITURAS
// =====================================================

const int MAX_LEITURAS = 30;

float historicoTemperatura[MAX_LEITURAS];
float historicoUmidadeAr[MAX_LEITURAS];
float historicoUmidadeSolo[MAX_LEITURAS];

String historicoHorario[MAX_LEITURAS];

int quantidadeLeituras = 0;


// =====================================================
// REGISTRA EVENTO DE SOLO SECO
// =====================================================

void registrarEventoSeco() {

  String horario = String(millis() / 1000);

  if (quantidadeEventos >= MAX_EVENTOS) {

    for (int i = 0; i < MAX_EVENTOS - 1; i++) {
      eventosSecos[i] = eventosSecos[i + 1];
    }

    quantidadeEventos = MAX_EVENTOS - 1;
  }

  eventosSecos[quantidadeEventos] = horario;

  quantidadeEventos++;

  Serial.println(">>> ALERTA: SOLO FICOU SECO <<<");
}


// =====================================================
// SALVA LEITURA NO HISTÓRICO
// =====================================================

void salvarHistorico() {

  if (quantidadeLeituras >= MAX_LEITURAS) {

    for (int i = 0; i < MAX_LEITURAS - 1; i++) {

      historicoTemperatura[i] = historicoTemperatura[i + 1];
      historicoUmidadeAr[i] = historicoUmidadeAr[i + 1];
      historicoUmidadeSolo[i] = historicoUmidadeSolo[i + 1];
      historicoHorario[i] = historicoHorario[i + 1];
    }

    quantidadeLeituras = MAX_LEITURAS - 1;
  }

  historicoTemperatura[quantidadeLeituras] = temperatura;
  historicoUmidadeAr[quantidadeLeituras] = umidadeAr;
  historicoUmidadeSolo[quantidadeLeituras] = umidadePorcentagem;

  historicoHorario[quantidadeLeituras] =
      String(millis() / 1000) + "s";

  quantidadeLeituras++;
}


// =====================================================
// LEITURA DOS SENSORES
// =====================================================

void lerSensor() {

  // -----------------------------
  // SENSOR DO SOLO
  // -----------------------------

  valorBrutoSolo = analogRead(SENSOR_PIN);

  umidadePorcentagem = map(
    valorBrutoSolo,
    VALOR_SECO,
    VALOR_MOLHADO,
    0,
    100
  );

  umidadePorcentagem = constrain(
    umidadePorcentagem,
    0,
    100
  );


  // -----------------------------
  // DHT11
  // -----------------------------

  float novaTemperatura = dht.readTemperature();
  float novaUmidadeAr = dht.readHumidity();

  // Verifica se a leitura do DHT11 foi válida
  if (!isnan(novaTemperatura) && !isnan(novaUmidadeAr)) {

    temperatura = novaTemperatura;
    umidadeAr = novaUmidadeAr;

  } else {

    Serial.println("Erro ao ler o DHT11!");
  }


  // -----------------------------
  // ESTADO DO SOLO
  // -----------------------------

  if (umidadePorcentagem <= LIMITE_SECO) {

    estadoSolo = "SECO";

    if (!soloEstavaSeco) {

      registrarEventoSeco();

      soloEstavaSeco = true;
    }

  }

  else if (umidadePorcentagem >= LIMITE_MUITO_MOLHADO) {

    estadoSolo = "MUITO MOLHADO";

    soloEstavaSeco = false;
  }

  else {

    estadoSolo = "ADEQUADO";

    soloEstavaSeco = false;
  }


  // Salva no histórico
  salvarHistorico();


  // -----------------------------
  // MONITOR SERIAL
  // -----------------------------

  Serial.println("--------------------------------");

  Serial.print("Solo bruto: ");
  Serial.println(valorBrutoSolo);

  Serial.print("Umidade do solo: ");
  Serial.print(umidadePorcentagem);
  Serial.println("%");

  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.println(" C");

  Serial.print("Umidade do ar: ");
  Serial.print(umidadeAr);
  Serial.println("%");

  Serial.print("Estado do solo: ");
  Serial.println(estadoSolo);

  Serial.println("--------------------------------");
}


// =====================================================
// HTML DO DASHBOARD
// =====================================================

const char HTML[] PROGMEM = R"rawliteral(

<!DOCTYPE html>

<html lang="pt-BR">

<head>

<meta charset="UTF-8">

<meta name="viewport"
      content="width=device-width, initial-scale=1.0">

<title>Dashboard de Sensores - GreenDay</title>

<style>

body {
    margin: 0;
    padding: 0;
    font-family: 'Segoe UI', Arial, sans-serif;
    background: linear-gradient(135deg, #0f2027, #203a43, #2c5364);
    min-height: 100vh;
    color: #eaf6ef;
}

.container {
    max-width: 1100px;
    margin: auto;
    padding: 24px 16px 60px;
}

header {
    text-align: center;
    margin-bottom: 28px;
}

header h1 {
    color: #a8f0c6;
}

header p {
    color: #bcd;
}

.cards {
    display: flex;
    flex-wrap: wrap;
    gap: 16px;
    justify-content: center;
    margin-bottom: 32px;
}

.card {
    flex: 1;
    min-width: 220px;
    background: rgba(255,255,255,0.06);
    border: 1px solid rgba(255,255,255,0.12);
    border-radius: 16px;
    padding: 20px;
    text-align: center;
    box-shadow: 0 4px 16px rgba(0,0,0,0.25);
}

.icon {
    font-size: 34px;
}

.label {
    font-size: 13px;
    color: #9fd;
    text-transform: uppercase;
    letter-spacing: 1px;
    margin-top: 4px;
}

.value {
    font-size: 36px;
    font-weight: 700;
    margin-top: 6px;
}

.sensor {
    font-size: 12px;
    color: #8fa;
    margin-top: 4px;
}

.box {
    background: rgba(255,255,255,0.06);
    border: 1px solid rgba(255,255,255,0.12);
    border-radius: 16px;
    padding: 20px;
    margin-bottom: 32px;
    box-shadow: 0 4px 16px rgba(0,0,0,0.25);
}

h2 {
    margin-top: 0;
    color: #a8f0c6;
    font-size: 18px;
}

#statusBox {
    text-align: center;
    padding: 12px;
    border-radius: 12px;
    margin-bottom: 32px;
    font-weight: 600;
    background: rgba(255,255,255,0.06);
}

table {
    width: 100%;
    border-collapse: collapse;
}

th, td {
    padding: 10px;
    text-align: left;
    border-bottom: 1px solid rgba(255,255,255,0.08);
}

th {
    background: rgba(255,255,255,0.08);
}

pre {
    background: #0b1215;
    color: #9dffb0;
    padding: 16px;
    border-radius: 10px;
    overflow-x: auto;
}

canvas {
    width: 100%;
    height: 300px;
}

</style>

</head>


<body>

<div class="container">

<header>

<h1>
🌱 GreenDay — Dashboard de Sensores
</h1>

<p>
Monitoramento em tempo real:
DHT11 + Sensor de Umidade do Solo
</p>

</header>


<!-- =========================================
     CARDS
========================================= -->

<div class="cards">


<div class="card">

<div class="icon">🌡️</div>

<div class="label">
Temperatura do Ar
</div>

<div
id="valTemp"
class="value"
style="color:#ffb199">
--°C
</div>

<div class="sensor">
Sensor: DHT11
</div>

</div>


<div class="card">

<div class="icon">💧</div>

<div class="label">
Umidade do Ar
</div>

<div
id="valUmidAr"
class="value"
style="color:#7ec8ff">
--%
</div>

<div class="sensor">
Sensor: DHT11
</div>

</div>


<div class="card">

<div class="icon">🌾</div>

<div class="label">
Umidade do Solo
</div>

<div
id="valUmidSolo"
class="value"
style="color:#c7ff7e">
--%
</div>

<div class="sensor">
Sensor de umidade do solo
</div>

</div>


</div>


<!-- =========================================
     STATUS
========================================= -->

<div id="statusBox">

Status:
<span id="statusTexto">
Carregando...
</span>

</div>


<!-- =========================================
     GRÁFICO
========================================= -->

<div class="box">

<h2>
📈 Histórico das últimas leituras
</h2>

<canvas id="grafico"></canvas>

</div>


<!-- =========================================
     TABELA
========================================= -->

<div class="box">

<h2>
📋 Tabela de Leituras
</h2>

<div style="overflow-x:auto">

<table>

<thead>

<tr>

<th>Horário</th>

<th>Temp. Ar</th>

<th>Umid. Ar</th>

<th>Umid. Solo</th>

<th>Estado</th>

</tr>

</thead>

<tbody id="tabelaCorpo">

</tbody>

</table>

</div>

</div>


<!-- =========================================
     JSON
========================================= -->

<div class="box">

<h2>
🧾 Valores Brutos JSON
</h2>

<pre id="jsonBruto">
Carregando...
</pre>

</div>


<p style="text-align:center;font-size:12px;color:#789">

ESP32 GreenDay — atualização a cada 3 segundos

</p>


</div>


<script>


// =====================================================
// HISTÓRICO
// =====================================================

const MAX_PONTOS = 12;

let historico = [];


// =====================================================
// DESENHA GRÁFICO
// =====================================================

function desenharGrafico() {

    const canvas = document.getElementById("grafico");

    const ctx = canvas.getContext("2d");

    canvas.width = canvas.clientWidth;
    canvas.height = 300;

    ctx.clearRect(
        0,
        0,
        canvas.width,
        canvas.height
    );


    if (historico.length < 2) {
        return;
    }


    const largura = canvas.width;
    const altura = canvas.height;

    const margem = 40;


    // Linha horizontal

    ctx.strokeStyle = "rgba(255,255,255,0.15)";

    ctx.beginPath();

    ctx.moveTo(
        margem,
        altura - margem
    );

    ctx.lineTo(
        largura,
        altura - margem
    );

    ctx.stroke();


    // Função para desenhar uma linha

    function desenharLinha(
        propriedade,
        texto
    ) {

        ctx.beginPath();

        ctx.strokeStyle =
            propriedade === "temperatura"
            ? "#ffb199"
            : propriedade === "umidadeAr"
            ? "#7ec8ff"
            : "#c7ff7e";

        ctx.lineWidth = 2;


        historico.forEach(
            (item, index) => {

                const x =
                    margem +
                    (
                        index /
                        (historico.length - 1)
                    ) *
                    (largura - margem);


                const valor =
                    item[propriedade];


                const y =
                    altura -
                    margem -
                    (
                        valor / 100
                    ) *
                    (
                        altura -
                        2 * margem
                    );


                if (index === 0) {

                    ctx.moveTo(x, y);

                } else {

                    ctx.lineTo(x, y);

                }

            }
        );


        ctx.stroke();

    }


    desenharLinha(
        "temperatura",
        "Temperatura"
    );


    desenharLinha(
        "umidadeAr",
        "Umidade do ar"
    );


    desenharLinha(
        "umidadeSolo",
        "Umidade do solo"
    );


    // Legenda

    ctx.font = "12px Arial";

    ctx.fillStyle = "#ffb199";

    ctx.fillText(
        "Temperatura",
        50,
        20
    );


    ctx.fillStyle = "#7ec8ff";

    ctx.fillText(
        "Umidade Ar",
        150,
        20
    );


    ctx.fillStyle = "#c7ff7e";

    ctx.fillText(
        "Umidade Solo",
        240,
        20
    );

}


// =====================================================
// ATUALIZA DASHBOARD
// =====================================================

async function atualizarDashboard() {

    try {

        const resposta =
            await fetch("/api/dados");

        const leitura =
            await resposta.json();


        // -----------------------------
        // CARDS
        // -----------------------------

        document.getElementById(
            "valTemp"
        ).textContent =
            leitura.temperatura.toFixed(1)
            + "°C";


        document.getElementById(
            "valUmidAr"
        ).textContent =
            leitura.umidadeAr.toFixed(1)
            + "%";


        document.getElementById(
            "valUmidSolo"
        ).textContent =
            leitura.umidadeSolo
            + "%";


        // -----------------------------
        // STATUS
        // -----------------------------

        const statusTexto =
            document.getElementById(
                "statusTexto"
            );


        const statusBox =
            document.getElementById(
                "statusBox"
            );


        statusTexto.textContent =
            leitura.estadoSolo;


        if (
            leitura.estadoSolo === "SECO"
        ) {

            statusBox.style.background =
                "rgba(255,80,80,0.25)";

        }

        else if (
            leitura.estadoSolo ===
            "MUITO MOLHADO"
        ) {

            statusBox.style.background =
                "rgba(126,200,255,0.25)";

        }

        else {

            statusBox.style.background =
                "rgba(199,255,126,0.15)";

        }


        // -----------------------------
        // HISTÓRICO
        // -----------------------------

        historico.push({

            temperatura:
                leitura.temperatura,

            umidadeAr:
                leitura.umidadeAr,

            umidadeSolo:
                leitura.umidadeSolo

        });


        if (
            historico.length >
            MAX_PONTOS
        ) {

            historico.shift();

        }


        desenharGrafico();


        // -----------------------------
        // TABELA
        // -----------------------------

        const tbody =
            document.getElementById(
                "tabelaCorpo"
            );


        const linha =
            document.createElement("tr");


        linha.innerHTML = `

        <td>${leitura.horario}</td>

        <td>
            ${leitura.temperatura.toFixed(1)} °C
        </td>

        <td>
            ${leitura.umidadeAr.toFixed(1)} %
        </td>

        <td>
            ${leitura.umidadeSolo} %
        </td>

        <td>
            ${leitura.estadoSolo}
        </td>

        `;


        tbody.insertBefore(
            linha,
            tbody.firstChild
        );


        while (
            tbody.children.length >
            MAX_PONTOS
        ) {

            tbody.removeChild(
                tbody.lastChild
            );

        }


        // -----------------------------
        // JSON
        // -----------------------------

        document.getElementById(
            "jsonBruto"
        ).textContent =
            JSON.stringify(
                leitura,
                null,
                2
            );


    }

    catch (erro) {

        console.log(
            "Erro:",
            erro
        );

    }

}


// Primeira leitura

atualizarDashboard();


// Atualiza a cada 3 segundos

setInterval(
    atualizarDashboard,
    3000
);


window.addEventListener(
    "resize",
    desenharGrafico
);


</script>


</body>

</html>

)rawliteral";


// =====================================================
// ROTA PRINCIPAL
// =====================================================

void handleRoot() {

  server.send(
    200,
    "text/html",
    HTML
  );
}


// =====================================================
// API DOS DADOS
// =====================================================

void handleDados() {

  String json = "{";

  json += "\"temperatura\":";
  json += String(temperatura, 1);

  json += ",";

  json += "\"umidadeAr\":";
  json += String(umidadeAr, 1);

  json += ",";

  json += "\"umidadeSolo\":";
  json += String(umidadePorcentagem);

  json += ",";

  json += "\"valorBrutoSolo\":";
  json += String(valorBrutoSolo);

  json += ",";

  json += "\"estadoSolo\":\"";
  json += estadoSolo;
  json += "\"";

  json += ",";

  json += "\"horario\":\"";
  json += String(millis() / 1000);
  json += "s\"";

  json += "}";


  server.send(
    200,
    "application/json",
    json
  );
}


// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  delay(1000);


  // -----------------------------
  // SENSOR
  // -----------------------------

  dht.begin();

  analogReadResolution(12);


  // -----------------------------
  // WI-FI
  // -----------------------------

  WiFi.mode(WIFI_AP);

  WiFi.softAP(
    ssid,
    password
  );


  Serial.println();
  Serial.println("==============================");
  Serial.println("GREEN DAY - ESP32");
  Serial.println("==============================");

  Serial.print("Rede Wi-Fi: ");
  Serial.println(ssid);

  Serial.print("Senha: ");
  Serial.println(password);

  Serial.print("IP do ESP32: ");
  Serial.println(
    WiFi.softAPIP()
  );


  // -----------------------------
  // ROTAS
  // -----------------------------

  server.on(
    "/",
    handleRoot
  );


  server.on(
    "/api/dados",
    handleDados
  );


  // -----------------------------
  // INICIA SERVIDOR
  // -----------------------------

  server.begin();

  Serial.println(
    "Servidor HTTP iniciado!"
  );

  Serial.println(
    "Acesse: http://192.168.4.1"
  );
}


// =====================================================
// LOOP
// =====================================================

void loop() {

  server.handleClient();


  // Leitura dos sensores
  static unsigned long ultimaLeitura = 0;

  if (
    millis() - ultimaLeitura >= 3000
  ) {

    ultimaLeitura = millis();

    lerSensor();
  }
}