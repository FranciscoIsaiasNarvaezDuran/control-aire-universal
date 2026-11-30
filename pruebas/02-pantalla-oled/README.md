# Etapa 02: Pantalla OLED

**Fecha:** 29/11/2026  
**Estado:** ✅ Listo

## Objetivo
Mostrar texto en la pantalla OLED de 0.96".

## Conexiones (pantalla SPI de 6 pines)

| Pantalla | ESP32 |
|---|---|
| GND | GND |
| VCC | 3V3 |
| SCK | P18 |
| SDA | P23 |
| RES | P17 |
| DC | P16 |

La pantalla no tiene pin CS. La librería pide uno, así que en el código se usa el 5, pero **no se conecta nada ahí**.

Librerías: **Adafruit SSD1306** y **Adafruit GFX** (última versión).

## Código de prueba
[`prueba_pantalla/prueba_pantalla.ino`](prueba_pantalla/prueba_pantalla.ino): muestra "Control de Aire" y "24C" en grande.

## Problemas y soluciones

### 1. Se conectó como si fuera una pantalla I2C
- **Lo que pasó:** se conectaron 4 cables (GND, VCC, SDA→21, SCL→22) con un código I2C. La pantalla no mostraba nada.
- **Causa:** la pantalla tiene los pines **GND, VCC, SCK, SDA, RES, DC**. Al tener **RES y DC** es una pantalla **SPI**, no I2C. (SCK es lo mismo que SCL en nombre, pero aquí funciona distinto.)
- **Solución:** conectar los 6 pines según la tabla de arriba y usar el constructor SPI:
  ```cpp
  Adafruit_SSD1306 pantalla(128, 64, &SPI, 16, 17, 5);   // DC, RES, CS
  pantalla.begin(SSD1306_SWITCHCAPVCC);                   // sin dirección 0x3C
  ```

### 2. `A fatal error occurred: No serial data received` al subir
- **Causa:** la comunicación se cortaba al cambiar a la velocidad rápida (921600).
- **Solución temporal:** *Tools → Upload Speed → 115200*. (El problema de fondo era el siguiente.)

### 3. `Unable to verify flash chip connection`
- **Causa:** un cable estaba en el **último pin de abajo** de la placa, que es **CLK**. Los pines **CLK, SD0, SD1, SD2 y SD3** están conectados a la memoria interna del ESP32; si se les conecta algo, no se puede grabar el código.
- **Por qué pasó:** la placa **no tiene los nombres por arriba**; se estaba usando un diagrama de internet de otro modelo.
- **Solución:** los nombres estaban **impresos por detrás** de la placa. Se quitaron todos los cables, se subió el código con la placa sola y se volvió a conectar todo usando los nombres reales.
- **Regla:** nunca conectar nada en CLK, SD0, SD1, SD2, SD3.

### 4. `Wrong boot mode detected (0x13)! The chip needs to be in download mode`
- **Causa:** la placa no entró sola al modo de grabación.
- **Solución:** mantener presionado **BOOT** (botón a la derecha del USB) mientras aparece "Connecting...", y soltarlo cuando empieza "Writing at...". El botón de la izquierda es **EN** (reinicio).

## Resultado
La pantalla muestra "Control de Aire" y "24C".

## Aprendido
- Antes de conectar, identificar bien el **tipo de módulo** por sus pines (4 pines = I2C, 6-7 pines con RES/DC = SPI).
- Confirmar los nombres de los pines en **la placa real**, no solo en un diagrama de internet: hay varios modelos de ESP32 con los pines en distinto orden.
- El error "flash chip" casi siempre es un cable en los pines de la memoria.
