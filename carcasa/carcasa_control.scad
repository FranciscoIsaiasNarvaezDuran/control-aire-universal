// ============================================================
//  CARCASA DEL CONTROL UNIVERSAL DE AIRE - v1
//  Piezas: base (caja), tapa y 6 capuchones de botón
//  Unidades: milímetros
//
//  Vista del usuario: los LEDs infrarrojos van al FRENTE (arriba
//  cuando sostienes el control), la pantalla debajo de ellos y
//  los botones abajo. El USB queda en el extremo de atrás.
//
//  Cambia "parte" para exportar cada pieza:
//    "base", "tapa", "botones" o "todo" (vista armada)
// ============================================================

parte = "todo";
$fn = 56;

// ---------- CAJA ----------
pared   = 2.2;    // grosor de paredes
piso    = 2.0;    // grosor del piso
tapa_t  = 2.0;    // grosor de la tapa
radio   = 6;      // redondeo de esquinas
in_w    = 64;     // ancho interior
in_l    = 166;    // largo interior
in_h    = 24;     // alto interior (piso a tapa)

out_w  = in_w + 2*pared;
out_l  = in_l + 2*pared;
base_h = piso + in_h;

// ---------- TORNILLOS DE LA TAPA (M3 autorroscante) ----------
torre_d   = 7;
torre_ag  = 2.6;   // agujero para que el tornillo M3 haga rosca
torre_in  = 3.5;   // distancia desde la pared interior

// ---------- INFRARROJO (pared del frente) ----------
ir_z   = piso + 12;     // altura del centro de los agujeros
led_d  = 5.3;           // LEDs de 5 mm
led_x  = [-22, -10, 20];  // posición de los 3 LEDs (desde el centro)
rx_x   = 6;             // posición del receptor
rx_w   = 7.5;           // ventana del receptor
rx_h   = 8;

// ---------- BATERÍA 18650 (portapilas) ----------
bat_w    = 21;     // ancho del portapilas
bat_y0   = 6;      // empieza a 6 mm del frente (espacio para patas de los LEDs)
bat_len  = 78;
riel_h   = 4;
riel_t   = 1.6;

// ---------- PLACA PERFORADA 5x7 cm ----------
pb_w    = 50;
pb_l    = 70;
pb_y0   = 88;      // desde el frente interior
pb_dx   = 46;      // separación de agujeros (mide tu placa)
pb_dy   = 66;
sop_d   = 6;       // soportes
sop_h   = 5;
sop_ag  = 1.8;     // para tornillo M2

// ---------- ABERTURAS ----------
usb_w  = 44;              // ventana trasera para USB del ESP32 y del cargador
usb_z0 = piso + 5;
usb_z1 = piso + 16;
sw_y   = 40;              // interruptor deslizante (pared derecha)
sw_l   = 9;
sw_h   = 4.5;
sw_z   = piso + 12;

// ---------- TAPA ----------
holgura = 0.3;
labio_t = 1.2;
labio_h = 3;
grabado = 0.6;
fuente  = "Liberation Sans";

// Pantalla OLED 0.96" SPI (mide tu módulo y ajusta)
oled_pcb = 28.6;    // bolsillo para la placa (27-28 mm + holgura)
oled_y   = 108;     // centro del bolsillo, desde el frente interior
marco_t  = 1.2;
marco_h  = 3;
ven_w    = 25;      // ventana visible
ven_h    = 14;
ven_off  = 1.5;     // la imagen está corrida hacia los botones

// Botones (pulsadores 6x6)
btn_alto  = 5;      // altura del pulsador incluido el émbolo (mide el tuyo)
cap_fl_d  = 9.5;    // pestaña del capuchón (queda bajo la tapa)
cap_fl_h  = 1.2;
cap_d     = 6.6;    // parte que sale por la tapa
cap_sale  = 2.5;    // cuánto sobresale de la tapa
hoyo_btn  = 7.2;

// Distribución en vista del usuario: u = derecha, y = distancia desde el frente
//   [u, y, texto]
botones = [
  [-9, 132, "ON/OFF"], [ 9, 132, "CONFIG"],
  [-9, 145, "TEMP -"], [ 9, 145, "TEMP +"],
  [-9, 158, "MODO"],   [ 9, 158, "VENT"]
];
postes   = [[-17, 127], [17, 127], [-17, 161], [17, 161]];  // placa de botones
poste_h  = cap_fl_h + btn_alto;

// ============================================================
function X(u) = out_w/2 - u;        // la vista del usuario está girada 180°
function Y(y) = pared + y;

torres = [for (x = [pared + torre_in, out_w - pared - torre_in],
               y = [pared + torre_in, out_l - pared - torre_in]) [x, y]];

module caja_redonda(w, l, h, r) {
  hull() for (x = [r, w - r], y = [r, l - r]) translate([x, y, 0]) cylinder(r = r, h = h);
}

