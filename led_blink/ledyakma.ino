int led= 2; // led in pin girişini tanıttık
void setup() 
{ 
pinMode(led,OUTPUT); // çıkış pini olrak kullanılacağını belirtir
} 
void loop()
{ 
digitalWrite(led,HIGH); // 2.pine güç verir
delay(1000); // 
digitalWrite(led,LOW); // 2.pine güç akışını keser
delay(1000); 
}


