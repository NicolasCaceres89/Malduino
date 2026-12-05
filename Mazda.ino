
#include <Mouse.h>
#include <math.h>

// ==========================================
// CONFIGURACION
// ==========================================

const int SCREEN_WIDTH  = 1920;
const int SCREEN_HEIGHT = 1080;

// Dimensiones compensadas provisionalmente
const int OVAL_RX = 50;
const int OVAL_RY = 35;

// Resolucion de las curvas
const int BEZIER_STEPS = 60;
const int OVAL_STEPS = 120;

// Movimiento HID
const int MAX_STEP = 127;
const int MOVE_DELAY = 2;

// Posicion virtual
int curX = 0;
int curY = 0;

// ==========================================
// MOVIMIENTO DEL MOUSE
// ==========================================

void moveTo(int x, int y) {

  while (curX != x || curY != y) {

    int sx = constrain(x - curX, -MAX_STEP, MAX_STEP);
    int sy = constrain(y - curY, -MAX_STEP, MAX_STEP);

    Mouse.move(sx, sy, 0);

    curX += sx;
    curY += sy;

    delay(MOVE_DELAY);
  }
}

// ==========================================
// BEZIER CUBICA
// ==========================================

void bezierC(
  float x0, float y0,
  float x1, float y1,
  float x2, float y2,
  float x3, float y3
) {

  for (int i = 1; i <= BEZIER_STEPS; i++) {

    float t = (float)i / BEZIER_STEPS;
    float u = 1.0f - t;

    float x =
      u*u*u*x0 +
      3*u*u*t*x1 +
      3*u*t*t*x2 +
      t*t*t*x3;

    float y =
      u*u*u*y0 +
      3*u*u*t*y1 +
      3*u*t*t*y2 +
      t*t*t*y3;

    moveTo(
      (int)lroundf(x),
      (int)lroundf(y)
    );
  }
}

// ==========================================
// CONTROL DE TRAZOS
// ==========================================

void beginStroke(int x, int y) {
  moveTo(x, y);
  Mouse.press(MOUSE_LEFT);
}

void endStroke() {
  Mouse.release(MOUSE_LEFT);
  delay(150);
}

// ==========================================
// OVALO EXTERIOR
// ==========================================

void drawOval(int ox, int oy) {

  beginStroke(ox + OVAL_RX, oy);

  for (int i = 1; i <= OVAL_STEPS; i++) {

    float angle = 2.0f * PI * i / OVAL_STEPS;

    int x = ox + lroundf(OVAL_RX * cosf(angle));
    int y = oy + lroundf(OVAL_RY * sinf(angle));

    moveTo(x, y);
  }

  endStroke();
}

// ==========================================
// ALA SUPERIOR DEL EMBLEMA
// ==========================================

void drawUpperWings(int ox, int oy) {

  beginStroke(ox - 43, oy - 14);

  // Ala izquierda hacia el centro
  bezierC(
    ox - 43, oy - 14,
    ox - 29, oy - 8,
    ox - 11, oy - 4,
    ox, oy + 18
  );

  // Centro hacia el ala derecha
  bezierC(
    ox, oy + 18,
    ox + 11, oy - 4,
    ox + 29, oy - 8,
    ox + 43, oy - 14
  );

  endStroke();
}

// ==========================================
// CONTORNO INTERIOR IZQUIERDO
// ==========================================

void drawLeftWing(int ox, int oy) {

  beginStroke(ox - 43, oy - 14);

  bezierC(
    ox - 43, oy - 14,
    ox - 40, oy - 3,
    ox - 34, oy + 7,
    ox - 24, oy + 10
  );

  bezierC(
    ox - 24, oy + 10,
    ox - 15, oy + 13,
    ox - 7, oy + 10,
    ox, oy + 18
  );

  endStroke();
}

// ==========================================
// CONTORNO INTERIOR DERECHO
// ==========================================

void drawRightWing(int ox, int oy) {

  beginStroke(ox + 43, oy - 14);

  bezierC(
    ox + 43, oy - 14,
    ox + 40, oy - 3,
    ox + 34, oy + 7,
    ox + 24, oy + 10
  );

  bezierC(
    ox + 24, oy + 10,
    ox + 15, oy + 13,
    ox + 7, oy + 10,
    ox, oy + 18
  );

  endStroke();
}

// ==========================================
// DIBUJAR MAZDA
// ==========================================

void dibujarMazda(int ox, int oy) {

  // 1. Ovalo exterior
  drawOval(ox, oy);

  // 2. Silueta de las alas
  drawUpperWings(ox, oy);

  // 3. Contornos interiores
  drawLeftWing(ox, oy);
  drawRightWing(ox, oy);
}

// ==========================================
// SETUP
// ==========================================

void setup() {

  Mouse.begin();

  // Tiempo para preparar Krita
  delay(7000);

  // Coloca el cursor en el punto inicial
  // del dibujo antes de ejecutar.

  dibujarMazda(0, 0);

  Mouse.release(MOUSE_LEFT);
}

void loop() {
}

