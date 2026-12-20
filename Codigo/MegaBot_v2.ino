/*Pin usage with the Motorshield
---------------------------------------
Analog pins: not used at all...
A0 ... A5 are still available...
They all can also be used as digital pins.
Also, I2C (A4 = SDA and A5 = SCL) can be used.
These pins have a breadboard area on the shield.
Digital pins: used: 3,4,5,6,7,8,9,10,11,12
Pin 9 and 10 are only used for the servo motors.
Already in use: 0 (RX) and 1 (TX).
Unused: 2,13
Pin 2 has an soldering hole on the board, easy to connect a wire.
Pin 13 is also connected to the system led.
I2C is possible, but SPI is not possible since those pins are used.
*/
#include <AFMotor.h>
AF_DCMotor m1(1);
AF_DCMotor m2(2);
String path;
int mode = 0;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  for (int i = 14; i < 20; i++) {
    pinMode(i, INPUT);
  }
  pinMode(2, INPUT);
  m1.setSpeed(255);
  m2.setSpeed(255);
}

void loop() {
// mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0 //mode-0
if(digitalRead(2) == 0)
{
    for (int i = 14; i < 20; i++) {
    Serial.print("pin");
    Serial.print("i");
    Serial.print(" ** ");
    Serial.println(digitalRead(i));
  }
  // SENSOR POSITION
  //                       16
  //14     15                               18       19
  //                       17
  if (!digitalRead(14) && !digitalRead(15) && digitalRead(16) && digitalRead(17) && !digitalRead(18) && !digitalRead(19)) {
    //  Serial.println("move forward ");
    path += 'S';
    front();
  }
  //Reverse condition
  if (!digitalRead(15) && !digitalRead(17) && !digitalRead(18)) {
    m1.run(FORWARD);
    m2.run(FORWARD);
    delay(1000);
    if (digitalRead(15) && !digitalRead(17) && digitalRead(18)) {
      path += 'B';
      back();
    } else {
      m1.run(BACKWARD);
      m2.run(BACKWARD);
      delay(1000);
    }
  }
  // LEFT/LEFT-T CONDITION
  if (digitalRead(14) && digitalRead(15) && digitalRead(16) && digitalRead(17)) {
    if (path[0] == 'R') { right(); }
    if (path[0] == 'L') { left(); }
    if (path[0] == 'S') { front(); }
    Serial.println("Check LEFT I &/ Move LEFT");
    Serial.println("Move LEFT");
    path += 'L';
    left();
  }
  //RIGHT/RIGHT-T
  if (digitalRead(16) && digitalRead(17) && digitalRead(18) && digitalRead(19)) {
    Serial.println("Check RIGHT T &/ Move RIGHT");
    path += 'R';
    right();
  }
  //Cross Condition
  if (digitalRead(14) && digitalRead(15) && digitalRead(16) && digitalRead(17) && digitalRead(18) && digitalRead(19)) {
    Serial.println("");
    left();
  }
  //Move slight left condition
  if (digitalRead(14) || digitalRead(15)) {
    Serial.println("move slight left");
    left();
  }
  //Move slight Right Condition
  if (digitalRead(18) || digitalRead(19)) {
    Serial.println("move slight right");
    right();
  }
// mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1 //mode-1
  if(digitalRead(2) == 1)
  {
    ShortPath();
    go();
  }
}
}

String ShortPath() {
  String path = "LBLLLBSBLLBSLL";

  path.replace("LBL", "S"); 
  path.replace("LBS", "R");
  path.replace("RBL", "B");
  path.replace("SBS", "B");
  path.replace("SBL", "R");
  path.replace("LBR", "B");
  return path;
}

void go()
{
  unsigned int i=0;
  // Follow the outpath
  if (!digitalRead(14) && !digitalRead(15) && digitalRead(16) && digitalRead(17) && !digitalRead(18) && !digitalRead(19)) {
    
  }

  if (!digitalRead(14) && !digitalRead(15) && digitalRead(16) && digitalRead(17) && !digitalRead(18) && !digitalRead(19)) {
    //  Serial.println("move forward ");
    front();
  } 

  if (!digitalRead(14) && !digitalRead(15) && !digitalRead(16) && !digitalRead(17) && !digitalRead(18) && !digitalRead(19)) {
    //  Serial.println("move forward ");
    halt();
  }
}

void front() {
  m1.run(FORWARD);
  m2.run(FORWARD);
  delay(100);
  m1.run(RELEASE);
  m2.run(RELEASE);
  delay(1);
}
void back() {
  m1.run(BACKWARD);
  m2.run(BACKWARD);
  delay(100);
  m1.run(RELEASE);
  m2.run(RELEASE);
  delay(1);
}
void right() {
  m1.run(FORWARD);
  m2.run(BACKWARD);
  delay(100);
  m1.run(RELEASE);
  m2.run(RELEASE);
  delay(1);
}
void left() {
  m1.run(BACKWARD);
  m2.run(FORWARD);
  delay(100);
  m1.run(RELEASE);
  m2.run(RELEASE);
  delay(1);
}
void halt() {
  m1.run(RELEASE);
  m2.run(RELEASE);
  delay(10);
}