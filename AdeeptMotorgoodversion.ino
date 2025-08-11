/***********************************************************
  File name:  AdeeptMotor.ino
  Description:
  1. Under remote control mode:
  The car is completely controlled by the remote control.
  2. Under auto-control mode:
  The ultrasonic module will keep detecting obstacles in front
  of the car. When encountering and approaching one, the car will
  go backward, turn to another angle bypassing the obstacle, and
  continue to go forward.


  Website: www.adeept.com
  E-mail: support@adeept.com
  Author: Tom
  Date: 2018/6/8
***********************************************************/
#include <SPI.h>
#include "RF24.h"
#include <Servo.h>

RF24 radio(9, 10);              // define the object to control NRF24L01
byte addresses[][6] = {"007", "001"};
int data[9] = {512, 512, 0, 512, 512, 512, 1, 1, 1}; // define array used to save the communication data
int mode =6 ;
float nextDist = 0;
Servo dirServo;                   // define servo to control turning of smart car
int dirServoPin = 2;              // define pin for signal line of the last servo
float dirServoOffset = -34;         // define a variable for deviation(degree) of the servo
int dirServoDegree;
Servo ultrasonicServo; // define servo to control turning of ultrasonic sensor

int ultrasonicPin = 3;            // define pin for signal line of the last servo
float ultrasonicServoOffset = 0; // define a variable for deviation(degree) of the servo
int ultrasonicServoDegree;
int trigPin = 0;  // define Trig pin for ultrasonic ranging module

int echoPin = 1;                  // define Echo pin for ultrasonic ranging module
String a;                         // define String of Raspberry serial data
float maxDistance = 200;          // define the range(cm) for ultrasonic ranging module, Maximum sensor distance is rated at 400-500cm.
float soundVelocity = 340;        // Sound velocity = 340 m/s
float rangingTimeOut = 2 * maxDistance / 100 / soundVelocity * 1000000; // define the timeout(ms) for ultrasonic ranging module

#define FORWARD HIGH
#define BACKWARD LOW

const int dirAPin = 7;    // define pin used to control rotational direction of motor A
const int pwmAPin = 6;    // define pin for PWM used to control rotational speed of motor A
const int dirBPin = 4;    // define pin used to control rotational direction of motor B
const int pwmBPin = 5;    // define pin for PWM used to control rotational speed of motor B
const int snsAPin = 0;    // define pin for detecting current of motor A
const int snsBPin = 1;    // define pin for detecting current of motor B
const int buzzerPin = 8;  // define pin for buzzer
const int RPin = A3;
const int GPin = A4;
const int BPin = A5;

int RGBVal = 0;
String IncomingData = "";
String Temp = "";
char var;


