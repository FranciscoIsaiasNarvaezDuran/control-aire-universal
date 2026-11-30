# Bitácora del proceso

El control se arma **por etapas**: cada componente se conecta y se prueba solo antes de pasar al siguiente. Así, si algo falla, se sabe exactamente qué fue.

Cada carpeta tiene:
- **README.md**: objetivo, conexiones, problemas encontrados y cómo se solucionaron.
- **Una carpeta con el código de prueba** (`.ino`), lista para abrir en Arduino IDE.

| Etapa | Qué se prueba | Estado |
|---|---|---|
| [01 - ESP32](01-esp32/) | Que la computadora reconozca la placa y se pueda subir código | ✅ Listo |
| [02 - Pantalla OLED](02-pantalla-oled/) | Mostrar texto en la pantalla SPI | ✅ Listo |
| [03 - Botones](03-botones/) | Leer los 6 botones y mostrarlos en la pantalla | 🔧 En progreso |
| 04 - Receptor IR | Leer el control original y detectar la marca | ⏳ Pendiente |
| 05 - LEDs IR | Encender el aire acondicionado | ⏳ Pendiente |
| 06 - Código completo | Todo junto + WiFi | ⏳ Pendiente |

## Datos del hardware

- **Placa:** NodeMCU ESP-32S V1.1, 38 pines (19 por lado), USB-C, chip ESP32-D0WD-V3.
- **Chip USB:** CP2102 (necesita driver en Windows).
- **Nombres de los pines:** impresos **por detrás** de la placa.
- **Pantalla:** OLED 0.96" SSD1306 **SPI de 6 pines** (GND, VCC, SCK, SDA, RES, DC), sin pin CS.
- **Alimentación durante las pruebas:** cable USB de la computadora.

## Configuración de Arduino IDE

- Arduino IDE 2.3.11
- URL de placas: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
- Paquete **esp32 by Espressif Systems, versión 2.0.17** (la librería IRremoteESP8266 no compila con 3.x)
- Placa: **ESP32 Dev Module**
- Puerto: **COM3**
