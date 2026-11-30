// Etapa 02: prueba de la pantalla OLED SPI de 6 pines
// SCK -> P18   SDA -> P23   RES -> P17   DC -> P16
// GND -> GND   VCC -> 3V3
// (el 5 es CS: la pantalla no lo tiene, NO conectar nada ahí)

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 pantalla(128, 64, &SPI, 16, 17, 5);

void setup() {
  Serial.begin(115200);

  if (!pantalla.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println("No se pudo iniciar la pantalla");
    while (true);
  }

  pantalla.clearDisplay();
  pantalla.setTextColor(SSD1306_WHITE);

  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);
  pantalla.println("Control de Aire");

  pantalla.setTextSize(3);
  pantalla.setCursor(0, 20);
  pantalla.println("24C");

  pantalla.display();
  Serial.println("Pantalla funcionando");
}

void loop() {}
