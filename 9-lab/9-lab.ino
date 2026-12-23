#include <SPI.h>
#include <LiquidCrystal.h>

const int PIN_RS = 7;
const int PIN_E = 6;
const int PIN_D4 = 5;
const int PIN_D5 = 4;
const int PIN_D6 = 3;
const int PIN_D7 = 2;
const int CS_PIN = 10;

const unsigned long SPI_SPEED = 1000000UL;
const int SPI_CFG_MODE = SPI_MODE0;

const int MIN_VAL = 0;
const int MAX_VAL = 20;
const int VAL_STEP = 1;

const int SCREEN_COLS = 16;
const int SCREEN_ROWS = 2;
const int COL_START = 0;
const int ROW_TOP = 0;
const int ROW_BOTTOM = 1;

const int WAIT_MS = 500;

LiquidCrystal display(
  PIN_RS,
  PIN_E,
  PIN_D4,
  PIN_D5,
  PIN_D6,
  PIN_D7
);

int contrastVal = MIN_VAL;
int contrastDir = VAL_STEP;

void setupCsPin()
{
  pinMode(CS_PIN, OUTPUT);
  digitalWrite(CS_PIN, HIGH);
}

void setupSpi()
{
  SPI.begin();
}

void setupScreen()
{
  display.begin(SCREEN_COLS, SCREEN_ROWS);
  display.clear();
}

void printHeader()
{
  display.setCursor(COL_START, ROW_TOP);
  display.print("SPI Lab LCD 1602");
}

void writeContrast(byte level)
{
  SPI.beginTransaction(SPISettings(SPI_SPEED, MSBFIRST, SPI_CFG_MODE));
  digitalWrite(CS_PIN, LOW);
  SPI.transfer(level);
  digitalWrite(CS_PIN, HIGH);
  SPI.endTransaction();
}

void printContrast(byte level)
{
  display.setCursor(COL_START, ROW_BOTTOM);
  display.print("Contrast: ");
  display.print(level);
  display.print("   ");
}

void nextContrast()
{
  contrastVal += contrastDir;
}

void limitContrast()
{
  contrastVal = constrain(contrastVal, MIN_VAL, MAX_VAL);
}

void checkDir()
{
  if (contrastVal == MAX_VAL)
  {
    contrastDir = -VAL_STEP;
  }

  if (contrastVal == MIN_VAL)
  {
    contrastDir = VAL_STEP;
  }
}

void setup()
{
  setupCsPin();
  setupSpi();
  setupScreen();
  printHeader();
}

void loop()
{
  writeContrast(contrastVal);
  printContrast(contrastVal);
  nextContrast();
  limitContrast();
  checkDir();
  delay(WAIT_MS);
}