#define FORWARD LOW
#define BACKWARD HIGH
String str = "128";
String str_dire = "128";
void setup() {
  radio.begin();                      // initialize RF24
  radio.setRetries(0, 15);            // set retries times
  radio.setPALevel(RF24_PA_LOW);      // set power
  radio.openWritingPipe(addresses[0]);
  radio.openReadingPipe(1, addresses[1]);
  radio.startListening();             // start monitoring
  Serial.begin(115200);                 // Open Serial connection
  //radio.stopListening();
  dirServo.attach(dirServoPin);  // attaches the servo on servoDirPin to the servo object
  ultrasonicServo.attach(ultrasonicPin);  // attaches the servo on ultrasonicPin to the servo object

  pinMode(dirAPin, OUTPUT);   // set dirAPin to output mode
  pinMode(pwmAPin, OUTPUT);   // set pwmAPin to output mode
  pinMode(dirBPin, OUTPUT);   // set dirBPin to output mode
  pinMode(pwmBPin, OUTPUT);   // set pwmBPin to output mode
  pinMode(buzzerPin, OUTPUT); // set buzzerPin to output mode
  pinMode(RPin, OUTPUT);   // set RPin to output mode
  pinMode(GPin, OUTPUT);   // set GPin to output mode
  pinMode(BPin, OUTPUT);   // set BPin to output mode
  pinMode(trigPin, OUTPUT); // set trigPin to output mode
  pinMode(echoPin, INPUT);  // set echoPin to input mode
}
void loop()
{
      //receiveData();
  while (Serial.available())
  {
  a = Serial.readString();
  if (a == "telecomando")
  {
    mode = 2;
    Serial.print("telecomando");
    data[2] = 2;
  }

  if (a == "auto") {
    mode = 1;
    Serial.print("automatica");
    data[2] = 1;
  }

  if (a =="sei"){
    mode = 6;
    Serial.print("mod6");
   
  }
  if (a == "cambia")
  {
    mode = 5;
    Serial.print ("prova");
    data[2] = 5;
  }



  if (mode == 6) {
    digitalWrite(RPin, LOW); digitalWrite(GPin, LOW); digitalWrite(BPin, HIGH);
    turn(128);
    go(128);

    if((a == "per") || (a=="obj") ){

      if(a=="per"){
        tone(buzzerPin, 4000 );
        delay(400);
        noTone(buzzerPin);
        Serial.print ("person");
        
        }

       if(a=="obj"){
        tone(buzzerPin, 4000 );
        delay(200);
        noTone(buzzerPin);
        tone(buzzerPin, 4000 );
        delay(200);
        noTone(buzzerPin);
        Serial.print ("object");
        
        }
       if(a=="niente"){}

        

      
      
    }
    else{
    String ang = a.substring (0, 3);
    String err = a.substring (3, 6);
    int val = ang.toInt();
    int errInt = err.toInt();
    Serial.print("Comando Ricevuto");
    
    /*String err = a.substring(3,6);
    String ang = a.substring(0,3);
    
    
    int  valAng = ang.toInt();
    float valErr =(float) err.toInt();
    float valM = ((valErr/127)*640)-320;
    valErr = (int) valM;
    valAng = valAng-90;
    
    */
    //int val = a.toInt();
    
    val=val-90;

    errInt = errInt-320;
    //Serial.print(errInt);
    if(errInt >=150||  errInt <=-150){
      
      
      if(errInt > 150){
        turnWheels(200);
        go(190);
        delay(500);
        turn(128);
        go(128);
        }
        
      if(errInt <-150){
        turnWheels(0);
        go(190);
        delay(500);
        turn(128);
        go(128);
        }
     
   
      
      
    }else{
            if(val <=90){
              if(val<30 && val>-30){
                val = val *2;
                }
            
            
              int valMap = map(val, -90, 90, 0, 128);
              turnWheels(valMap);
              
              go(200);
              delay(400);
              turn(128);
              go(128);
            }
            if(val > 90){
            //turnWheels(0);
            //go(0);
            //delay(1050);
            //go(128);
            mode= 2;
            }
    }
    
    

  }
  }
 //}

  if (mode == 5)
  {
    digitalWrite(RPin, HIGH); digitalWrite(GPin, LOW); digitalWrite(BPin, HIGH);
    if (a == "auto") {
      mode = 1;
      Serial.print("automatica");
      data[2] = 1;
    }
    if (a == "buzzer") {
      tone(buzzerPin, 4000 );
      delay(400);
      noTone(buzzerPin);
      Serial.print ("ok");

    }

    if (a.substring (0, 2) == "tx")
    {


      String vel = a.substring (2, 5);
      String deg = a.substring (5, 8);
      int acc;
      int ang;
      if (!vel.equals("xxx")) {
        str = vel;
        acc = vel.toInt();

        go(acc);

        Serial.print ("ok");

      } else {

        go(str.toInt());

        Serial.print ("ok");
      }

      if (!deg.equals("xxx")) {
        str_dire = deg;
        ang = deg.toInt();
        turn(ang);

        Serial.print ("ok");
      } else {
        turn(str_dire.toInt());

        Serial.print ("ok");
      }


      Serial.print ("ok");
      Serial.print(ang);


    }


  }
  }
  if (mode == 2 || mode == 3) {
    radio.startListening();             // start monitoring
    receiveData();
    // calculate the steering angle of servo according to the direction joystick of remote control and the deviation
    dirServoDegree = map(data[0], 0, 1023, 45 , 135 ) - (data[4] - 512) / 12;
    ultrasonicServoDegree = map(data[0], 0, 1023, 25, 165) - (data[3] - 512) / 12;
    // get the steering angle and speed of servo according to the speed joystick of remote control and the deviation
    int motorSpd = data[1] - 512 + (data[3] - 512) / 10;
    bool motorDir = motorSpd > 0 ? FORWARD : BACKWARD;
    motorSpd = abs(constrain(motorSpd, -512, 1024));
    motorSpd = map(motorSpd, 0, 512, 0, 255);
    // control the steering and travelling of the smart car
    ctrlCar0(dirServoDegree, ultrasonicServoDegree, motorDir, motorSpd);
    if (mode == 2) {
      digitalWrite(RPin, LOW);
      digitalWrite(GPin, LOW);
      digitalWrite(BPin, LOW);
    }
    if (mode == 3) {
      digitalWrite(RPin, HIGH);
      digitalWrite(GPin, LOW);
      digitalWrite(BPin, HIGH);
    }
  }

  //  if(mode == 2 && false){
  //    radio.startListening();             // start monitoring
  //    receiveData();
  //      byte barDistance = maxDistance; // save the minimum measured distance from obstacles
  //      byte barDegree;                 // save the minimum measured angel from obstacles
  //      byte distance;                  // save the current the measured distance from obstacles
  //      digitalWrite(RPin, LOW);digitalWrite(GPin, HIGH);digitalWrite(BPin, HIGH);
  //      // define the initial scanning position servo of pan tilt
  //      ultrasonicServo.write(40 + ultrasonicServoOffset);
  //      delay(200);
  //      // start to scan distance. During this progress, we will get the distance and angle from the closest obstacle
  //      for (byte ultrasonicServoDegree = 40; ultrasonicServoDegree < 140; ultrasonicServoDegree += 10) {
  //        ultrasonicServo.write(ultrasonicServoDegree + ultrasonicServoOffset); // steer pan tilt to corresponding position
  //        delay(50);                // wait 50ms between pings (about 20 pingsc). 29ms should be the shortest delay between pings.
  //        receiveData();
  //        distance = getDistance(); // detect the current distance from obstacle with angle of pan tilt stable
  //        if (distance < barDistance) { // if the current measured distance is smaller than the previous one, save the data of current measured distance
  //          barDegree = ultrasonicServoDegree;       // save the measured angle
  //          barDistance = distance;     // save the measured distance
  //        }
  //      }
  //      // servo of pan tilt turns to default position
  //      delay(200);
  //      ultrasonicServo.write(90 + ultrasonicServoOffset);
  //      int spd = 128;  // set the speed(0-255) of smart car
  //      // According to the result of scanning control action of intelligent vehicles
  //      if (barDistance < 20) {     // if the obstacle distance is too close, reverse the travelling direction
  //        if (barDegree < 90)       // choose to reverse direction according to the angle with obstacle
  //          ctrlCar1(135-(data[4] - 512) / 12,  FORWARD, spd);  // control steering and reversing smart car
  //        else
  //          ctrlCar1(45-(data[4] - 512) / 12,  FORWARD, spd);   // control steering and reversing smart car
  //        for(int i=0;i<15;i++){
  //        delay(100);              // reversing time
  //        receiveData();
  //        }
  //      }
  //      else if (barDistance < 50) {// if the obstacle distance is too close, reverse the travelling direction
  //        if (barDegree < 90)       // choose to reverse direction according to the angle with obstacle
  //          ctrlCar1(135-(data[4] - 512) / 12, BACKWARD, spd);   // control steering and moving on
  //        else
  //          ctrlCar1(45-(data[4] - 512) / 12, BACKWARD, spd);    // control steering and moving on
  //        for(int i=0;i<10;i++){
  //        delay(100);              // reversing time
  //        receiveData();
  //        }
  //      }
  //      else {                     // if the obstacle distance is not close, move on
  //        ctrlCar1(90-(data[4] - 512) / 12, BACKWARD, spd);      // control the smart car move on
  //        for(int i=0;i<10;i++){
  //        delay(100);              // reversing time
  //        receiveData();
  //        }
  //      }
  //      ctrlCar1(90-(data[4] - 512) / 12, BACKWARD, 0);   // make the smart car stop for preparation of next scanning
  //   }


  if (mode == 1) {

    //start
    lookForward();
    receiveData();
    searchForward();


    if (nextDist > 40) {

      digitalWrite(GPin, HIGH);
      digitalWrite(BPin, HIGH);

      int next = random(1, 4);




      goForward(200);







      if (next == 1) {

        lookLeft();

        turnLeft();


      } else if (next == 2) {

        lookRight();

        turnRight();


      } else if (next == 3) {





        turnForwared();

        searchForward();

        if (nextDist > 40) {

          int up = random(1, 4);

          if (up == 3) {

            goForward(255);

            delay(700);

          } else {

            goForward(128);

          }





        } else {

          digitalWrite(BPin, LOW);


          turnRight();
          goBackward(200);

        }



      }






    } else {

      digitalWrite(BPin, LOW);
      digitalWrite(GPin, LOW);

      int next = random(1, 3);

      if (next == 1) {

        lookLeft();

        turnLeft();


      } else if (next == 2) {

        lookRight();

        turnRight();



      }



      goBackward(128);


      int next2 = random(1, 10);

      if (next2 == 9) {



        goBackward(200);
        delay(500);

      }


    }

    delay(500);

    goStop();

    delay(500);//end
  }

  if (mode == 4) {
    radio.stopListening();
    int cnt = 0;
    // rotates the servo motor from 15 to 165 degrees
    for (int i = 15; i <= 165; i++) {
      ultrasonicServo.write(i);
      delay(50);
      data[7] = getDistance();// Calls a function for calculating the distance measured by the Ultrasonic sensor for each degree
      data[6] = i;
      if (radio.write( data, sizeof(data) )) {
        digitalWrite(RPin, HIGH); digitalWrite(GPin, HIGH); digitalWrite(BPin, HIGH); cnt = 0;
      } else {
        digitalWrite(RPin, HIGH);
        digitalWrite(GPin, HIGH);
        digitalWrite(BPin, LOW);
        cnt++;
      }
      if (cnt >= 5) {
        mode = 1;
        break;
      }
    }
    // Repeats the previous lines from 165 to 15 degrees
    for (int i = 180; i > 0; i--) {
      ultrasonicServo.write(i);
      delay(50);
      data[7] = getDistance();// Calls a function for calculating the distance measured by the Ultrasonic sensor for each degree
      data[6] = i;
      if (radio.write( data, sizeof(data) )) {
        digitalWrite(RPin, HIGH); digitalWrite(GPin, HIGH); digitalWrite(BPin, HIGH); cnt = 0;
      } else {
        digitalWrite(RPin, HIGH);
        digitalWrite(GPin, HIGH);
        digitalWrite(BPin, LOW);
        cnt++;
      }
      if (cnt >= 5) {
        mode = 1;
        break;
      }
    }
  }
}
void receiveData() {
  if ( radio.available()) {            // if receive the data
    while (radio.available()) {         // read all the data
      radio.read( data, sizeof(data) ); // read data
    }
    if (mode != data[2]) {
      // control the buzzer
      tone(buzzerPin, 2000);
      delay(500);
      noTone(buzzerPin);
    }
    mode = data[2];

    // control the buzzer
    tone(buzzerPin, 2000);
    noTone(buzzerPin);
  }

}
void ctrlCar0(byte dirServoDegree, byte ultrasonicServoDegree, bool motorDir, byte motorSpd) {
  //turnForwared();
  dirServo.write(dirServoDegree + dirServoOffset);
  if (mode == 2 || mode == 3) {
    ultrasonicServo.write(ultrasonicServoDegree + ultrasonicServoOffset);
  }
  digitalWrite(dirAPin, motorDir);
  digitalWrite(dirBPin, motorDir);
  analogWrite(pwmAPin, motorSpd);
  analogWrite(pwmBPin, motorSpd);
}
void ctrlCar1(byte dirServoDegree, bool motorDir, byte motorSpd) {
  dirServo.write(dirServoDegree + dirServoOffset);
  digitalWrite(dirAPin, motorDir);
  digitalWrite(dirBPin, motorDir);
  analogWrite(pwmAPin, motorSpd);
  analogWrite(pwmBPin, motorSpd);
}

