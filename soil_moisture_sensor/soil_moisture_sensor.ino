#include <LiquidCrystal_I2C_AvrI2C.h>


int sensorPin=9;
int buzzerPin= 8;
int veri;
LiquidCrystal_I2C_AvrI2C lcd(0x27,16,2);



void setup(){
   
  pinMode(sensorPin, INPUT); //Sensörün takılacağı pini INPUT olarak ayarlıyoruz.
  pinMode(buzzerPin, OUTPUT); //Buzzerın takılacağı pini OUTPUT olarak ayarlıyoruz.
  Serial.begin(9600);
  lcd.begin();






}


void loop(){
  veri = digitalRead(sensorPin); //Sensörden dijital okuma yapıyoruz.
  
  if (veri == true) { //Sensör verisi eşik değerini geçerse if içerisindeki kodlar uygulanır.
    digitalWrite(buzzerPin, LOW);
    

     lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("TOPRAK NEM DURUMU "); //LCD Ekranımızın ilk satırına "TOPRAK NEM DURUMU" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda "TOPRAK NEM DURUMU " yazısı ile NEM durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("NEM NORMAL"); //LCD Ekranımızın alt satırına "NEM NORMAL" yazısını yazdırıyoruz
    Serial.println("NEM NORMAL SEVİYEDE"); //Seri Ekranımıza "NEM NORMAL SEVİYEDE" yazısını yazdırıyoruz

  } 
  
  
  else { //Sensör verisi eşik değerinden küçük olursa if içerisindeki kodlar uygulanır.
    
    
    digitalWrite(buzzerPin, HIGH);
    delay(100);
    digitalWrite(buzzerPin, LOW);
    delay(100);

     lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("TOPRAK NEM DURUMU "); //LCD Ekranımızın ilk satırına "TOPRAK NEM DURUMU" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda "TOPRAK NEM DURUMU " yazısı ile NEM durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("NEM COK DUSUK"); //LCD Ekranımızın alt satırına "NEM COK DUSUK" yazısını yazdırıyoruz
    Serial.println("NEM DUSUK SEVIYEDE"); //Seri Ekranımıza "NEM DUSUK SEVIYEDE" yazısını yazdırıyoruz

}

  }

   





