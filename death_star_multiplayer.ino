/*********************************************************************
  Death Star - Modo Multijugador por Turnos
  Jugador 1 juega primero, luego Jugador 2, al final se muestran puntajes.
*********************************************************************/

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSans9pt7b.h>

#define OLED_RESET 4
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---- Pines ----
#define PIN_ARRIBA   3
#define PIN_ABAJO    2
#define PIN_DISPARO  6
#define PIN_BUZZER   10

// ---- Notas musicales ----
const int c=261,d=294,e=329,f=349,g=391,gS=415,a=440,aS=455,b=466;
const int cH=523,cSH=554,dH=587,dSH=622,eH=659,fH=698,fSH=740,gH=784,gSH=830,aH=880;

// ---- Bitmap X-Wing (dioda16) ----
const unsigned char PROGMEM dioda16 [] = {
0x00,0x00,0x00,0x00,0x1C,0x00,0x3F,0xF0,0x3C,0x00,0x3C,0x00,0xFF,0x00,0x7F,0xFF,
0x7F,0xFF,0xFF,0x00,0x3C,0x00,0x3C,0x00,0x1F,0xF0,0x1C,0x00,0x00,0x00,0x00,0x00
};

// ---- Bitmap Death Star (storm) ----
const unsigned char PROGMEM storm [] = {
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x7F,0xFE,0x00,0x00,0x00,0x07,0x80,0x01,0xE0,0x00,0x00,0x0C,
0x00,0x00,0x20,0x00,0x00,0x18,0x00,0x00,0x18,0x00,0x00,0x30,0x00,0x00,0x04,0x00,
0x00,0x20,0x00,0x00,0x04,0x00,0x00,0x20,0x00,0x00,0x04,0x00,0x00,0x60,0x00,0x00,
0x02,0x00,0x00,0x40,0x00,0x00,0x02,0x00,0x00,0x40,0x00,0x00,0x01,0x00,0x00,0x40,
0x00,0x00,0x01,0x00,0x00,0x40,0x00,0x00,0x01,0x00,0x00,0x7F,0xE0,0x00,0x01,0x00,
0x00,0x7F,0xFF,0xFF,0xFF,0x00,0x00,0x7F,0xFF,0xFF,0xFF,0x00,0x00,0xD7,0xFF,0xFF,
0xE1,0x00,0x01,0xBF,0xFC,0x1F,0xFA,0x80,0x01,0xBF,0xF1,0xCF,0xFA,0x80,0x01,0x3F,
0xC2,0x37,0xF7,0x80,0x01,0xEF,0x9C,0x01,0xE7,0xC0,0x01,0xE0,0x70,0x06,0x06,0x80,
0x01,0xE0,0xC0,0x03,0x06,0x80,0x01,0xFF,0x80,0x01,0xFF,0x80,0x01,0xF8,0x00,0x00,
0x1D,0xC0,0x03,0x70,0x00,0x80,0x0C,0x60,0x05,0xB0,0x07,0xF0,0x08,0x90,0x09,0x10,
0x1F,0xF8,0x09,0xD0,0x0B,0x90,0x1F,0x7C,0x03,0xF0,0x0F,0xC0,0xFC,0x0F,0x07,0x90,
0x0D,0x43,0xC0,0x03,0x07,0x90,0x05,0x64,0x00,0x00,0xCF,0x10,0x07,0xFC,0x00,0x00,
0x26,0x10,0x01,0x80,0x00,0x00,0x10,0x20,0x01,0x00,0x00,0x00,0x0E,0x40,0x01,0x80,
0x07,0xF0,0x01,0x80,0x00,0x80,0x07,0xC8,0x00,0x80,0x00,0x80,0x0B,0xE8,0x00,0x80,
0x00,0x87,0x97,0xE9,0xE0,0x80,0x00,0x87,0xDF,0xEF,0xA0,0x80,0x00,0x4B,0xFF,0xFF,
0xA0,0x80,0x00,0x6B,0xDF,0xFB,0xA3,0x00,0x00,0x24,0x97,0xE8,0x24,0x00,0x00,0x1E,
0x1F,0xC0,0x2C,0x00,0x00,0x07,0xF8,0x1F,0xF0,0x00,0x00,0x00,0x0F,0xF8,0x00,0x00
};

// ---- Variables de juego (se reinician por turno) ----
int metx=0, mety=0, postoji=0;
int nep=8, smjer=0, go=0;
int rx=95,  ry=0;
int rx2=95, ry2=0;
int rx3=95, ry3=0;
int rx4=95, ry4=0;
int bodovi=0;
int brzina=3, bkugle=1;
int najmanja=600, najveca=1200, promjer=10;
int zivoti=5, poc=0, ispaljeno=0, nivo=1, centar=95;
unsigned long pocetno=0, odabrano=0, trenutno=0, nivovrije=0;
int poz=30;

