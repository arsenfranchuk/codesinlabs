const int PIN_DIR = 2;
const int PIN_STOP = A0;

const int LATCH_PIN = 12;
const int CLK_PIN = 4;
const int ENABLE_PIN = 7;
const int DATA_PIN = 8;

const int NUM_MOTORS = 4;
const int START_I = 0;

const int PWM_PINS[NUM_MOTORS] = {11, 3, 6, 5};
const byte BITS_A[NUM_MOTORS] = {2, 1, 5, 0};
const byte BITS_B[NUM_MOTORS] = {3, 4, 7, 6};

const int DIR_STOP = 0;
const int DIR_FWD = 1;
const int DIR_BACK = -1;

const int RUN_SPEED = 101;
const int ZERO_SPEED = 0;
const int STEP_DELAY = 250;

const byte REG_ZERO = 0;

byte regBits = REG_ZERO;

void setupPins()
{
  pinMode(PIN_DIR, INPUT);
  pinMode(PIN_STOP, INPUT);

  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLK_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(DATA_PIN, OUTPUT);

  for (int m = START_I; m < NUM_MOTORS; m++)
  {
    pinMode(PWM_PINS[m], OUTPUT);
  }

  digitalWrite(LATCH_PIN, LOW);
  digitalWrite(CLK_PIN, LOW);
  digitalWrite(DATA_PIN, LOW);
  digitalWrite(ENABLE_PIN, LOW);
}

void sendToReg(byte data)
{
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLK_PIN, MSBFIRST, data);
  digitalWrite(LATCH_PIN, HIGH);
}

void setMotorsDir(int dir)
{
  for (int m = START_I; m < NUM_MOTORS; m++)
  {
    bitWrite(regBits, BITS_A[m], dir == DIR_FWD);
    bitWrite(regBits, BITS_B[m], dir == DIR_BACK);
  }

  sendToReg(regBits);
}

void setMotorsSpeed(int spd)
{
  for (int m = START_I; m < NUM_MOTORS; m++)
  {
    analogWrite(PWM_PINS[m], spd);
  }
}

int getDir()
{
  if (digitalRead(PIN_STOP) == HIGH) return DIR_STOP;
  return (digitalRead(PIN_DIR) == HIGH) ? DIR_FWD : DIR_BACK;
}

void runMotors(int dir)
{
  setMotorsDir(dir);
  int spd = (dir == DIR_STOP) ? ZERO_SPEED : RUN_SPEED;
  setMotorsSpeed(spd);
}

void setup()
{
  setupPins();
  runMotors(DIR_STOP);
}

void loop()
{
  int dir = getDir();
  runMotors(dir);
  delay(STEP_DELAY);
}
