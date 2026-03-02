
#include <LiquidCrystal_I2C_AvrI2C.h>

LiquidCrystal_I2C_AvrI2C lcd(0x27,16,2);  //lcd ekranın boyut belirlemesi

int trigPin = 13; //sensöre sinyal gönderilen pin tanımlaması
int echoPin = 12;  //sensöre sinyal gönderilen pin tanımlaması
long zaman;  //uzunluklara değişken atama
long mesafe; 

void setup(){
pinMode(trigPin, OUTPUT); //trig pin çıkış yapıldı. Çünkü sensöre sinyal göndereceğiz.
pinMode(echoPin,INPUT);    //echo pin giriş yapıldı. Sensörden dönen sinyal okunacak.
lcd.begin();       //lcd'yi başlatıyoruz
lcd.backlight();   //lcd arka ışığını açıyoruz.

}
void loop(){
digitalWrite(trigPin, LOW); 
delayMicroseconds(5); //trig pin 5 µs boyunca LOW yapılarak sensörün sıfırlanması sağlanır.
digitalWrite(trigPin, HIGH); 
delayMicroseconds(10); //Sensöre 10 µs HIGH sinyali verilir.Bu sensöre ultrasonik ses dalgası yollaması için tetikleme sinyalidir.
digitalWrite(trigPin, LOW);  //Ölçüm başlasın diye pin tekrar LOW yapılır.
zaman = pulseIn(echoPin, HIGH);   /*echo pin HIGH olduğu süre ölçülür.
                                    Bu süre ses dalgasının: hedefe gitmesi  çarpması geri gelmesi için geçen toplam süredir (mikrosaniye).*/



mesafe= (zaman /29.1)/2;     /*Ses havada 340 m/s hızla gider → 29.1 µs’de 1 cm yol alır.
                                Bu nedenle:

                                süre / 29.1 = toplam gidiş–dönüş mesafesi

                                /2 → sadece gidiş mesafesi (yani gerçek uzaklık)*/

if(mesafe<4){
  
  mesafe=4;
  } //HC-SR04 sensör minimum 2 cm ölçer ama güvenli değer 4 cm'dir. 4 cm’den düşük ölçerse 4 olarak sabitleniyor.

else if(mesafe>100){
  mesafe=100;
  } //Ekranda daha düzgün görünmesi için maksimum değer 100 cm ile sınırlandırılmış.

  lcd.clear();
  lcd.setCursor(0,0); 
  lcd.print("MESAFE OLCER");  //birinci satırın başına gidilir → mesafe ölçer yazılır.
  
  lcd.setCursor(0,1);  //İkinci satırın başına gidilir → ölçülen mesafe yazılır.
  lcd.print(mesafe);  // mesafe değişkenini zaten ölçülen olarak atamıştık.
  
  lcd.setCursor(4,1);  // ikinci satırın 4 bloğuna gelir ve cm yazar 
  lcd.print("cm");    
delay(500);  // 0,5 ms beklyip tekrardan yazım yapar.
}
