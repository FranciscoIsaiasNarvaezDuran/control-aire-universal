# Carcasa del control (v1)

Carcasa tipo control remoto para imprimir en 3D, en tres piezas:

| Archivo | Pieza | Cómo imprimirla |
|---|---|---|
| `carcasa_base.stl` | Caja | Con la abertura hacia arriba |
| `carcasa_tapa.stl` | Tapa con ventana de pantalla y botones | Ya viene volteada: la cara de arriba va sobre la cama |
| `carcasa_botones.stl` | 6 capuchones de botón | La pestaña ancha sobre la cama |
| `carcasa_control.scad` | Archivo editable (OpenSCAD) | Para cambiar medidas |

Los archivos STL se generan desde `carcasa_control.scad` (ver "Cambiar las medidas").

**Medidas exteriores:** 68 × 170 × 28 mm (cabe en camas de 220 × 220 mm).

## Distribución

Sosteniendo el control con los LEDs hacia adelante:

- **Frente:** 3 agujeros para los LEDs IR de 5 mm y una ventana para el receptor.
- **Mitad delantera:** espacio para el portapilas 18650, con dos rieles para fijarlo.
- **Mitad trasera:** 4 soportes para la placa perforada de 5 × 7 cm con el ESP32.
- **Atrás:** ventana para conectar el USB del ESP32 y del cargador.
- **Costado derecho:** agujero para el interruptor deslizante.
- **Tapa:** ventana de la pantalla OLED, 6 botones con sus nombres grabados (ON/OFF, CONFIG, TEMP −, TEMP +, MODO, VENT) y "CONTROL AC".

Por dentro de la tapa hay un marco que sostiene la pantalla y 4 postes para una plaquita con los 6 pulsadores. Los capuchones se meten desde adentro: la pestaña queda bajo la tapa y presiona el pulsador.

## Antes de imprimir: mide tus piezas

La v1 usa medidas típicas. Mide con un calibrador (o una regla) y, si algo no coincide, cambia el valor en `carcasa_control.scad`:

| Qué medir | Variable | Valor actual |
|---|---|---|
| Placa de la pantalla OLED (ancho y alto) | `oled_pcb` | 28.6 mm (para placas de 27-28 mm) |
| Altura del pulsador con el émbolo | `btn_alto` | 5 mm |
| Separación de los agujeros de la placa perforada | `pb_dx`, `pb_dy` | 46 × 66 mm |
| Ancho del portapilas 18650 | `bat_w` | 21 mm |

## Configuración sugerida

- PLA, capa de 0.2 mm, 3 perímetros, 20 % de relleno.
- No necesita soportes.

## Tornillería

- 4 tornillos **M3 × 8 mm** (autorroscantes) para cerrar la tapa.
- 4 tornillos **M2 × 5 mm** para la placa perforada.
- 4 tornillos **M2 × 5 mm** para la plaquita de botones.

## Cambiar las medidas

1. Instala OpenSCAD (gratis): https://openscad.org
2. Abre `carcasa_control.scad` y cambia los valores de arriba.
3. Cambia `parte = "todo";` por `"base"`, `"tapa"` o `"botones"`.
4. Presiona **F6** (renderizar) y luego **F7** (exportar STL).
