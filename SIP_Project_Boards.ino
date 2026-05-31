#include <Servo.h> 

Servo myServo;


const int START = 2;
const int AIN1 = 13;           //control pin 1 on the motor driver for the right motor
const int AIN2 = 12;            //control pin 2 on the motor driver for the right motor
const int BIN1 = 8;
const int BIN2 = 9;
const int PWMA = 11;            //speed control pin on the motor driver for the right motor
const int PWMB = 10;
const int motorSpeed = 100;

int LS = 0;
int BOOL = 0;


void setup()
{
  pinMode(START, INPUT_PULLUP);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);

 // myServo.attach(4);

  Serial.begin(9600);
}


void loop() 
{

   if(digitalRead(START) == 0)
   {
    BOOL = 1;
   } 
   else BOOL = 0;

   while(BOOL == 1)
   {
    //forward();
    int photoresistor = analogRead(A0);
    //delay(500);
    while(photoresistor < 20)
    {
      forward();
      photoresistor = analogRead(A0);   //set photoresistor to a number between 0 and 1023 based on how bright the ambient light is
      Serial.println(photoresistor);    //print the value of photoresistor in the serial monitor on the computer
      delay(2000);
    }
    
    while(photoresistor > 20 && photoresistor < 32)
    {
      if(photoresistor < 20)
      {
        TRight();
      }
      if(photoresistor > 25)
      {
        TLeft();
      }

    }

    TRight();
    delay(1200);
    stop();
    delay(2000);
    forward();
    delay(3000);
    stop();
    BOOL = 0;
   } 
}

void forward()
{
  digitalWrite(AIN1, LOW);                         //set pin 1 to high
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMA, abs(motorSpeed));
  analogWrite(PWMB, abs(motorSpeed));
}

void backward()
{
  digitalWrite(AIN1, HIGH);                         //set pin 1 to high
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMA, abs(motorSpeed));
  analogWrite(PWMB, abs(motorSpeed));
}


void TRight()
{
  digitalWrite(AIN1, LOW);                         //set pin 1 to high
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
  analogWrite(PWMA, abs(motorSpeed));
  analogWrite(PWMB, abs(motorSpeed));
}

void TLeft()
{
  digitalWrite(AIN1, HIGH);                         //set pin 1 to high
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
  analogWrite(PWMA, abs(motorSpeed));
  analogWrite(PWMB, abs(motorSpeed));
}

void stop()
{
  analogWrite(PWMA, abs(0));
  analogWrite(PWMB, abs(0));
}
