const int PIN_SER_DATA = 2;
const int PIN_RCLK_LATCH = 3;
const int PIN_SRCLK = 4;

const int GRID_DIM = 8;
const int START_POS = 0;
const int HIGHEST_BIT = 7;
const int LOWEST_BIT = 0;

const int MID_COLUMN = 3;
const int MID_ROW = 3;
const int FRAME_PAUSE_MS = 120;

const byte SINGLE_BIT = 0b00000001;
const byte ROWS_DISABLED = 0b00000000;
const byte COLS_DISABLED = 0b11111111;

void configureOutputs()
{
  pinMode(PIN_SER_DATA, OUTPUT);
  pinMode(PIN_RCLK_LATCH, OUTPUT);
  pinMode(PIN_SRCLK, OUTPUT);

  digitalWrite(PIN_SER_DATA, LOW);
  digitalWrite(PIN_RCLK_LATCH, LOW);
  digitalWrite(PIN_SRCLK, LOW);
}

void shiftOutByte(byte dataByte)
{
  for (int bitPos = HIGHEST_BIT; bitPos >= LOWEST_BIT; --bitPos)
  {
    digitalWrite(PIN_SER_DATA, (dataByte >> bitPos) & SINGLE_BIT);
    digitalWrite(PIN_SRCLK, HIGH);
    digitalWrite(PIN_SRCLK, LOW);
  }
}

void pulseStorageClock()
{
  digitalWrite(PIN_RCLK_LATCH, HIGH);
  digitalWrite(PIN_RCLK_LATCH, LOW);
}

void resetDisplay()
{
  shiftOutByte(ROWS_DISABLED);
  shiftOutByte(COLS_DISABLED);
  pulseStorageClock();
}

void lightPixel(int y, int x)
{
  byte rowBits = SINGLE_BIT << y;
  byte colBits = ~(SINGLE_BIT << x);

  shiftOutByte(rowBits);
  shiftOutByte(colBits);
  pulseStorageClock();
}

void sweepColumn()
{
  for (int r = START_POS; r < GRID_DIM; ++r)
  {
    lightPixel(r, MID_COLUMN);
    delay(FRAME_PAUSE_MS);
  }
}

void sweepRow()
{
  for (int c = START_POS; c < GRID_DIM; ++c)
  {
    lightPixel(MID_ROW, c);
    delay(FRAME_PAUSE_MS);
  }
}

void setup()
{
  configureOutputs();
  resetDisplay();
}

void loop()
{
  sweepColumn();
  sweepRow();
}
