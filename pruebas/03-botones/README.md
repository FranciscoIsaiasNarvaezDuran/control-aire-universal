# Etapa 03: Botones

**Fecha de inicio:** 29/11/2026  
**Estado:** 🔧 En progreso

## Objetivo
Leer los 6 botones y mostrar en la pantalla cuál se presionó.

## Conexiones

| Botón | Pin |
|---|---|
| Encender | P32 |
| Temp + | P33 |
| Temp − | P25 |
| Modo | P26 |
| Ventilador | P27 |
| Config | P13 |

- **Una esquina** del botón va a su pin y la **esquina opuesta (en diagonal)** va a GND. Las otras dos quedan libres.
- Todos los botones toman GND del **carril de GND** de la protoboard, que va conectado con un solo cable a un pin GND del ESP32 (por ejemplo, el que está entre P12 y P13).
- No llevan resistencias: el ESP32 usa sus resistencias internas (`INPUT_PULLUP`).
- La pantalla sigue conectada como en la etapa 02.

## Código de prueba
[`prueba_botones/prueba_botones.ino`](prueba_botones/prueba_botones.ino): muestra el nombre del botón presionado en la pantalla y en el Monitor Serie.

## Problemas y soluciones

### 1. Al presionar los botones no pasaba nada
- **Lo que se vio:** la pantalla mostraba "Presiona" (la pantalla funcionaba), pero los botones no respondían.
- **Causa:** los botones **no tenían GND**. Sin GND, al presionarlos no cambia nada.
- **Dudas que surgieron:**
  - *Ya no hay pines GND libres*: un mismo GND se comparte con todo. Se usa el **carril** de la protoboard: un cable del GND del ESP32 al carril, y todos los botones al carril.
  - *La protoboard no dice cuál carril es positivo y cuál negativo*: no importa, los carriles son solo tiras de metal. **El que se conecte a GND es GND.** Ojo: en algunas protoboards los carriles están cortados a la mitad.
  - *¿Qué es "en diagonal"?*: dentro del botón, algunas patas ya están unidas. Las **esquinas opuestas** nunca lo están, así que esa conexión siempre funciona sin importar cómo esté girado.
- **Solución en curso:** reorganizar la protoboard (carril GND a un lado, carril 3V3 al otro, botones atravesando el canal del medio) y conectar cada botón en diagonal.

## Resultado
Pendiente.

## Aprendido
- Un circuito con botón necesita los dos lados: el pin **y** GND.
- Organizar la protoboard por zonas y con colores fijos de cable (negro = GND, rojo = 3V3) hace mucho más fácil encontrar errores.
