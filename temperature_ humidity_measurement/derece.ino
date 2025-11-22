




#include <LiquidCrystal_I2C_AvrI2C.h>
#include <dht11.h>
 
LiquidCrystal_I2C_AvrI2C lcd(0x27,16,2);      /*LCD ekranın nesnesi (yani kontrolcüsü) tanımlanıyor.
                                              Parametrelerin anlamı:
                                              0x27: LCD’nin I2C adresi (fabrika ayarına göre genellikle 0x27 veya 0x3F olur)
                                              16: LCD’nin sütun sayısı
                                              2: LCD’nin satır sayısı
                                              Bu satırla birlikte artık lcd nesnesini kullanarak ekrana yazı yazabiliriz.
                                               */
 
 int DHT11_pin=2;                             //dht nin pin girişini yaptık
 
 dht11 DHT11_sensor;                          //DHT11 sensörünü temsil eden bir nesne oluştur

void setup(){
      lcd.begin();                            //LCD’yi başlatır, iletişimi kurar.
      lcd.backlight();                       //LCD’nin arka ışığını açar, böylece yazılar görünür hale gelir.
}
 
void loop(){
  lcd.clear();                               //LCD ekranı temizler
  int chk = DHT11_sensor.read(DHT11_pin);   /*read() fonksiyonu belirtilen pin (D2) üzerinden sensörle iletişim kurar ve sıcaklık ile nem değerlerini DHT11_sensor.humidity ve 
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
 
