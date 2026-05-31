/*
Avoid Rain Hit 

***
Hardware Requirement: 
TFT LCD ST7735S, Analog Joystick, & UNO
***

1. Wire Connection TFT + UNO
ST7735 Pin	Arduino Pin
VCC	        5V or 3.3V
GND	        GND
CS	        D10
RST	        D9
DC (A0)	D8
SDA (MOSI)	D11
SCK	        D13
2. Wiring for Analog Joystick + Arduino Uno
Joystick Pin	Arduino Uno Pin	Function
VCC	            5V	            Power supply
GND	            GND	            Ground
VRx	            A0	            Horizontal analog input
VRy	            A1	            Vertical analog input
SW	            D2 (optional)	Button (digital read)
*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS   10
#define TFT_RST  9
#define TFT_DC   8

#define JOY_X A0

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Player properties
int playerX;
const int playerY = 110;
const int playerW = 12;
const int playerH = 6;

// Raindrops
#define MAX_DROPS 8
int dropX[MAX_DROPS];
int dropY[MAX_DROPS];

void setup() {
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  randomSeed(analogRead(A1)); // Seed from unused analog

  playerX = tft.width() / 2 - playerW / 2;

  for (int i = 0; i < MAX_DROPS; i++) {
    dropX[i] = random(0, tft.width());
    dropY[i] = random(-40, 0);
  }
}

void drawPlayer(int x, int y, uint16_t color) {
  tft.fillRect(x, y, playerW, playerH, color);
}

void drawDrop(int x, int y, uint16_t color) {
  tft.fillRect(x, y, 2, 5, color);
}

void loop() {
  // Erase previous frame
  drawPlayer(playerX, playerY, ST77XX_BLACK);
  for (int i = 0; i < MAX_DROPS; i++) {
    drawDrop(dropX[i], dropY[i], ST77XX_BLACK);
  }

  // Joystick control
  int xVal = analogRead(JOY_X);
  if (xVal < 400 && playerX > 0) playerX -= 2;
  if (xVal > 600 && playerX < tft.width() - playerW) playerX += 2;

  // Update and redraw drops
  for (int i = 0; i < MAX_DROPS; i++) {
    dropY[i] += 3;

    if (dropY[i] > tft.height()) {
      dropY[i] = random(-40, 0);
      dropX[i] = random(0, tft.width());
    }

    // Collision detection
    if (dropX[i] + 2 > playerX && dropX[i] < playerX + playerW &&
        dropY[i] + 5 > playerY && dropY[i] < playerY + playerH) {
      // Hit detected
      tft.fillScreen(ST77XX_RED);
      tft.setTextColor(ST77XX_WHITE);
      tft.setTextSize(2);
      tft.setCursor(20, 60);
      tft.print("HIT!");
      delay(1500);
      setup();  // Restart game
      return;
    }
  }

  // Draw updated frame
  drawPlayer(playerX, playerY, ST77XX_GREEN);
  for (int i = 0; i < MAX_DROPS; i++) {
    drawDrop(dropX[i], dropY[i], ST77XX_BLUE);
  }

  delay(40);
}
