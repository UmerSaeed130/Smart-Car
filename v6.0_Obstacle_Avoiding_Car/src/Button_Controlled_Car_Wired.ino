// FUNCTIONS PROTOTYPING
int CapMotorSpeed(int speed); 
void MotorDirection(bool FR1, bool FR2, bool FL1, bool FL2, bool RR1, bool RR2, bool RL1, bool RL2);
void MotorSpeed(int FR, int FL, int RR, int RL);
void MoveForward(); 
void MoveReverse();
void MoveLeft();
void MoveRight(); 
void Stop();

// VARIABLES DECLARATION

// Button Pins
int btnForward = 21;   // Forward Button
int btnReverse = 15; // Reverse Button
int btnLeft = 22;   // Left Button
int btnRight = 13;   // Right Button
int btnHorn = 0;    // Horn Button
int pinBuzzer = 12;

// To store Button Values
int btnForwardState;
int btnReverseState;
int btnLeftState;
int btnRightState;
int btnHornState;
int buzzerState;

// Motors Pins
int frontRightDir1 = 16;
int frontRightDir2 = 17;
int frontLeftDir1 = 5;
int frontLeftDir2 = 18;
int rearRightDir1 = 25;
int rearRightDir2 = 23;
int rearLeftDir1 = 27;
int rearLeftDir2 = 26;
// Motors speed control pins (PWM pins)
int pwmfrontRight = 4;
int pwmfrontLeft = 19;
int pwmRearRight = 32;
int pwmRearLeft = 14;

// To hold motors speed values
// Motors speed control pins (PWM pins)
int speedFrontRight = 0;
int speedFrontLeft = 0;
int speedRearRight = 0;
int speedRearLeft = 0;

// PWM Setup
const int pwmFreq = 5000;
const int pwmRes = 8; // 8 bits (meaning there will be values in bw 0-255)
const int pwmChFrontRight = 0;
const int pwmChRearRight = 1;
const int pwmChFrontLeft = 2;
const int pwmChRearLeft = 3;
const int pwmChBuzzer = 4; 

// Delays
int cycleDelay = 10;        // Delay between each main loop cycle 
int delayPerButPress = 30;   // Delay after handling each button press 

void setup()
{
  Serial.begin(115200);

  // Setting buttons pins for input
  pinMode(btnForward,INPUT_PULLUP);
  pinMode(btnReverse,INPUT_PULLUP);
  pinMode(btnLeft,INPUT_PULLUP);
  pinMode(btnRight,INPUT_PULLUP);
  pinMode(btnHorn,INPUT_PULLUP);
  pinMode(pinBuzzer, OUTPUT);

// FOR ARDUINO UNO!!! For ESP32, we just write INPUT_PULLUP with the pinMode. 
  // //Setting buttons high to activate internal resistors
  // digitalWrite(FobtnRight,HIGH);
  // digitalWrite(btnReverse,HIGH);
  // digitalWrite(btnLeft,HIGH);
  // digitalWrite(btnRight,HIGH);

  // Motors Definition
  pinMode(frontRightDir1, OUTPUT);
  pinMode(frontRightDir2, OUTPUT);
  pinMode(frontLeftDir1, OUTPUT);
  pinMode(frontLeftDir2, OUTPUT);
  pinMode(rearRightDir1, OUTPUT);
  pinMode(rearRightDir2, OUTPUT);
  pinMode(rearLeftDir1, OUTPUT);
  pinMode(rearLeftDir2, OUTPUT);

  // PWM setup for speed control
  ledcSetup(pwmChFrontRight, pwmFreq, pwmRes);
  ledcAttachPin(pwmfrontRight, pwmChFrontRight);
  ledcSetup(pwmChFrontLeft, pwmFreq, pwmRes);
  ledcAttachPin(pwmfrontLeft, pwmChFrontLeft);
  ledcSetup(pwmChRearRight, pwmFreq, pwmRes);
  ledcAttachPin(pwmRearRight, pwmChRearRight);
  ledcSetup(pwmChRearLeft, pwmFreq, pwmRes);
  ledcAttachPin(pwmRearLeft, pwmChRearLeft);

  // PWM setup for Buzzer
  ledcSetup(pwmChBuzzer, 2000, 8); 
  ledcAttachPin(pinBuzzer, pwmChBuzzer);
}

