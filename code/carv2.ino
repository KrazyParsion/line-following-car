// motorR  
const int ENR_PIN = 10; //PWM
const int IN1_PIN = 7;
const int IN2_PIN = 6;

// motorL
const int ENL_PIN = 9; //PWM
const int IN3_PIN = 5;
const int IN4_PIN = 4;

//IR sensors
const int rSensor = A0;
const int lSensor = A1;

// current values
bool rSensorValue; 
bool lSensorValue;

// previous values  to detect changes
int lastLSensorValue = 0;
int lastRSensorValue = 0;

// no longer needed in the current code
// long lastTime = 0;
// int counter = 0;


//two photoresisters
//when one increases and one decreases, we need to turn

// byte Speed = 0;


//speed settings for the wheels, some testing notes on the side
byte speedLimitR = 50; //works for 67
byte speedLimitL = 50; //67
byte turningSpeedR = 130;
byte turningSpeedL = 130; //180 and 200 worked before, 
byte addSpeed = -25; //currently -25, - is turning forward -> allows the car to turn slightly forward so that it can waggle it way through a corner
// int delay1 = 50;

//delay so that it turns atleast a little and prevents getting stuck
int delay2 = 10;//30
// int direction = 0;

// unsigned long time = 0;

// structure for a motor, I don't really know why i have this, but it was in the example code I saw -> same as a class in Python
struct Motor{
  int enable;
  int inpinx;
  int inpiny;
  // byte speed = 0;
};

Motor motorR, motorL; // initializes two Motor s

void sendToMotor(Motor &m, int enable, int p1, int p2) {
  //sends the pins of the inputs to complete motorR and motorL
  m.enable = enable;
  m.inpinx = p1;
  m.inpiny = p2;
}

void dirForward(Motor &m) {
  //makes the wheel rotate forwards, input -> struct Motor -> pins
  digitalWrite(m.inpinx, HIGH);
  digitalWrite(m.inpiny, LOW);
}

void dirReverse(Motor &m) {
  //makes the wheel rotate backwards, input -> struct Motor -> pins
  digitalWrite(m.inpinx, LOW);
  digitalWrite(m.inpiny, HIGH);
}

void turnStraight(){
  //turn straight by going forward with both
  dirForward(motorL);
  dirForward(motorR);
}

void turnBack() {
  //turn back by going reverse with both
  dirReverse(motorL);
  dirReverse(motorR);
}

void turnRight() {
  //turn right by going forward with the left wheel while going back with the right wheel
  dirForward(motorL);
  dirReverse(motorR);
}

void turnLeft() {
  //turn left by going forward with the right wheel while going back with the left wheel
  dirForward(motorR);
  dirReverse(motorL);  
}

void speed(Motor &m, byte speed) {
  //changes the speed of the wheel
  analogWrite(m.enable, speed);
}

void setup() {
  //sensors
  pinMode(lSensor, INPUT);
  pinMode(rSensor, INPUT);

  //right and left motor pins
  pinMode(ENR_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);
  pinMode(ENL_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);

  //creates motorR and motorL
  sendToMotor(motorR, ENR_PIN, IN1_PIN, IN2_PIN);
  sendToMotor(motorL, ENL_PIN, IN3_PIN, IN4_PIN);
  dirForward(motorR);
  dirForward(motorL);
  speed(motorR, speedLimitR);
  speed(motorL, speedLimitL);

  //used for diagnostics
  // Serial.begin(9600);
  //make the frequency for the PWM faster for better control at lower speeds
  // TCCR0B = TCCR0B & B11111000 | B00000010;
}

void loop() {
  //reads the sensors
  //1 is black, 0 is white
  lSensorValue = digitalRead(lSensor);
  rSensorValue = digitalRead(rSensor);


  //algorithm to follow the line
  if (lastLSensorValue == lSensorValue && lastRSensorValue == rSensorValue) {
    // if no sensor values changed
    if (rSensorValue == 1 && lSensorValue == 0) {
      // if R on line then turn right
      speed(motorL, turningSpeedL);
      speed(motorR, turningSpeedR);
      // turnBack();
      // delay(delay1);
      turnRight();
      // delay(delay1);
      // delay(delay2);
    }
    else if (rSensorValue == 0 && lSensorValue == 1) {
      // if L on line then turn left
      speed(motorL, turningSpeedL);
      speed(motorR, turningSpeedR);
      // turnBack();
      // delay(delay1);
      turnLeft();
      // delay(delay2);
      // delay(delay2);
    }
    // else if (lSensorValue == 0 && rSensorValue == 0) {
    //   // when both on white, go forward
    //   speed(motorL, speedLimitL);
    //   speed(motorR, speedLimitR);
    //   turnStraight();

    //   // Serial.println("straight");
    // }
    // else if (rSensorValue == 1 && lSensorValue == 1) {
    //   turnBack();
    // }
    // else if (rSensorValue == 0 && lSensorValue == 0) {
    //   speed(motorL, 0);
    //   speed(motorR, 0);
    //   delay(20);
    //   speed(motorL, speedLimitL);
    //   speed(motorR, speedLimitR);
    //   delay(80);
    // }
  }
  else {
    // if (lastLSensorValue == 0 && lastRSensorValue == 0 && lSensorValue == 1 && rSensorValue == 0) {

    // }
   if (lastLSensorValue == 0 && lSensorValue == 1) { //&& rSensorValue == 0
      //white -> black on left, white on right, turn left
      speed(motorL, turningSpeedL + addSpeed);
      speed(motorR, turningSpeedR);
      // turnStraight();
      // delay(delay1);
      turnLeft();
      delay(delay2);
      // Serial.println("left");
    }
    else if (lastRSensorValue == 0 && rSensorValue == 1) {
      //white -> black on right, white on left, turn right
      speed(motorL, turningSpeedL);
      speed(motorR, turningSpeedR + addSpeed);
      // turnStraight();
      // delay(delay1);
      turnRight();
      delay(delay2);
      // Serial.println("right");
    }
    else if (lastLSensorValue == 0 && lSensorValue == 1 && rSensorValue == 1) {
      //white -> black on left, black on right, turn right
      speed(motorL, turningSpeedL);
      speed(motorR, turningSpeedR + addSpeed);
      // turnStraight();
      // delay(delay1);
      turnRight();
      delay(delay2);
      // Serial.println("right");
    }
    else if (lastRSensorValue == 0 && rSensorValue == 1 && lSensorValue == 1) {
      //white -> black on right, black on left, turn left
      speed(motorL, turningSpeedL + addSpeed);
      speed(motorR, turningSpeedR);
      // turnStraight();
      // delay(delay1);
      turnLeft();
      delay(delay2);
      // Serial.println("left");
    }
    else if (lSensorValue == 0 && rSensorValue == 0) {
      // when both on white, go forward
      speed(motorL, speedLimitL);
      speed(motorR, speedLimitR);
      turnStraight();

      // Serial.println("straight");
    }
    else {
      //when something else happens, go back a little
      speed(motorL, speedLimitL);
      speed(motorR, speedLimitR);
      // turnBack();
      // Serial.println("back");
    }
  }

  // updates sensorvalues
  lastLSensorValue = lSensorValue;
  lastRSensorValue = rSensorValue;
  //updates the previous state
  // if (time - millis() >= 20) {
  //   time = millis();
  //   lastLSensorValue = lSensorValue;
  //   lastRSensorValue = rSensorValue;
  // }
}