float getDistance2() {
  unsigned long pingTime; // save the high level time returned by ultrasonic ranging module
  float distance;         // save the distance away from obstacle

  // set the trigPin output 10us high level to make the ultrasonic ranging module start to measure
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // get the high level time returned by ultrasonic ranging module
  pingTime = pulseIn(echoPin, HIGH, rangingTimeOut);

  if (pingTime != 0) {  // if the measure is not overtime
    distance = pingTime * soundVelocity / 2 / 10000;  // calculate the obstacle distance(cm) according to the time of high level returned
    return distance;    // return distance(cm)
  }
  else                  // if the measure is overtime
    return maxDistance; // returns the maximum distance(cm)
}


float getDistance() {
  unsigned long pingTime; // save the high level time returned by ultrasonic ranging module
  float distance;         // save the distance away from obstacle

  // set the trigPin output 10us high level to make the ultrasonic ranging module start to measure
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  // get the high level time returned by ultrasonic ranging module
  pingTime = pulseIn(echoPin, HIGH, rangingTimeOut);

  if (pingTime != 0) {  // if the measure is not overtime
    distance = pingTime * soundVelocity / 2 / 10000;  // calculate the obstacle distance(cm) according to the time of high level returned

    nextDist = distance;
    return distance;    // return distance(cm)
  }
  else   {               // if the measure is overtime

    nextDist = maxDistance;

    return maxDistance; // returns the maximum distance(cm)

  }
}