// ============================================================
//  BASE
// ============================================================
module base() {
  difference() {
    union() {
      difference() {
        caja_redonda(out_w, out_l, base_h, radio);
        translate([pared, pared, piso]) caja_redonda(in_w, in_l, base_h, radio - pared);
      }
      for (p = torres) translate([p[0], p[1], 0]) cylinder(d = torre_d, h = base_h);
      // rieles del portapilas
      for (s = [-1, 1])
        translate([out_w/2 + s*(bat_w/2 + 0.5 + riel_t/2) - riel_t/2, Y(bat_y0), piso - 0.01])
          cube([riel_t, bat_len, riel_h]);
      // soportes de la placa perforada
      for (dx = [-1, 1], dy = [0, 1])
        translate([out_w/2 + dx*pb_dx/2, Y(pb_y0 + (pb_l - pb_dy)/2 + dy*pb_dy), 0])
          cylinder(d = sop_d, h = piso + sop_h);
    }
    for (p = torres) translate([p[0], p[1], piso]) cylinder(d = torre_ag, h = base_h);
    for (dx = [-1, 1], dy = [0, 1])
      translate([out_w/2 + dx*pb_dx/2, Y(pb_y0 + (pb_l - pb_dy)/2 + dy*pb_dy), piso])
        cylinder(d = sop_ag, h = sop_h + 1);
    // LEDs y receptor IR
    for (x = led_x) translate([out_w/2 + x, -1, ir_z]) rotate([-90, 0, 0]) cylinder(d = led_d, h = pared + 2);
    translate([out_w/2 + rx_x - rx_w/2, -1, ir_z - rx_h/2]) cube([rx_w, pared + 2, rx_h]);
    // ventana USB trasera
    translate([out_w/2 - usb_w/2, out_l - pared - 1, usb_z0]) cube([usb_w, pared + 2, usb_z1 - usb_z0]);
    // interruptor
    translate([out_w - pared - 1, Y(sw_y) - sw_l/2, sw_z - sw_h/2]) cube([pared + 2, sw_l, sw_h]);
  }
}

// ============================================================
//  TAPA (modelada en su posición; se exporta volteada)
// ============================================================
module texto_usuario(t, s) {
  rotate([0, 0, 180]) text(t, size = s, halign = "center", valign = "center", font = fuente);
}

module tapa() {
  z = base_h;
  difference() {
    union() {
      translate([0, 0, z]) caja_redonda(out_w, out_l, tapa_t, radio);
      // labio que entra en la caja
      difference() {
        translate([pared + holgura, pared + holgura, z - labio_h])
          caja_redonda(in_w - 2*holgura, in_l - 2*holgura, labio_h + 0.01, radio - pared - holgura);
        translate([pared + holgura + labio_t, pared + holgura + labio_t, z - labio_h - 1])
          caja_redonda(in_w - 2*(holgura + labio_t), in_l - 2*(holgura + labio_t), labio_h + 2,
                       max(0.5, radio - pared - holgura - labio_t));
        for (p = torres) translate([p[0], p[1], z - labio_h - 1]) cylinder(d = torre_d + 1, h = labio_h + 2);
      }
      // marco de la pantalla
      translate([out_w/2 - oled_pcb/2 - marco_t, Y(oled_y) - oled_pcb/2 - marco_t, z - marco_h])
        difference() {
          cube([oled_pcb + 2*marco_t, oled_pcb + 2*marco_t, marco_h + 0.01]);
          translate([marco_t, marco_t, -1]) cube([oled_pcb, oled_pcb, marco_h + 2]);
        }
      // postes de la placa de botones
      for (p = postes) translate([X(p[0]), Y(p[1]), z - poste_h]) cylinder(d = 5, h = poste_h + 0.01);
    }
    // tornillos avellanados
    for (p = torres) {
      translate([p[0], p[1], z - 1]) cylinder(d = 3.4, h = tapa_t + 2);
      translate([p[0], p[1], z + tapa_t - 1.6]) cylinder(d1 = 3.4, d2 = 6.6, h = 1.61);
    }
    // ventana de la pantalla
    translate([out_w/2 - ven_w/2, Y(oled_y + ven_off) - ven_h/2, z - 1]) cube([ven_w, ven_h, tapa_t + 2]);
    // botones
    for (b = botones) translate([X(b[0]), Y(b[1]), z - 1]) cylinder(d = hoyo_btn, h = tapa_t + 2);
    // agujeros de los postes (M2)
    for (p = postes) translate([X(p[0]), Y(p[1]), z - poste_h - 1]) cylinder(d = 1.8, h = poste_h);
    // textos grabados
    for (b = botones)
      translate([X(b[0]), Y(b[1] - 6.8), z + tapa_t - grabado]) linear_extrude(grabado + 1) texto_usuario(b[2], 2.6);
    translate([out_w/2, Y(48), z + tapa_t - grabado]) linear_extrude(grabado + 1) texto_usuario("CONTROL AC", 6);
    // marca del infrarrojo (flechas hacia el frente)
    for (i = [0, 1])
      translate([out_w/2, Y(16 + i*5), z + tapa_t - grabado]) linear_extrude(grabado + 1)
        polygon([[-5, 1.2], [5, 1.2], [0, -2.8]]);
  }
}

// ============================================================
//  CAPUCHONES DE BOTÓN (6)
// ============================================================
module capuchon() {
  cylinder(d = cap_fl_d, h = cap_fl_h);
  cylinder(d = cap_d, h = cap_fl_h + tapa_t + cap_sale);
}

// ============================================================
if (parte == "base") base();
if (parte == "tapa") translate([0, out_l, base_h + tapa_t]) rotate([180, 0, 0]) tapa();
if (parte == "botones") for (i = [0:5]) translate([(i % 3)*13, floor(i/3)*13, 0]) capuchon();
if (parte == "todo") {
  color("#2f3b35") base();
  color("#dfe6e1", 0.85) tapa();
  for (b = botones) color("#e39a52") translate([X(b[0]), Y(b[1]), base_h - cap_fl_h]) capuchon();
}