// ---- Control de turnos ----
// turno: 0 = Jugador 1, 1 = Jugador 2, 2 = pantalla final
int turnoActual = 0;
int scoreJ1 = 0;
int scoreJ2 = 0;
// Estados: 0=pantalla presentacion turno, 1=jugando, 2=fin de turno/juego
int estadoTurno = 0;

// ---- Funciones auxiliares ----
void beep(int note, int duration) {
  tone(PIN_BUZZER, note, duration);
  delay(duration);
  noTone(PIN_BUZZER);
  delay(50);
}

long readVcc() {
  #if defined(__AVR_ATmega32U4__) || defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__)
    ADMUX = _BV(REFS0)|_BV(MUX4)|_BV(MUX3)|_BV(MUX2)|_BV(MUX1);
  #elif defined(__AVR_ATtiny24__)||defined(__AVR_ATtiny44__)||defined(__AVR_ATtiny84__)
    ADMUX = _BV(MUX5)|_BV(MUX0);
  #elif defined(__AVR_ATtiny25__)||defined(__AVR_ATtiny45__)||defined(__AVR_ATtiny85__)
    ADMUX = _BV(MUX3)|_BV(MUX2);
  #else
    ADMUX = _BV(REFS0)|_BV(MUX3)|_BV(MUX2)|_BV(MUX1);
  #endif
  delay(2);
  ADCSRA |= _BV(ADSC);
  while (bit_is_set(ADCSRA,ADSC));
  uint8_t low  = ADCL;
  uint8_t high = ADCH;
  long result = (high<<8)|low;
  result = 1125300L/result;
  return result;
}

// Reinicia todas las variables de juego para un nuevo turno
void reiniciarJuego() {
  metx=0; mety=0; postoji=0;
  nep=8; smjer=0; go=0;
  rx=95; ry=0;
  rx2=95; ry2=0;
  rx3=95; ry3=0;
  rx4=95; ry4=0;
  bodovi=0;
  brzina=3; bkugle=1;
  najmanja=600; najveca=1200; promjer=10;
  zivoti=5; poc=0; ispaljeno=0; nivo=1;
  pocetno=0; odabrano=0; trenutno=0; nivovrije=0;
  poz=30;
}

// Pantalla de presentacion de turno (espera que el jugador presione disparo)
void mostrarPresentacionTurno() {
  display.clearDisplay();
  display.setFont(&FreeSans9pt7b);
  display.setTextColor(WHITE);
  display.setCursor(10, 18);
  if (turnoActual == 0) {
    display.println("JUGADOR 1");
  } else {
    display.println("JUGADOR 2");
  }
  display.setFont();
  display.setTextSize(1);
  display.setCursor(10, 28);
  display.println("Prepara tu turno");
  display.setCursor(10, 42);
  display.println("Presiona FUEGO");
  display.setCursor(10, 52);
  display.println("para comenzar");
  display.display();
}

// Pantalla de fin de turno (muestra score parcial y espera boton)
void mostrarFinTurno() {
  display.clearDisplay();
  display.setFont(&FreeSans9pt7b);
  display.setTextColor(WHITE);
  display.setCursor(5, 18);
  if (turnoActual == 0) {
    display.println("FIN J1");
  } else {
    display.println("FIN J2");
  }
  display.setFont();
  display.setTextSize(1);
  display.setCursor(5, 25);
  display.println("Puntos:");
  display.setCursor(55, 25);
  display.println(bodovi);
  display.setCursor(5, 35);
  display.println("Nivel:");
  display.setCursor(45, 35);
  display.println(nivo);
  display.setCursor(5, 50);
  display.println("Presiona FUEGO");
  display.display();
}

// Pantalla final con los puntajes de ambos jugadores y ganador
void mostrarPantallaFinal() {
  display.clearDisplay();
  display.setFont(&FreeSans9pt7b);
  display.setTextColor(WHITE);
  display.setCursor(5, 14);
  display.println("RESULTADO");
  display.setFont();
  display.setTextSize(1);
  display.setCursor(5, 22);
  display.println("J1:");
  display.setCursor(25, 22);
  display.println(scoreJ1);
  display.setCursor(5, 32);
  display.println("J2:");
  display.setCursor(25, 32);
  display.println(scoreJ2);
  display.setCursor(5, 46);
  if (scoreJ1 > scoreJ2) {
    display.println(">> GANA J1! <<");
  } else if (scoreJ2 > scoreJ1) {
    display.println(">> GANA J2! <<");
  } else {
    display.println(">> EMPATE! <<");
  }
  display.setCursor(5, 56);
  display.println("FUEGO=reiniciar");
  display.display();
}

