#include <LiquidCrystal.h>   //lcd library
const int rs = 12, en = 11, d4 = 5, d5 = 4 , d6 = 3, d7 = 2;
LiquidCrystal lcd(rs , en , d4 , d5 ,d6 , d7); //initilization of the lcd pin


int read_ADC;                 //this variable for collecet the analog read from the turbidity sensor
int turbidity;                //after mapping the sensor value set the value range into it
 
void setup(){// put your setup code here, to run once 
pinMode(A0, INPUT);            //initializaing the sensor analog pin
pinMode(13, OUTPUT);

lcd.begin(16, 2);  // Configura lcd numero columnas y filas
lcd.clear();
lcd.setCursor (0,0);
lcd.print("   Welcome To   ");
lcd.setCursor (0,1);
lcd.print("Turbidity Sensor"); 
delay(3000);
lcd.clear();
Serial.begin(9600);
}
 
void loop(){
  
read_ADC = analogRead(A0);
if(read_ADC>650)read_ADC=650;             //maximum range for this sensor

turbidity = map(read_ADC, 0, 650,100, 0); 
 
lcd.setCursor(0,0);
lcd.print("Turbidity: ");
lcd.print(turbidity);
lcd.print("  ");

lcd.setCursor(0,1);//set cursor (colum by row) indexing from 0
if(turbidity<5)
  { 
    lcd.print("Water Very Clean");////
    Serial.print("\nWater Very Clean \n\t turbidity ");
    Serial.print(turbidity);
  } 
if(turbidity>=5 && turbidity<20){
    lcd.print("Water Norm Clean");
    Serial.print("\nWater Norm Clean \n\t turbidity ");
    Serial.print(turbidity);
}
 
if(turbidity>=20) {
    lcd.print("Water Very Dirty");
    Serial.print("\nWater Very Dirty \n\t turbidity ");
    Serial.print(turbidity);
    if (turbidity >=40)
    {
        digitalWrite( 13, HIGH);
        delay(300);
        digitalWrite( 13, LOW);
    } 
    
}
          

delay(200);
}