void loop() 
{
  // Reading the buttons state
  btnForwardState = digitalRead(btnForward);
  btnReverseState = digitalRead(btnReverse);
  btnLeftState = digitalRead(btnLeft);
  btnRightState = digitalRead(btnRight);
  btnHornState = digitalRead(btnHorn);

  // BUTTONS TESTING

  // Serial.print("Left Button: ");
  // Serial.print(btnLeftState);
  // Serial.print(", Forward Button: ");
  // Serial.print(btnForwardState);
  // Serial.print(", Reverse Button: ");
  // Serial.print(btnReverseState);
  // Serial.print(", Right Button: ");
  // Serial.print(btnRightState);
  // Serial.print(", Horn Button: ");
  // Serial.println(btnHornState);

  // Serial.print("Front Left Speed: ");
  // Serial.print(speedFrontLeft);
  // Serial.print(", Front Right Speed: ");
  // Serial.print(speedFrontRight);
  // Serial.print(", Rear Left Speed: ");
  // Serial.print(speedRearLeft);
  // Serial.print(", Rear Right Speed: ");
  // Serial.println(speedRearRight);

  // Applying bounds to motors
  speedFrontRight = CapMotorSpeed(speedFrontRight);
  speedFrontLeft  = CapMotorSpeed(speedFrontLeft);
  speedRearRight  = CapMotorSpeed(speedRearRight);
  speedRearLeft   = CapMotorSpeed(speedRearLeft);

  // Car-like Horn
  if (digitalRead(btnHorn) == 0) 
  {
    Horn();
  } 
  else 
  {
    ledcWriteTone(pwmChBuzzer, 0);
  }

  // MOVEMENT
  if (btnForwardState == 0) 
  {
    MoveForward();
  }
  else if (btnReverseState == 0) 
  {
    MoveReverse();
  } 
  else if (btnLeftState == 0) 
  {
    MoveLeft();
  } 
  else if (btnRightState == 0) 
  {
    MoveRight();
  }
  else 
  {
    Stop();
  }

  delay(cycleDelay);
}

int CapMotorSpeed(int speed) 
{
  if (speed > 255) return 255;
  if (speed < -255) return -255;

  // Snap to 100 if it's just starting
  if (speed == 10 || speed == -10) return (speed > 0) ? 100 : -100;

  // Snap back to 0 if slowing down
  if (abs(speed) >= 90 && abs(speed) <= 95) return 0;

  // keep speed between -255 and 255
  return constrain(speed, -255, 255);
}

void MotorDirection(bool FR1, bool FR2, bool FL1, bool FL2, bool RR1, bool RR2, bool RL1, bool RL2)
{
  digitalWrite(frontRightDir1, FR1);
  digitalWrite(frontRightDir2, FR2);
  digitalWrite(frontLeftDir1,  FL1);
  digitalWrite(frontLeftDir2,  FL2);
  digitalWrite(rearRightDir1,  RR1);
  digitalWrite(rearRightDir2,  RR2);
  digitalWrite(rearLeftDir1,   RL1);
  digitalWrite(rearLeftDir2,   RL2);
}

void MotorSpeed(int FR, int FL, int RR, int RL)
{
  FR = CapMotorSpeed(FR);
  FL = CapMotorSpeed(FL);
  RR = CapMotorSpeed(RR);
  RL = CapMotorSpeed(RL);

  ledcWrite(pwmChFrontRight, abs(FR));
  ledcWrite(pwmChFrontLeft,  abs(FL));
  ledcWrite(pwmChRearRight,  abs(RR));
  ledcWrite(pwmChRearLeft,   abs(RL));
}

void Horn()
{
  for (int i = 1000; i <= 1200; i += 10)
  {
    ledcWriteTone(pwmChBuzzer, i);
    delay(2);
  }
}

void MoveForward() 
{
  MotorDirection(LOW, HIGH, HIGH, LOW, HIGH, LOW, HIGH, LOW);
  MotorSpeed(speedFrontRight, speedFrontLeft, speedRearRight, speedRearLeft);
  speedFrontRight += 10;
  speedFrontLeft  += 10;
  speedRearRight  += 10;
  speedRearLeft   += 10;
  delay(delayPerButPress);
}

void MoveReverse() 
{
  MotorDirection(HIGH, LOW, LOW, HIGH, LOW, HIGH, LOW, HIGH);
  MotorSpeed(speedFrontRight, speedFrontLeft, speedRearRight, speedRearLeft);
  speedFrontRight -= 10;
  speedFrontLeft  -= 10;
  speedRearRight  -= 10;
  speedRearLeft   -= 10;
  delay(delayPerButPress);
}

void MoveLeft() 
{
  MotorDirection(LOW, HIGH, LOW, LOW, HIGH, LOW, LOW, LOW);
  MotorSpeed(speedFrontRight, 0, speedRearRight, 0);
  delay(delayPerButPress);
}

void MoveRight()
{
  MotorDirection(LOW, LOW, HIGH, LOW, LOW, LOW, HIGH, LOW);
  MotorSpeed(0, speedFrontLeft, 0, speedRearLeft);
  delay(delayPerButPress);
  
}

void Stop()
{
  MotorDirection(LOW, LOW, LOW, LOW, LOW, LOW, LOW, LOW);
  MotorSpeed(0, 0, 0, 0);
  delay(delayPerButPress);
}