#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define trigPin 9
#define echoPin 10
#define Green_led 2
#define Red_led 3
#define Yellow_Led 4
#define Buzzer 5
LiquidCrystal_I2C lcd(0x27,16,2);

long duration;
float distance;

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(Green_led,OUTPUT);
  pinMode(Red_led,OUTPUT);
  pinMode(Yellow_Led,OUTPUT);
  pinMode(Buzzer,OUTPUT);

  lcd.init();
  lcd.backlight();
}

void loop()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  lcd.clear();

  if(distance > 30)
  {
    lcd.setCursor(0,0);
    lcd.print("SAFE");

    digitalWrite(Green_led,HIGH);
    digitalWrite(Yellow_Led,LOW);
    digitalWrite(Red_led,LOW);
    digitalWrite(Buzzer,LOW);

    lcd.setCursor(0,1);
    lcd.print(distance);
    lcd.print(" cm");
  }

  else if(distance > 15)
  {
    lcd.setCursor(0,0);
    lcd.print("CAREFUL");

    digitalWrite(Yellow_Led,HIGH);
    digitalWrite(Green_led,LOW);
    digitalWrite(Red_led,LOW);
    digitalWrite(Buzzer, HIGH);
    delay(300);
   digitalWrite(Buzzer, LOW);
    delay(300);

    lcd.setCursor(0,1);
    lcd.print(distance);
    lcd.print(" cm");
  }

  else
  {
    lcd.setCursor(0,0);
    lcd.print("Shit STOP !!");

    digitalWrite(Yellow_Led,LOW);
    digitalWrite(Green_led,LOW);
    digitalWrite(Red_led,HIGH);

    digitalWrite(Buzzer, HIGH);
    delay(200);
    digitalWrite(Buzzer, LOW);
    delay(200);

    lcd.setCursor(0,1);
    lcd.print(distance);
    lcd.print(" cm");
  }

  delay(300);
}