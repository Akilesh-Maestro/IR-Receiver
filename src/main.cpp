#include <Arduino.h>

#define IN 15

volatile bool SH=0; //Voliatile bool SL=0;

volatile bool SL=0;       
volatile bool AD=0;       
volatile bool IAD=0;      
volatile bool CM=0;       
volatile bool ICM=0;
volatile bool DS=0; 
volatile bool FC=0; 
volatile bool isFirst=0;  
volatile unsigned long longMillis = 0;
volatile unsigned long previousMillis = 0;
volatile uint8_t i=0;
volatile uint8_t address=0;
volatile uint8_t Invert_address=0;
volatile uint8_t command=0;
volatile uint8_t Invert_command=0;
volatile bool led=0;
// pull
void zero()
{
  SH=0;
  SL=0;
  AD=0;
  IAD=0;
  CM=0;
  ICM=0;
  FC=0;
  isFirst=0;
  address=0;
  Invert_address=0;
  command=0;
  Invert_command=0;
  i=0;
  DS=0;
}
void IRAM_ATTR Detected()
{
  if(!isFirst)
  {
    previousMillis = micros();
    isFirst=1;
  }
  else if(isFirst&&!SH)
  {
    if(micros()-previousMillis>=9000)
    {
      previousMillis = micros();
      SH=1;
    }
    else
      zero();
  }
  else if(SH&&!SL)
  {
    if(micros()-previousMillis>=4500)
    {
      previousMillis = micros();
      SL=1;
    }
    else
      zero();
  }
  else if(SL&&!AD)
  {
    if(micros()-previousMillis>=560&&!DS)
    {
      previousMillis = micros();
      DS=1;
    }
    else if(micros()-previousMillis>=1690&&DS)
    {
      address=(address|(1<<i));
      i++;
      DS=0;
    }
    else if(micros()-previousMillis>=560&&DS)
    {
      previousMillis = micros();
      i++;
      DS=0;
    }
    if(i==8)
    {
      AD=1;
      i=0;
    }
  }
  else if(AD&&!IAD)
  {
    if(micros()-previousMillis>=560&&!DS)
    {
      previousMillis = micros();
      DS=1;
    }
    else if(micros()-previousMillis>=1690&&DS)
    {
      Invert_address=(Invert_address|(1<<i));
      i++;
      DS=0;
    }
    else if(micros()-previousMillis>=560&&DS)
    {
      previousMillis = micros();
      i++;
      DS=0;
    }
    if(i==8)
    {
      IAD=1;
      i=0;
    }
  }
  else if(IAD&&!CM)
  {
    if(micros()-previousMillis>=560&&!DS)
    {
      previousMillis = micros();
      DS=1;
    }
    else if(micros()-previousMillis>=1690&&DS)
    {
      command=(command|(1<<i));
      i++;
      DS=0;
    }
    else if(micros()-previousMillis>=560&&DS)
    {
      previousMillis = micros();
      i++;
      DS=0;
    }
    if(i==8)
    {
      CM=1;
      i=0;
    }
  }
  else if(CM&&!ICM)
  {
    if(micros()-previousMillis>=560&&!DS)
    {
      previousMillis = micros();
      DS=1;
    }
    else if(micros()-previousMillis>=1690&&DS)
    {
      Invert_command=(Invert_command|(1<<i));
      i++;
      DS=0;
    }
    else if(micros()-previousMillis>=560&&DS)
    {
      previousMillis = micros();
      i++;
      DS=0;
    }
    if(i==8)
    {
      ICM=1;
      i=0;
    }
  }
  else if(ICM)
  {
    if(micros()-previousMillis>=560&&!DS)
      FC=1;
  }
}


void setup() 
{
  Serial.begin(115200);
  pinMode(IN,INPUT);
  attachInterrupt(digitalPinToInterrupt(IN),Detected,CHANGE);
}

void loop() 
{
  if(FC)
  {
    if((address ^ Invert_address) == 0xFF &&(command ^ Invert_command) == 0xFF)
    {
      Serial.print("Address : 0x");
      Serial.println(address, HEX);
      Serial.print("Invert_Address : 0x");
      Serial.println(Invert_address, HEX);
      Serial.print("Command : 0x");
      Serial.println(command, HEX);
      Serial.print("Invert_Command : 0x");
      Serial.println(Invert_command, HEX);
    }
    else
    {
      Serial.println("Error in transmission");
    }
  zero();

  }

}
// this code is for decoding NEC protocol IR signals. It uses an interrupt to detect changes on the input pin connected to the IR receiver. The code measures the timing of the pulses to determine the address and command sent by the remote control. If the received address and command are valid (i.e., they match their inverted counterparts), it prints them to the Serial Monitor. Otherwise, it indicates an error in transmission.
