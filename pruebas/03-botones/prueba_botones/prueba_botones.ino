// Etapa 03: prueba de botones + pantalla
// Pantalla SPI: SCK->P18  SDA->P23  RES->P17  DC->P16  (CS=5 sin conectar)
// Botones: una esquina al pin, la esquina opuesta (diagonal) a GND

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 pantalla(128, 64, &SPI, 16, 17, 5);

const int PINES[6] = {32, 33, 25, 26, 27, 13};
const char* NOMBRES[6] = {"Encender", "Temp +", "Temp -", "Modo", "Ventilador", "Config"};

void mostrar(const char* texto) {
  pantalla.clearDisplay();
  pantalla.setTextSize(1);
  pantalla.setCursor(0, 0);
  pantalla.println("Prueba de botones");
  pantalla.setTextSize(2);
  pantalla.setCursor(0, 28);
  pantalla.println(texto);
  pantalla.display();
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 6; i++) {
    pinMode(PINES[i], INPUT_PULLUP);
  }

  if (!pantalla.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println("No se pudo iniciar la pantalla");
  }
  pantalla.setTextColor(SSD1306_WHITE);
  mostrar("Presiona");
  Serial.println("Presiona los botones...");
}

void loop() {
  for (int i = 0; i < 6; i++) {
    if (digitalRead(PINES[i]) == LOW) {
      Serial.print("Presionaste: ");
      Serial.println(NOMBRES[i]);
      mostrar(NOMBRES[i]);
      delay(300);
    }
  }
}
