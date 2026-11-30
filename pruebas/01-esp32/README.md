# Etapa 01: ESP32 solo

**Fecha:** 29/11/2026  
**Estado:** ✅ Listo

## Objetivo
Comprobar que la computadora reconoce el ESP32 y que se le puede subir código, antes de conectar cualquier componente.

## Conexiones
Ninguna. Solo el ESP32 conectado a la computadora por USB.

## Código de prueba
[`prueba_esp32/prueba_esp32.ino`](prueba_esp32/prueba_esp32.ino): hace parpadear el LED azul de la placa (GPIO 2) y escribe un mensaje en el Monitor Serie cada segundo.

## Problemas y soluciones

### 1. No aparecía "ESP32 Dev Module" en la lista de placas
- **Causa:** Arduino IDE no trae las placas ESP32 instaladas.
- **Solución:**
  1. *File → Preferences → Additional boards manager URLs*: `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
  2. *Boards Manager* → buscar **esp32** → instalar **esp32 by Espressif Systems, versión 2.0.17**.
- **¿Por qué 2.0.17 y no la última?** La librería del infrarrojo (IRremoteESP8266) da error de compilación con las versiones 3.x (`too many arguments to function 'timerBegin'`), porque Espressif cambió la forma de usar los temporizadores.

### 2. `Failed uploading: no upload port provided` y el menú *Port* bloqueado
- **Diagnóstico:** el código **sí compilaba** ("Sketch uses 263721 bytes..."); el problema era que la computadora no detectaba la placa.
- En el **Administrador de dispositivos** de Windows apareció en *Otros dispositivos*: **"CP2102 USB to UART Bridge Controller"** con un triángulo amarillo → **faltaba el driver**.
- **Solución:** descargar **"CP210x Windows Drivers" v6.7.6** de https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers (pestaña *Downloads*), descomprimir y ejecutar `CP210xVCPInstaller_x64.exe`. Después apareció el puerto **COM3**.

## Resultado
El código se subió correctamente:
```
Chip is ESP32-D0WD-V3 (revision v3.1)
Features: WiFi, BT, Dual Core, 240MHz
...
Hash of data verified.
Hard resetting via RTS pin...
```
El LED azul parpadea y el Monitor Serie (115200 baud) muestra el mensaje.

## Aprendido
- "Compilar" (convertir el código) y "subir" (pasarlo a la placa) son pasos distintos: un error puede estar en uno y no en el otro.
- Si el puerto no aparece, revisar en este orden: **cable de datos** (no solo de carga), **driver** del chip USB, puerto USB de la computadora.
