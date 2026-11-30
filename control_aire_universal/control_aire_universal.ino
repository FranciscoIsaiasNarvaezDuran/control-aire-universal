/*
  ============================================================
   CONTROL UNIVERSAL DE AIRE ACONDICIONADO - ESP32
   Botones físicos + pantalla OLED + WiFi (para tu IA)
  ============================================================

  CONEXIONES (placa NodeMCU ESP-32S de 38 pines; nombres impresos por detrás)
  --------------------------------------------------------------------------
  ¡NUNCA conectar nada en CLK, SD0, SD1, SD2, SD3! (son de la memoria interna)

  Pantalla OLED SPI de 6 pines (GND, VCC, SCK, SDA, RES, DC):
    GND -> GND    VCC -> 3V3
    SCK -> P18    SDA -> P23
    RES -> P17    DC  -> P16

  LEDs IR (con transistor 2N2222):
    5V -> resistencia 33 ohm -> pata LARGA del LED (+)   (x3 LEDs, cada uno con su resistencia)
    pata CORTA del LED (-) -> Colector del transistor
    Emisor del transistor -> GND
    P4 -> resistencia 1k -> Base del transistor

  Receptor IR (VS1838B / TSOP38238), mirando la "bolita" de frente:
    pata izquierda (OUT) -> P14
    pata del medio (GND) -> GND
    pata derecha (VCC)   -> 3V3

  Botones (una pata al pin, la diagonal opuesta a GND):
    Encender -> P32     Temp + -> P33         Temp - -> P25
    Modo     -> P26     Ventilador -> P27     Config -> P13

  BOTÓN CONFIG
  ------------
    Toque corto   -> BUSCAR MARCA: prueba marca por marca encendiendo el aire.
                     Cuando el aire se prenda, presiona Config para guardarla.
                     Encender = cancelar.
    Mantener 2 s  -> APRENDER: apunta el control original y presiona un botón.
                     Si la marca es conocida, la detecta sola.
                     Si no, copia la señal (solo servirá para encender/apagar).

  WIFI (para tu IA o el celular)
  ------------------------------
    http://IP/                    -> página con botones
    http://IP/ac?power=on&temp=22&modo=frio&vent=auto&marca=LG
    http://IP/estado              -> estado actual en JSON
    http://IP/marcas              -> lista de marcas soportadas

  LIBRERÍAS (Arduino IDE -> Administrador de librerías)
    - IRremoteESP8266 (de David Conran / crankyoldgit)
    - Adafruit SSD1306
    - Adafruit GFX Library
  PLACA: "ESP32 Dev Module"  (paquete esp32 de Espressif, versión 2.0.17)
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <IRrecv.h>
#include <IRac.h>
#include <IRutils.h>

// ---------- CAMBIA ESTO POR TU WIFI ----------
const char* WIFI_NOMBRE = "TU_WIFI";
const char* WIFI_CLAVE  = "TU_CLAVE";

// ---------- PINES ----------
// Pantalla SPI (SCK = 18 y SDA = 23 los usa SPI automáticamente)
const int8_t PIN_OLED_DC  = 16;
const int8_t PIN_OLED_RES = 17;
const int8_t PIN_OLED_CS  = 5;    // tu pantalla no tiene CS: NO conectes nada aquí

const uint16_t PIN_LED_IR      = 4;
const uint16_t PIN_RECEPTOR_IR = 14;

const int TOTAL_BOTONES = 6;
const int B_ENCENDER = 0, B_TEMP_MAS = 1, B_TEMP_MENOS = 2, B_MODO = 3, B_VENT = 4, B_CONFIG = 5;
const uint8_t PINES_BOTON[TOTAL_BOTONES] = {32, 33, 25, 26, 27, 13};

// ---------- OBJETOS ----------
Adafruit_SSD1306 pantalla(128, 64, &SPI, PIN_OLED_DC, PIN_OLED_RES, PIN_OLED_CS);
IRac aire(PIN_LED_IR);                         // envía en el "idioma" de cada marca
IRsend emisor(PIN_LED_IR);                     // para señales copiadas
IRrecv receptor(PIN_RECEPTOR_IR, 1024, 50, true);
decode_results resultado;
WebServer servidor(80);
Preferences memoria;

// ---------- ESTADO DEL AIRE ----------
bool encendido = false;
int temperatura = 24;
int indiceModo = 0;
int indiceVent = 0;
decode_type_t marca = decode_type_t::UNKNOWN;

const int TOTAL_MODOS = 5;
const stdAc::opmode_t MODOS[TOTAL_MODOS] = {
  stdAc::opmode_t::kCool, stdAc::opmode_t::kHeat, stdAc::opmode_t::kDry,
  stdAc::opmode_t::kFan, stdAc::opmode_t::kAuto};
const char* NOMBRES_MODO[TOTAL_MODOS] = {"frio", "calor", "seco", "ventilador", "auto"};

const int TOTAL_VENT = 4;
const stdAc::fanspeed_t VELOCIDADES[TOTAL_VENT] = {
  stdAc::fanspeed_t::kAuto, stdAc::fanspeed_t::kLow,
  stdAc::fanspeed_t::kMedium, stdAc::fanspeed_t::kHigh};
const char* NOMBRES_VENT[TOTAL_VENT] = {"auto", "bajo", "medio", "alto"};

// ---------- MODO DEL CONTROL ----------
const int MODO_NORMAL = 0, MODO_BUSCAR = 1, MODO_APRENDER = 2;
int modoControl = MODO_NORMAL;
int protocoloBusqueda = 0;
unsigned long ultimoIntento = 0;
const unsigned long TIEMPO_ENTRE_MARCAS = 3000;   // 3 s para ver si el aire respondió

// ---------- SEÑAL COPIADA (para aires desconocidos) ----------
const uint16_t MAX_SENAL = 600;
uint16_t senalCopiada[MAX_SENAL];
uint16_t largoSenal = 0;

// ---------- BOTONES ----------
bool estadoBoton[TOTAL_BOTONES];
unsigned long tiempoCambio[TOTAL_BOTONES];
unsigned long inicioPulsacion[TOTAL_BOTONES];

String mensaje = "";

// ============================================================
//  PANTALLA
// ============================================================
String nombreMarca(decode_type_t protocolo) {
  if (protocolo == decode_type_t::UNKNOWN) {
    return largoSenal > 0 ? "Senal copiada" : "Sin marca";
  }
  return typeToString(protocolo);
}

void dibujar() {
  pantalla.clearDisplay();
  pantalla.setTextColor(SSD1306_WHITE);
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);

  if (modoControl == MODO_BUSCAR) {
    pantalla.println("BUSCANDO MARCA...");
    pantalla.println();
    pantalla.println(typeToString((decode_type_t)protocoloBusqueda));
    pantalla.println();
    pantalla.println("Si se prendio:");
    pantalla.println(" presiona CONFIG");
    pantalla.println("Cancelar: ENCENDER");
  } else if (modoControl == MODO_APRENDER) {
    pantalla.println("MODO APRENDER");
    pantalla.println();
    pantalla.println("Apunta el control");
    pantalla.println("original aqui y");
    pantalla.println("presiona ENCENDER.");
    pantalla.println();
    pantalla.println("Cancelar: cualquier");
  } else {
    pantalla.println(nombreMarca(marca));

    pantalla.setTextSize(3);
    pantalla.setCursor(0, 14);
    if (encendido) {
      pantalla.print(temperatura);
      pantalla.print("C");
    } else {
      pantalla.print("OFF");
    }

    pantalla.setTextSize(1);
    pantalla.setCursor(0, 44);
    pantalla.print(NOMBRES_MODO[indiceModo]);
    pantalla.print(" | vent ");
    pantalla.print(NOMBRES_VENT[indiceVent]);

    pantalla.setCursor(0, 56);
    if (mensaje.length() > 0) {
      pantalla.print(mensaje);
    } else if (WiFi.status() == WL_CONNECTED) {
      pantalla.print(WiFi.localIP());
    } else {
      pantalla.print("Sin WiFi");
    }
  }
  pantalla.display();
}

// ============================================================
//  MEMORIA (guarda todo aunque se apague)
// ============================================================
void guardarEstado() {
  memoria.putInt("marca", (int)marca);
  memoria.putBool("encendido", encendido);
  memoria.putInt("temp", temperatura);
  memoria.putInt("modo", indiceModo);
  memoria.putInt("vent", indiceVent);
}

void cargarEstado() {
  marca       = (decode_type_t)memoria.getInt("marca", (int)decode_type_t::UNKNOWN);
  encendido   = memoria.getBool("encendido", false);
  temperatura = memoria.getInt("temp", 24);
  indiceModo  = memoria.getInt("modo", 0);
  indiceVent  = memoria.getInt("vent", 0);
  largoSenal  = memoria.getUShort("largo", 0);
  if (largoSenal > MAX_SENAL) largoSenal = 0;
  if (largoSenal > 0) {
    memoria.getBytes("senal", senalCopiada, largoSenal * sizeof(uint16_t));
  }
}

// ============================================================
//  ENVIAR AL AIRE
// ============================================================
void prepararEstado(decode_type_t protocolo, bool prender) {
  aire.next.protocol = protocolo;
  aire.next.model    = -1;                 // modelo por defecto de esa marca
  aire.next.power    = prender;
  aire.next.mode     = MODOS[indiceModo];
  aire.next.celsius  = true;
  aire.next.degrees  = temperatura;
  aire.next.fanspeed = VELOCIDADES[indiceVent];
  aire.next.swingv   = stdAc::swingv_t::kOff;
  aire.next.swingh   = stdAc::swingh_t::kOff;
}

void enviarAlAire() {
  if (marca == decode_type_t::UNKNOWN) {
    if (largoSenal > 0) {
      emisor.sendRaw(senalCopiada, largoSenal, 38);   // 38 kHz
      mensaje = "Senal enviada";
    } else {
      mensaje = "Configura marca";
    }
    return;
  }
  prepararEstado(marca, encendido);
  aire.sendAc();
  mensaje = "";
}

// ============================================================
//  BUSCAR MARCA (prueba una por una)
// ============================================================
void iniciarBusqueda() {
  modoControl = MODO_BUSCAR;
  protocoloBusqueda = 0;
  ultimoIntento = 0;              // para que pruebe la primera de inmediato
}

void siguienteMarca() {
  do {
    protocoloBusqueda++;
    if (protocoloBusqueda > kLastDecodeType) protocoloBusqueda = 1;
  } while (!IRac::isProtocolSupported((decode_type_t)protocoloBusqueda));

  prepararEstado((decode_type_t)protocoloBusqueda, true);
  aire.sendAc();
  ultimoIntento = millis();
  Serial.print("Probando: ");
  Serial.println(typeToString((decode_type_t)protocoloBusqueda));
  dibujar();
}

// ============================================================
//  APRENDER DEL CONTROL ORIGINAL
// ============================================================
void iniciarAprender() {
  modoControl = MODO_APRENDER;
  receptor.enableIRIn();
}

void revisarAprendizaje() {
  if (!receptor.decode(&resultado)) return;

  uint16_t largo = getCorrectedRawLength(&resultado);
  if (largo < 20) {                    // ruido, no es un control
    receptor.resume();
    return;
  }

  if (IRac::isProtocolSupported(resultado.decode_type)) {
    marca = resultado.decode_type;     // ¡marca detectada!
    mensaje = "Marca detectada";
  } else if (resultado.overflow || largo > MAX_SENAL) {
    mensaje = "Senal muy larga";
  } else {
    uint16_t* crudo = resultToRawArray(&resultado);
    memcpy(senalCopiada, crudo, largo * sizeof(uint16_t));
    delete[] crudo;
    largoSenal = largo;
    marca = decode_type_t::UNKNOWN;
    memoria.putBytes("senal", senalCopiada, largo * sizeof(uint16_t));
    memoria.putUShort("largo", largoSenal);
    mensaje = "Senal copiada";
  }

  Serial.println(resultToHumanReadableBasic(&resultado));
  receptor.disableIRIn();              // apagamos el receptor para no leer nuestro propio LED
  modoControl = MODO_NORMAL;
  guardarEstado();
  dibujar();
}

// ============================================================
//  BOTONES
// ============================================================
void alSoltarBoton(int boton, unsigned long duracion) {
  // --- Mientras busca marca ---
  if (modoControl == MODO_BUSCAR) {
    if (boton == B_CONFIG) {
      marca = (decode_type_t)protocoloBusqueda;
      encendido = true;
      mensaje = "Marca guardada";
      modoControl = MODO_NORMAL;
      guardarEstado();
    } else if (boton == B_ENCENDER) {
      mensaje = "Cancelado";
      modoControl = MODO_NORMAL;
    }
    dibujar();
    return;
  }

  // --- Mientras aprende: cualquier botón cancela ---
  if (modoControl == MODO_APRENDER) {
    receptor.disableIRIn();
    mensaje = "Cancelado";
    modoControl = MODO_NORMAL;
    dibujar();
    return;
  }

  // --- Uso normal ---
  bool enviar = true;
  switch (boton) {
    case B_ENCENDER:
      encendido = !encendido;
      break;
    case B_TEMP_MAS:
      if (temperatura < 30) temperatura++;
      break;
    case B_TEMP_MENOS:
      if (temperatura > 16) temperatura--;
      break;
    case B_MODO:
      indiceModo = (indiceModo + 1) % TOTAL_MODOS;
      break;
    case B_VENT:
      indiceVent = (indiceVent + 1) % TOTAL_VENT;
      break;
    case B_CONFIG:
      enviar = false;
      if (duracion >= 2000) iniciarAprender();
      else iniciarBusqueda();
      break;
  }

  // Si está apagado, solo el botón de encender manda señal
  if (enviar && (encendido || boton == B_ENCENDER)) {
    enviarAlAire();
  }
  guardarEstado();
  dibujar();
}

void leerBotones() {
  for (int i = 0; i < TOTAL_BOTONES; i++) {
    bool presionado = (digitalRead(PINES_BOTON[i]) == LOW);
    if (presionado != estadoBoton[i] && millis() - tiempoCambio[i] > 40) {   // antirrebote
      tiempoCambio[i] = millis();
      estadoBoton[i] = presionado;
      if (presionado) {
        inicioPulsacion[i] = millis();
      } else {
        alSoltarBoton(i, millis() - inicioPulsacion[i]);
      }
    }
  }
}

// ============================================================
//  SERVIDOR WEB (para tu IA y el celular)
// ============================================================
String estadoJson() {
  String json = "{";
  json += "\"marca\":\"" + nombreMarca(marca) + "\",";
  json += "\"power\":\"" + String(encendido ? "on" : "off") + "\",";
  json += "\"temp\":" + String(temperatura) + ",";
  json += "\"modo\":\"" + String(NOMBRES_MODO[indiceModo]) + "\",";
  json += "\"vent\":\"" + String(NOMBRES_VENT[indiceVent]) + "\"";
  json += "}";
  return json;
}

void paginaInicio() {
  String html =
    "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>Control Aire</title><style>"
    "body{font-family:sans-serif;text-align:center;background:#111;color:#eee}"
    "a{display:inline-block;margin:6px;padding:14px 18px;background:#2a6;color:#fff;"
    "border-radius:10px;text-decoration:none;font-size:18px}</style></head><body>"
    "<h2>Control de Aire</h2><p id='e'></p>"
    "<a href='#' onclick=\"m('power=on')\">Encender</a>"
    "<a href='#' onclick=\"m('power=off')\">Apagar</a><br>"
    "<a href='#' onclick=\"m('temp=" + String(temperatura - 1) + "')\">Temp -</a>"
    "<a href='#' onclick=\"m('temp=" + String(temperatura + 1) + "')\">Temp +</a><br>"
    "<a href='#' onclick=\"m('modo=frio')\">Frio</a>"
    "<a href='#' onclick=\"m('modo=calor')\">Calor</a>"
    "<a href='#' onclick=\"m('modo=auto')\">Auto</a>"
    "<script>function m(q){fetch('/ac?'+q).then(r=>r.json()).then(s=>{"
    "document.getElementById('e').innerText=s.marca+' | '+s.power+' | '+s.temp+'C | '+s.modo;"
    "location.reload();})}"
    "fetch('/estado').then(r=>r.json()).then(s=>{"
    "document.getElementById('e').innerText=s.marca+' | '+s.power+' | '+s.temp+'C | '+s.modo;})"
    "</script></body></html>";
  servidor.send(200, "text/html", html);
}

void webControlarAire() {
  if (servidor.hasArg("marca")) {
    String nombre = servidor.arg("marca");
    nombre.toUpperCase();
    decode_type_t protocolo = strToDecodeType(nombre.c_str());
    if (!IRac::isProtocolSupported(protocolo)) {
      servidor.send(400, "application/json", "{\"error\":\"marca no soportada, revisa /marcas\"}");
      return;
    }
    marca = protocolo;
  }
  if (servidor.hasArg("power")) {
    encendido = (servidor.arg("power") == "on");
  }
  if (servidor.hasArg("temp")) {
    temperatura = constrain(servidor.arg("temp").toInt(), 16, 30);
  }
  if (servidor.hasArg("modo")) {
    for (int i = 0; i < TOTAL_MODOS; i++) {
      if (servidor.arg("modo") == NOMBRES_MODO[i]) indiceModo = i;
    }
  }
  if (servidor.hasArg("vent")) {
    for (int i = 0; i < TOTAL_VENT; i++) {
      if (servidor.arg("vent") == NOMBRES_VENT[i]) indiceVent = i;
    }
  }

  enviarAlAire();
  guardarEstado();
  dibujar();
  servidor.send(200, "application/json", estadoJson());
}

void webEstado() {
  servidor.send(200, "application/json", estadoJson());
}

void webMarcas() {
  String json = "[";
  bool primero = true;
  for (int i = 1; i <= kLastDecodeType; i++) {
    if (IRac::isProtocolSupported((decode_type_t)i)) {
      if (!primero) json += ",";
      json += "\"" + typeToString((decode_type_t)i) + "\"";
      primero = false;
    }
  }
  json += "]";
  servidor.send(200, "application/json", json);
}

void conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_NOMBRE, WIFI_CLAVE);
  Serial.print("Conectando a WiFi");
  unsigned long inicio = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 10000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("Conectado. IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Sin WiFi: los botones igual funcionan.");
  }

  servidor.on("/", paginaInicio);
  servidor.on("/ac", webControlarAire);
  servidor.on("/estado", webEstado);
  servidor.on("/marcas", webMarcas);
  servidor.begin();
}

// ============================================================
//  SETUP Y LOOP
// ============================================================
void setup() {
  Serial.begin(115200);

  for (int i = 0; i < TOTAL_BOTONES; i++) {
    pinMode(PINES_BOTON[i], INPUT_PULLUP);    // resistencia interna, no necesitas poner una
    estadoBoton[i] = false;
    tiempoCambio[i] = 0;
    inicioPulsacion[i] = 0;
  }

  if (!pantalla.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println("No se pudo iniciar la pantalla OLED");
  }
  pantalla.clearDisplay();
  pantalla.setTextColor(SSD1306_WHITE);
  pantalla.setCursor(0, 0);
  pantalla.println("Iniciando...");
  pantalla.display();

  emisor.begin();
  memoria.begin("aire", false);
  cargarEstado();
  conectarWiFi();
  dibujar();
}

void loop() {
  leerBotones();
  servidor.handleClient();

  if (modoControl == MODO_BUSCAR && millis() - ultimoIntento > TIEMPO_ENTRE_MARCAS) {
    siguienteMarca();
  }
  if (modoControl == MODO_APRENDER) {
    revisarAprendizaje();
  }
}