int currentDir = 0;

void lookForward() {
  ultrasonicServo.write(90);
  delay(50);
  getDistance();


}

void searchForward() {

  float currDis = 200;

  float minCurrDist = 200;

  float angle = 0;


  float minAngle = 0;

  for (byte ultrasonicServoDegree = 45; ultrasonicServoDegree < 145; ultrasonicServoDegree += 15) {
    angle = ultrasonicServoDegree;
    ultrasonicServo.write(ultrasonicServoDegree);

    delay(150);

    currDis =    getDistance();

    if ( currDis < minCurrDist) {

      minAngle = angle;

      minCurrDist = nextDist;
    }


  }

  nextDist = minCurrDist;


  delay(100);



}

void lookLeft() {

  ultrasonicServo.write(145);

  delay(100);
  getDistance();

}

void go(byte val)
{

  bool direct = false;
  if (val > 128)
    direct = true;

  digitalWrite(dirAPin, direct);
  digitalWrite(dirBPin, direct);
  byte speed;
  if (val == 128)
    speed = 0;
  if (val <= 127)
    speed = map(val, 0, 127, 255, 0);
  if (val > 127)
    speed = map(val, 128, 255, 0, 255);
  // speed =map(val, 0,255,-255,255);

  analogWrite(pwmAPin, abs(speed));
  analogWrite(pwmBPin, abs(speed));



}