void setup() {
  pinMode(PIN_DISPARO, INPUT_PULLUP);
  pinMode(PIN_ABAJO,   INPUT_PULLUP);
  pinMode(PIN_ARRIBA,  INPUT_PULLUP);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.display();
  display.clearDisplay();

  // Pantalla de bienvenida
  display.setTextSize(0);
  display.drawBitmap(6, 11, storm, 48, 48, 1);
  display.setFont(&FreeSans9pt7b);
  display.setTextColor(WHITE);
  display.setCursor(65, 14);
  display.println("xWing");
  display.setFont();
  display.setCursor(65, 17);
  display.setTextSize(0);
  display.println("vs");
  display.setCursor(0, 0);
  float voltaza = readVcc()/1000.0;
  display.println(voltaza);
  display.setFont(&FreeSans9pt7b);
  display.setCursor(65, 39);
  display.println("Death");
  display.setFont();
  display.setCursor(65, 42);
  display.println("star");
  display.setTextSize(0);
  display.setCursor(65, 55);
  display.println("2 Players");
  display.display();

  display.setFont();
  beep(a, 500); beep(a, 500); beep(a, 500);
  beep(f, 350); beep(cH, 150);
  beep(a, 500); beep(f, 350); beep(cH, 150); beep(a, 650);
  delay(500);

  // Iniciar en presentacion del Jugador 1
  turnoActual = 0;
  estadoTurno = 0;
  reiniciarJuego();
}

