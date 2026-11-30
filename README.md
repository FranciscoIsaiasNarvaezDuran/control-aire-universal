# Control universal de aire acondicionado (ESP32)

Control remoto infrarrojo hecho con un ESP32 que funciona con aires acondicionados de muchas marcas. Tiene botones físicos, pantalla OLED y WiFi para controlarlo desde el celular o desde una IA personal.

## Características

- **Decenas de marcas incluidas** (LG, Samsung, Midea, Gree, Daikin, Carrier, Panasonic, Mitsubishi, Hisense, TCL y más) gracias a la librería IRremoteESP8266.
- **Búsqueda automática de marca:** prueba marca por marca hasta que el aire se enciende.
- **Modo aprender:** detecta la marca leyendo el control original, o copia la señal si la marca no es conocida.
- **Botones físicos:** encender, temperatura +/−, modo, ventilador y configuración.
- **API por WiFi** para integrarlo con otras aplicaciones o una IA.
- Guarda la configuración aunque se desconecte.

## Bitácora del proceso

El proyecto se arma por etapas, probando cada componente antes de pasar al siguiente. En [`pruebas/`](pruebas/) está documentado cada paso, con su código de prueba, los errores que aparecieron y cómo se solucionaron.

| Etapa | Estado |
|---|---|
| [01 - ESP32](pruebas/01-esp32/) | ✅ Listo |
| [02 - Pantalla OLED](pruebas/02-pantalla-oled/) | ✅ Listo |
| [03 - Botones](pruebas/03-botones/) | 🔧 En progreso |
| 04 - Receptor IR | ⏳ Pendiente |
| 05 - LEDs IR | ⏳ Pendiente |
| 06 - Código completo | ⏳ Pendiente |

## Componentes

| Cantidad | Componente | Uso |
|---|---|---|
| 1 | NodeMCU ESP-32S (38 pines, USB-C, chip USB CP2102) | Cerebro del control |
| 3 | LED infrarrojo 940 nm (5 mm) | Envían la señal |
| 1 | Receptor IR VS1838B o TSOP38238 | Aprender señales |
| 1 | Pantalla OLED 0.96" SSD1306 SPI (6 pines) | Mostrar estado |
| 6 | Pulsadores 6×6 mm | Botones |
| 1 | Transistor NPN 2N2222 (o S8050) | Dar corriente a los LEDs |
| 3 | Resistencia 33 Ω | Una por LED IR |
| 1 | Resistencia 1 kΩ | Base del transistor |
| 1 | Protoboard 830 puntos + cables jumper | Montaje |

## Conexiones

Placa usada: **NodeMCU ESP-32S de 38 pines** (los nombres de los pines están impresos por detrás).

> ⚠️ **Nunca conectes nada en CLK, SD0, SD1, SD2 ni SD3.** Son los pines de la memoria interna y bloquean la subida del código ("Unable to verify flash chip connection").

### Pantalla OLED SPI (6 pines)
| OLED | ESP32 |
|---|---|
| GND | GND |
| VCC | 3V3 |
| SCK | GPIO 18 |
| SDA | GPIO 23 |
| RES | GPIO 17 |
| DC | GPIO 16 |

La pantalla no tiene pin CS; en el código se usa el GPIO 5 como CS, pero no se conecta nada ahí.

### Receptor IR (mirando la bolita de frente)
| Pata | ESP32 |
|---|---|
| Izquierda (OUT) | GPIO 14 |
| Centro (GND) | GND |
| Derecha (VCC) | 3V3 |

### LEDs IR con transistor 2N2222 (cara plana al frente: E, B, C)
- **Emisor (E)** → GND
- **Base (B)** → resistencia 1 kΩ → GPIO 4
- **Colector (C)** → pata corta (−) de cada LED
- Pata larga (+) de cada LED → resistencia 33 Ω → **VIN (5 V)**

> No conectes los LEDs directo al GPIO: necesitan más corriente de la que da el pin.

### Botones (una pata al GPIO, la diagonal opuesta a GND)
| Botón | GPIO |
|---|---|
| Encender | 32 |
| Temp + | 33 |
| Temp − | 25 |
| Modo | 26 |
| Ventilador | 27 |
| Config | 13 |

Los botones usan las resistencias internas del ESP32 (`INPUT_PULLUP`).

## Instalación

1. Instala el **Arduino IDE**.
2. En *Preferencias → URLs adicionales de gestor de placas* agrega:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. En el *Gestor de placas* instala **esp32 de Espressif, versión 2.0.17** (la librería IR no compila con la versión 3.x).
4. En el *Administrador de librerías* instala:
   - IRremoteESP8266
   - Adafruit SSD1306
   - Adafruit GFX Library
5. Abre `control_aire_universal/control_aire_universal.ino`.
6. Cambia `TU_WIFI` y `TU_CLAVE` por los datos de tu red (**no subas tu clave real a GitHub**).
7. Elige la placa **ESP32 Dev Module** y sube el código. Si se queda en "Connecting...", mantén presionado el botón **BOOT**.

## Uso

### Botón Config
- **Toque corto → Buscar marca:** el control prueba una marca cada 3 segundos. Cuando el aire se encienda, presiona **Config** para guardarla. **Encender** cancela.
- **Mantener 2 segundos → Aprender:** apunta el control original al receptor y presiona encender. Si la marca es conocida, se detecta sola; si no, la señal se copia (solo sirve para encender/apagar).

### API por WiFi
La IP aparece en la pantalla OLED.

| Dirección | Qué hace |
|---|---|
| `http://IP/` | Página con botones para el celular |
| `http://IP/ac?power=on&temp=22&modo=frio&vent=auto` | Cambia el estado y lo envía al aire |
| `http://IP/ac?marca=LG` | Cambia la marca |
| `http://IP/estado` | Estado actual en JSON |
| `http://IP/marcas` | Lista de marcas soportadas |

Valores aceptados:
- `power`: `on`, `off`
- `temp`: 16 a 30
- `modo`: `frio`, `calor`, `seco`, `ventilador`, `auto`
- `vent`: `auto`, `bajo`, `medio`, `alto`
- `marca`: cualquier nombre de `/marcas` (por ejemplo `LG`, `SAMSUNG_AC`, `MIDEA`, `GREE`, `DAIKIN`)

## Próximos pasos

- [ ] Versión con batería 18650 y regulador
- [ ] Carcasa impresa en 3D
- [ ] Integración con la IA personal