void turn (byte val)
{

  ultrasonicServoDegree = map(val, 0, 255, 165, 25) /*- (data[3] - 512) / 12*/;
  dirServoDegree = map(val, 0, 255, 135 , 45 ) /*- (val - 512) / 12*/;
  dirServo.write(dirServoDegree + dirServoOffset);
  ultrasonicServo.write(ultrasonicServoDegree + ultrasonicServoOffset);
}

void turnWheels (byte val)
{

 
  dirServoDegree = map(val, 0, 128, 135 , 45 ) /*- (val - 512) / 12*/;
  dirServo.write(dirServoDegree + dirServoOffset);
  
}


void goForward(byte speed) {


  digitalWrite(dirAPin, HIGH);
  digitalWrite(dirBPin, HIGH);
  analogWrite(pwmAPin, speed);
  analogWrite(pwmBPin, speed);

}

void goStop() {

  goForward(0);

}


void goBackward(byte speed) {

  digitalWrite(dirAPin, LOW);
  digitalWrite(dirBPin, LOW);
  analogWrite(pwmAPin, speed);
  analogWrite(pwmBPin, speed);


}

void lookRight() {

  ultrasonicServo.write(45);
  delay(100);
  getDistance();

}


void turnLeft() {
  dirServo.write(110);
}


void turnRight() {
  dirServo.write(10);
}
void turnForwared() {
  dirServo.write(55);
}






//end