void loop() {

  // ============================================================
  // ESTADO 0: Pantalla de presentacion de turno
  // ============================================================
  if (estadoTurno == 0) {
    mostrarPresentacionTurno();
    // Espera a que se suelte el boton primero (debounce)
    while (digitalRead(PIN_DISPARO) == 0) { delay(10); }
    // Espera a que lo presionen
    while (digitalRead(PIN_DISPARO) != 0) { delay(10); }
    delay(200);
    reiniciarJuego();
    estadoTurno = 1; // pasar a jugar
    return;
  }

  // ============================================================
  // ESTADO 1: Jugando
  // ============================================================
  if (estadoTurno == 1) {

    if (go == 0) {
      display.clearDisplay();

      // Estrellas de fondo
      display.drawPixel(50,30,1); display.drawPixel(30,17,1);
      display.drawPixel(60,18,1); display.drawPixel(55,16,1);
      display.drawPixel(25,43,1); display.drawPixel(100,43,1);
      display.drawPixel(117,52,1); display.drawPixel(14,49,1);
      display.drawPixel(24,24,1); display.drawPixel(78,36,1);
      display.drawPixel(80,57,1); display.drawPixel(107,11,1);
      display.drawPixel(5,5,1);   display.drawPixel(8,7,1);
      display.drawPixel(70,12,1); display.drawPixel(10,56,1);
      display.drawPixel(70,25,1);

      if (poc == 0) {
        pocetno  = millis();
        odabrano = random(400, 1200);
        poc = 1;
      }
      trenutno = millis();

      // Subir de nivel cada 50 segundos
      if ((trenutno - nivovrije) > 50000) {
        nivovrije = trenutno;
        nivo++;
        brzina++;
        if (nivo % 2 == 0) { bkugle++; promjer--; }
        najmanja -= 50;
        najveca  -= 50;
      }

      // Disparos enemigos
      if ((odabrano + pocetno) < trenutno) {
        poc = 0;
        ispaljeno++;
        if (ispaljeno == 1) { rx=95;  ry=nep; }
        if (ispaljeno == 2) { rx2=95; ry2=nep; }
        if (ispaljeno == 3) { rx3=95; ry3=nep; }
        if (ispaljeno == 4) { rx4=95; ry4=nep; }
      }

      if (ispaljeno > 0) { display.drawCircle(rx,  ry,  2, 1); rx  -= brzina; }
      if (ispaljeno > 1) { display.drawCircle(rx2, ry2, 1, 1); rx2 -= brzina; }
      if (ispaljeno > 2) { display.drawCircle(rx3, ry3, 4, 1); rx3 -= brzina; }
      if (ispaljeno > 3) { display.drawCircle(rx4, ry4, 2, 1); rx4 -= brzina; }

      // Movimiento del jugador
      if (digitalRead(PIN_ARRIBA) == 0 && poz >= 2)  poz -= 2;
      if (digitalRead(PIN_ABAJO)  == 0 && poz <= 46) poz += 2;

      // Disparo jugador
      if (digitalRead(PIN_DISPARO) == 0 && postoji == 0) {
        postoji = 1;
        metx = 6;
        mety = poz + 8;
        tone(PIN_BUZZER, 1200, 20);
      }
      if (postoji == 1) {
        metx += 8;
        display.drawLine(metx, mety, metx+4, mety, 1);
      }

      display.drawBitmap(4, poz, dioda16, 16, 16, 1);
      display.fillCircle(centar, nep, promjer, 1);
      display.fillCircle(centar+2, nep+3, promjer/3, 0);

      // HUD
      display.setTextSize(1);
      display.setTextColor(WHITE);
      // Indicador de jugador actual
      display.setCursor(0, 0);
      if (turnoActual == 0) display.println("J1");
      else                  display.println("J2");

      display.setCursor(33, 0);  display.println("Vidas:");
      display.setCursor(68, 0);  display.println(zivoti);
      display.setCursor(43, 57); display.println("Pts:");
      display.setCursor(70, 57); display.println(bodovi);
      display.setCursor(110, 0); display.println("L:");
      display.setCursor(122, 0); display.println(nivo);

      display.display();

      if (metx > 128) postoji = 0;

      // Movimiento Death Star
      if (smjer == 0) nep += bkugle; else nep -= bkugle;
      if (nep >= (64-promjer)) smjer = 1;
      if (nep <= promjer)      smjer = 0;

      // Colision bala jugador con Death Star
      if (mety >= nep-promjer && mety <= nep+promjer)
        if (metx > (centar-promjer) && metx < (centar+promjer)) {
          metx = -20;
          tone(PIN_BUZZER, 500, 20);
          bodovi++;
          postoji = 0;
        }

      int pozicija = poz + 8;

      // Colisiones balas enemigas con nave
      if (ry  >= pozicija-8 && ry  <= pozicija+8 && rx  < 12 && rx  > 4) {
        rx=95; ry=-50; tone(PIN_BUZZER,100,100); zivoti--;
      }
      if (ry2 >= pozicija-8 && ry2 <= pozicija+8 && rx2 < 12 && rx2 > 4) {
        rx2=-50; ry2=-50; tone(PIN_BUZZER,100,100); zivoti--;
      }
      if (ry3 >= pozicija-8 && ry3 <= pozicija+8 && rx3 < 12 && rx3 > 4) {
        rx3=-50; ry3=-50; tone(PIN_BUZZER,100,100); zivoti--;
      }
      if (ry4 >= pozicija-8 && ry4 <= pozicija+8 && rx4 < 12 && rx4 > 4) {
        rx4=200; ry4=-50; ispaljeno=0; tone(PIN_BUZZER,100,100); zivoti--;
      }

      if (rx4 < 1) { ispaljeno=0; rx4=200; }

      if (zivoti == 0) go = 1;
    }

    // ---- Fin de vida ----
    if (go == 1) {
      tone(PIN_BUZZER, 200, 300); delay(300);
      tone(PIN_BUZZER, 250, 200); delay(200);
      tone(PIN_BUZZER, 300, 300); delay(300);

      // Guardar puntaje del turno actual
      if (turnoActual == 0) scoreJ1 = bodovi;
      else                  scoreJ2 = bodovi;

      estadoTurno = 2; // pasar a pantalla de fin de turno
    }
  }

  // ============================================================
  // ESTADO 2: Fin de turno o fin del juego
  // ============================================================
  if (estadoTurno == 2) {

    if (turnoActual == 0) {
      // Fin del turno del Jugador 1 -> mostrar su score y pasar al J2
      mostrarFinTurno();
      while (digitalRead(PIN_DISPARO) == 0) { delay(10); }
      while (digitalRead(PIN_DISPARO) != 0) { delay(10); }
      delay(200);

      // Melodia de transicion
      tone(PIN_BUZZER, 280, 300); delay(300);
      tone(PIN_BUZZER, 350, 200); delay(200);
      tone(PIN_BUZZER, 470, 300); delay(300);

      turnoActual = 1;  // ahora juega el Jugador 2
      estadoTurno = 0;  // volver a pantalla de presentacion

    } else {
      // Fin del turno del Jugador 2 -> mostrar pantalla final
      mostrarPantallaFinal();

      while (digitalRead(PIN_DISPARO) == 0) { delay(10); }
      while (digitalRead(PIN_DISPARO) != 0) { delay(10); }
      delay(200);

      // Melodia de reinicio
      tone(PIN_BUZZER, 280, 300); delay(300);
      tone(PIN_BUZZER, 250, 200); delay(200);
      tone(PIN_BUZZER, 370, 300); delay(300);

      // Reiniciar todo para nueva partida multijugador
      scoreJ1 = 0;
      scoreJ2 = 0;
      turnoActual = 0;
      estadoTurno = 0;
    }
  }
}