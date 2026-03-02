#include <LiquidCrystal_I2C_AvrI2C.h>
#include <Wire.h>

int firesensorPin=10;
int buzzerPin = 8;
int greenled= 11;
int veri;

LiquidCrystal_I2C_AvrI2C lcd(0x27,16,2);


void setup() {
  pinMode(firesensorPin, INPUT); //Sensörün takılacağı pini INPUT olarak ayarlıyoruz.
  pinMode(buzzerPin, OUTPUT); //Buzzerın takılacağı pini OUTPUT olarak ayarlıyoruz.
  pinMode(greenled, OUTPUT);  //Ledin takılacağı pini OUTPut olarak ayarlıyoruz.
  Serial.begin(9600);
  lcd.begin();

}

void loop() {

   veri = digitalRead(firesensorPin); ////Alev sensoru dijital olarak okundu ve sensor_durum değişkenine atandı.

  if (veri == 0){
    digitalWrite(greenled,LOW);
    digitalWrite(buzzerPin,HIGH);
    delay(300);
    digitalWrite(buzzerPin, LOW);
    delay(300);

    lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("YANGIN DURUMU"); //LCD Ekranımızın ilk satırına "YANGIN DURUMU" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda " YANGIN DURUMU" yazısı ile YANGIN durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("YANGIN VAR"); //LCD Ekranımızın alt satırına "YANGIN VAR" yazısını yazdırıyoruz
    Serial.println("ALEV GÖZLEMLENDİ"); //Seri Ekranımıza "ALEV GÖZLEMLENDİ" yazısını yazdırıyoruz






  }
  else
   {
    
    
    digitalWrite(greenled,HIGH);
    lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("YANGIN DURUMU"); //LCD Ekranımızın ilk satırına "YANGIN DURUMU" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda " YANGIN DURUMU" yazısı ile YANGIN durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("YANGIN YOK "); //LCD Ekranımızın alt satırına "YANGIN YOK" yazısını yazdırıyoruz
    Serial.println("ALEV GÖZLEMLENMEDİ"); //Seri Ekranımıza "ALEV GÖZLEMLENMEDİ" yazısını yazdırıyoruz





}
}
 


