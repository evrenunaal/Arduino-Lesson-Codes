#include <LiquidCrystal_I2C_AvrI2C.h>


int sensorPin = A0;
int esikdeger = 300;
int buzzerPin = 8;
int veri;
LiquidCrystal_I2C_AvrI2C lcd(0x27,16,2);









void setup() {
  pinMode(buzzerPin , OUTPUT); 
  Serial.begin(9600);
  lcd.begin(); //LCD Ekranımızı başlatıyoruz



  

}

void loop() {

  veri = analogRead(sensorPin);
 
 
  if (veri > esikdeger) {

     
    digitalWrite(buzzerPin, HIGH);
    delay(100);
    digitalWrite(buzzerPin, LOW);
    delay(100);
    
    
    
    lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("Yagmur: "); //LCD Ekranımızın ilk satırına "Yagmur:" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda "Yagmur: " yazısı ile yağmur durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("Yagiyor"); //LCD Ekranımızın alt satırına "Yagmiyor" yazısını yazdırıyoruz
    Serial.println("Yağmur Yagmakta"); //Seri Ekranımıza "Yağmur Yağmıyor" yazısını yazdırıyoruz

 

}  else {
    digitalWrite(buzzerPin, LOW);
    
     lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("Yagmur: "); //LCD Ekranımızın ilk satırına "Yagmur:" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda "Yagmur: " yazısı ile yağmur durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("Yagmiyor"); //LCD Ekranımızın alt satırına "Yagiyor" yazısını yazdırıyoruz
    Serial.println("Yagmur Yagmıyor"); //Seri Ekranımıza "Yağmur Yağıyor" yazısını yazdırıyoruz

}

   delay(200);








}
