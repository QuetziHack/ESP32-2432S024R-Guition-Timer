/*
 * ESP32-2432S024R-Guition-Timer
 * -------------------------------------------------------------------------
 * Copyright (C) 2025 QuetziHack
 * * Este programa es software libre: puedes redistribuirlo y/o modificarlo 
 * bajo los términos de la Licencia Pública General de GNU según es publicada 
 * por la Free Software Foundation, bien de la versión 3 de la Licencia, o 
 * (a tu elección) cualquier versión posterior.
 *
 * Este programa se distribuye con la esperanza de que sea útil, pero 
 * SIN NINGUNA GARANTÍA; incluso sin la garantía mercantil implícita 
 * o aptitud para un propósito determinado. Consulte la Licencia Pública 
 * General de GNU para más detalles.
 * -------------------------------------------------------------------------
 */

#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

#define TOUCH_CS   33
#define TOUCH_IRQ  36
#define TOUCH_CLK  14
#define TOUCH_MISO 12
#define TOUCH_MOSI 13
#define TFT_BL     27

TFT_eSPI tft = TFT_eSPI();
SPIClass touchSPI = SPIClass(HSPI);
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

unsigned long tInicio = 0, tAcumulado = 0;
bool activo = false;
bool dedoPuesto = false;
bool listoParaArrancar = false;

void dibujarBoton() {
  tft.fillRoundRect(80, 190, 160, 40, 8, TFT_DARKGREY);
  tft.drawRoundRect(80, 190, 160, 40, 8, TFT_WHITE);
  tft.setTextColor(TFT_WHITE);
  tft.drawCentreString("RESET", 160, 202, 2);
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  touchSPI.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
  ts.begin(touchSPI);
  ts.setRotation(1);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawCentreString("MODO PRO COMPETICION", 160, 10, 2);
  dibujarBoton();
}

void loop() {
  bool tocandoAhora = ts.touched();
  
  if (tocandoAhora) {
    if (!dedoPuesto) { // Momento justo del contacto
      TS_Point p = ts.getPoint();
      int y = map(p.y, 200, 3800, 0, 240);

      if (y > 180) { // ZONA RESET
        activo = false;
        tInicio = 0;
        tAcumulado = 0;
        listoParaArrancar = false;
        tft.fillRect(0, 70, 320, 110, TFT_BLACK);
      } 
      else if (activo) { // SI ESTÁ CORRIENDO -> DETENER AL INSTANTE
        activo = false;
        tAcumulado = millis() - tInicio;
        listoParaArrancar = false; // Evita que arranque al soltar este toque
        tft.fillRect(0, 70, 320, 110, TFT_BLACK);
      } 
      else if (!activo && tAcumulado == 0) { // SI ESTÁ EN CERO -> PREPARAR
        listoParaArrancar = true;
      }
      else if (!activo && tAcumulado > 0) { // SI ESTÁ PAUSADO -> PREPARAR PARA REANUDAR
        listoParaArrancar = true;
      }
      dedoPuesto = true;
    }
  } else {
    // AL SOLTAR EL DEDO
    if (dedoPuesto && listoParaArrancar) {
      activo = true;
      tInicio = millis() - tAcumulado;
      tft.fillRect(0, 70, 320, 110, TFT_BLACK);
    }
    dedoPuesto = false;
    listoParaArrancar = false;
  }

  // Refresco de pantalla
  static unsigned long ultimoRefresco = 0;
  if (millis() - ultimoRefresco > 15) {
    ultimoRefresco = millis();
    
    unsigned long t = activo ? (millis() - tInicio) : tAcumulado;
    int min = (t / 60000) % 60;
    int seg = (t / 1000) % 60;
    int mil = (t % 1000) / 10;

    char buf[20];
    sprintf(buf, "%02d:%02d.%02d", min, seg, mil);
    
    if (tocandoAhora && listoParaArrancar) tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    else tft.setTextColor(activo ? TFT_GREEN : TFT_RED, TFT_BLACK);
    
    tft.drawCentreString(buf, 160, 80, 7);
  }
}