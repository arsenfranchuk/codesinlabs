#include <Servo.h>

const int MOTOR_PIN = 10;
const int NUM_PINS = 8;
const int INPUT_PINS[NUM_PINS] = {2, 3, 4, 5, 6, 7, 8, 9};
const int ON_LEVEL = LOW;

const int START_IDX = 0;
const int POS_MIN = 0;
const int POS_MAX = 7;
const int EMPTY_POS = -1;

const float ANGLE_START = 0.0;
const float ANGLE_END = 180.0;
const float ANGLE_STEP = (ANGLE_END - ANGLE_START) / (POS_MAX - POS_MIN);

const int BAUD_RATE = 9600;
const int CHECK_DELAY = 50;

Servo myServo;
int prevPos = EMPTY_POS;

void setupInputs()
{
  for (int k = START_IDX; k < NUM_PINS; k++)
  {
    pinMode(INPUT_PINS[k], INPUT);
  }
}

void setupMotor()
{
  myServo.attach(MOTOR_PIN);
}

int getActivePin()
{
  for (int k = START_IDX; k < NUM_PINS; k++)
  {
    if (digitalRead(INPUT_PINS[k]) == ON_LEVEL)
    {
      return k;
    }
  }

  return EMPTY_POS;
}

int posToAngle(int pos)
{
  int clampedPos = constrain(pos, POS_MIN, POS_MAX);
  return round(clampedPos * ANGLE_STEP) + ANGLE_START;
}

void moveServo(int pos)
{
  int deg = posToAngle(pos);
  myServo.write(deg);
}

void showPos(int pos)
{
  Serial.println(pos);
}

void setup()
{
  setupInputs();
  setupMotor();
  Serial.begin(BAUD_RATE);
}

void loop()
{
  int curPos = getActivePin();

  if (curPos != EMPTY_POS && curPos != prevPos)
  {
    moveServo(curPos);
    showPos(curPos);
    prevPos = curPos;
  }

  delay(CHECK_DELAY);
}
