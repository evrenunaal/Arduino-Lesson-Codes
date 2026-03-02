#include <dht11.h>
#include <AvrI2c_Greiman.h>
#include <LiquidCrystal_I2C_AvrI2C.h>    //Kullancağımız bütün sensörlerin kütüphane girişlerini yaptık
#include <Wire.h>


const int buttonPin = 6;
int buttonState;
int lastButtonState = HIGH; // Ekran ile beraber kullanılacak olan buton için gerekli olan değişken ve buton giriş pini
int page = 0;
const int maxPage = 7; 

// Debounce (Buton titremesi engelleme) değişkenleri
unsigned long lastDebounceTime = 0;  
unsigned long debounceDelay = 50;    // 50 milisaniye gecikme yeterlidir






        
int greenLed = 11;
int blueLed = 13;   
int redLed = 5;  

int buzzerPin =12;
int soilsensorPin = 9;
int rainsensorPin = A0;
int trigPin= 4;      //sensörlerimizin pinlerini tanımladık.
int echoPin =3;
int dhtsensorPin = 2; 
int firesensorPin = 10;

dht11 DHT11_sensor;   //DHT11 sensörünu temsil için nesne oluşturduk.


int soilData;
int rainData;
int rainesikData;
int fireData;        //nem,yağmur ve yangın sensörleri için gerekli olan değişkenlerin global girişlerini yaptık.

long timeData,distanceData;    //mesafe sensörü için gerekli olan zaman ve uzaklık değişkenlerinin global girişlerini yaptık.

LiquidCrystal_I2C_AvrI2C lcd(0x27,16,2); //Lcd ekranımızın boyutunu belirledik






void setup() {
   
   pinMode(buttonPin, INPUT_PULLUP); // Dahili direnci aktif ettik. (Dışarıdan direnç bağlamamıza gerek kalmadı)
   
   //Sensör pinlerimizin giriş ve çıkış olarak hangileri olduğunu belirtiyoruz
   pinMode(buzzerPin,OUTPUT);      // buzzer
   pinMode(soilsensorPin,INPUT);   // nem
   pinMode(firesensorPin,INPUT);   // yangın
   pinMode(trigPin,OUTPUT);        //mesafe
   pinMode(echoPin,INPUT);


   lcd.begin();         //lcd ekranı başlatıyoruz.
   Serial.begin(9600);  // Seri iletişimi başlatmak için kullandık.
   //lcd.backligth();  // lcd nin arka ışığı açıldı.

   lcd.setCursor(0,0);
   lcd.print("TDV AKILLI EV");
   lcd.setCursor(0,1);
   lcd.print("BASLATILIYOR...");
   delay(2000);
   lcd.clear();



}

void loop() {


  int buttonReading = digitalRead(buttonPin); // Buton okuma işlemi 
  
  if( buttonReading != lastButtonState ){
    
    lastDebounceTime = millis();  //// Eğer butonda bir hareket varsa sayacı sıfırla

  }

 // if((millis()-lastDebounceTime)> debounceDelay){   // Eğer üzerinden yeterli zaman geçtiyse (titreme bittiyse)
     
    if(buttonReading != buttonState){
      buttonState = buttonReading;
        
        if(buttonState == LOW){ // Pull-up kullandığımız için butona basıldığında LOW olur
          page++;             // Sayfayı bir artır
          lcd.clear();        // EKRANI SADECE SAYFA DEĞİŞTİĞİNDE TEMİZLE (ÖNEMLİ)
          
          if(page >= maxPage){ // Eğer maksimum sayfaya ulaştıysak başa dön
            page = 0;

           }
        }
    }
//}

lastButtonState = buttonReading;

 //int chk = DHT11_sensor.read(DHT11_pin);
 soilData = digitalRead(soilsensorPin);
 rainData = analogRead(rainsensorPin);
 fireData = digitalRead(firesensorPin);


 switch(page){
    case 0:
     screenMainPage();
     break;

    case 1:
    screenFirePage();
    break;

    case 2:
    screenDHT11Page();
    break;

    case  3:
    screenSoilPage();
    break;

    case 4:
    screenDistancePage();
    break;
    
     case 5:
    screenRainPage();
    break;

    
  




 }
}

void screenMainPage() {
  lcd.setCursor(0, 0);
  lcd.print("TDV AKILLI EV");
  lcd.setCursor(0, 1);
  lcd.print("SISTEM NORMAL");
}



void screenFirePage(){
  
  if (fireData == 0){
    digitalWrite(greenLed,LOW);

    digitalWrite(buzzerPin,HIGH);
    digitalWrite(redLed,HIGH);
    delay(300);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(redLed,LOW);
    delay(300);

    lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("YANGIN DURUMU"); //LCD Ekranımızın ilk satırına "YANGIN DURUMU" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda " YANGIN DURUMU" yazısı ile YANGIN durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("YANGIN VAR"); //LCD Ekranımızın alt satırına "YANGIN VAR" yazısını yazdırıyoruz
    Serial.println("ALEV GÖZLEMLENDİ"); //Seri Ekranımıza "ALEV GÖZLEMLENDİ" yazısını yazdırıyoruz
}
  else
   {
    
    
    digitalWrite(greenLed,HIGH);
    lcd.clear(); //LCD Ekranımızı temizliyoruz
    lcd.print("YANGIN DURUMU"); //LCD Ekranımızın ilk satırına "YANGIN DURUMU" yazısını yazdırıyoruz
    lcd.setCursor(0, 1); //LCD Ekranımızda " YANGIN DURUMU" yazısı ile YANGIN durumunu belirten yazılar aynı satıra sığmayacağı için bir satır boşluk bırakıyoruz
    lcd.print("YANGIN YOK "); //LCD Ekranımızın alt satırına "YANGIN YOK" yazısını yazdırıyoruz
    Serial.println("ALEV GÖZLEMLENMEDİ"); //Seri Ekranımıza "ALEV GÖZLEMLENMEDİ" yazısını yazdırıyoruz

   
}
 




}

