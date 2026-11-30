// Etapa 01: prueba del ESP32 solo
// Hace parpadear el LED azul de la placa y escribe en el Monitor Serie (115200)

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);   // LED azul de la placa
}

void loop() {
  digitalWrite(2, HIGH);
  Serial.println("Hola, soy el ESP32 de Isaias");
  delay(500);
  digitalWrite(2, LOW);
  delay(500);
}