void screenRainPage(){
  if (rainData > rainesikData) {

     
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(blueLed,HIGH);
    delay(100);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(blueLed,LOW);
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
    digitalWrite(blueLed,LOW);

}

   delay(200);
}




void screenDHT11Page(){
  lcd.clear();                               //LCD ekranı temizler
  int chk = DHT11_sensor.read(dhtsensorPin);   /*read() fonksiyonu belirtilen pin (D2) üzerinden sensörle iletişim kurar ve sıcaklık ile nem değerlerini DHT11_sensor.humidity ve 
                                            DHT11_sensor.temperature değişkenlerine kaydeder.
                                            chk değişkeni, okumanın başarılı olup olmadığını gösteren bir durum kodu alır (örneğin 0 = başarılı).*/
 
  
  
  // DHT11 nem değerini lcd'ye yazdırıyoruz.
  lcd.setCursor(0,0);                      /*LCD’nin 1. satırının (0. satır, 0. sütun) başına gidip "Nem Orani:" metnini yazar.
                                             Ekranın ilk satırında sabit başlık görünsün diye.*/
  
  lcd.print("Nem Orani:"); 
  
  
  lcd.setCursor(10,0);                        //Aynı satırın 10. sütununa geçer ve sensörden okunan nem değerini ekrana yazar.
  lcd.print((float)DHT11_sensor.humidity, 2); //(float) dönüştürmesi sayıyı ondalıklı gösterir.
                                               //(,2 )→ virgülden sonra 2 basamak gösterileceğini belirtir.
  
 
   
   
   // DHT11 sıcaklık değerini lcd'ye yazdırıyoruz.
  lcd.setCursor(0,1);                            //LCD’nin ikinci satırına (satır 1, sütun 0) “Sicaklik:” başlığını yazar.
  
  lcd.print("Sicaklik:");
  
  
  
  lcd.setCursor(9,1);                           //Aynı satırda biraz boşluk bırakıp sensörden okunan sıcaklık değerini ekrana yazar.
                                                //Yine 2 ondalık basamakla görüntülenir.
  lcd.print((float)DHT11_sensor.temperature, 2);   
   
  // 1 saniye bekliyoruz. 1 saniyede bir veriler ekrana yazdırılacak.
  delay(1000);
 }




void screenDistancePage(){

    digitalWrite(trigPin, LOW); 
    delayMicroseconds(5);        //trig pin 5 µs boyunca LOW yapılarak sensörün sıfırlanması sağlanır.
    digitalWrite(trigPin, HIGH); 
    delayMicroseconds(10);       //Sensöre 10 µs HIGH sinyali verilir.Bu sensöre ultrasonik ses dalgası yollaması için tetikleme sinyalidir.
    digitalWrite(trigPin, LOW);  //Ölçüm başlasın diye pin tekrar LOW yapılır.
    timeData = pulseIn(echoPin, HIGH);   /*echo pin HIGH olduğu süre ölçülür.
                                    Bu süre ses dalgasının: hedefe gitmesi  çarpması geri gelmesi için geçen toplam süredir (mikrosaniye).*/



    distanceData = (timeData /29.1)/2;     /*Ses havada 340 m/s hızla gider → 29.1 µs’de 1 cm yol alır.
                                Bu nedenle:

                                süre / 29.1 = toplam gidiş–dönüş mesafesi

                                /2 → sadece gidiş mesafesi (yani gerçek uzaklık)*/

    if(distanceData<4){
  
      distanceData=4;
     } //HC-SR04 sensör minimum 2 cm ölçer ama güvenli değer 4 cm'dir. 4 cm’den düşük ölçerse 4 olarak sabitleniyor.

    else if(distanceData>100){
      distanceData=100;
      } //Ekranda daha düzgün görünmesi için maksimum değer 100 cm ile sınırlandırılmış.

    
    
    if(distanceData < 10){
      digitalWrite(greenLed,HIGH);
      digitalWrite(blueLed,LOW);
      digitalWrite(redLed,LOW);
     
        }
    else if (10< distanceData < 30){
      digitalWrite(greenLed,LOW);
      digitalWrite(blueLed,HIGH);
      
      }
    else {
      digitalWrite(greenLed,LOW);
      digitalWrite(blueLed,LOW);
      digitalWrite(redLed,HIGH);
      //digitalWrite(redLed,LOW);
    }

  lcd.clear();
  lcd.setCursor(0,0); 
  lcd.print("MESAFE OLCER");  //birinci satırın başına gidilir → mesafe ölçer yazılır.
  
  lcd.setCursor(0,1);  //İkinci satırın başına gidilir → ölçülen mesafe yazılır.
  lcd.print(distanceData);  // mesafe değişkenini zaten ölçülen olarak atamıştık.
  
  lcd.setCursor(4,1);  // ikinci satırın 4 bloğuna gelir ve cm yazar 
  lcd.print("cm");    
    delay(500);  // 0,5 ms beklyip tekrardan yazım yapar.

}



void screenSoilPage(){
   if (soilData == true) { //Sensör verisi eşik değerini geçerse if içerisindeki kodlar uygulanır.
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
  













