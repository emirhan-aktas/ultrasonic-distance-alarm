// =============================================================
//  ULTRASONIK MESAFE ALARMI
//  Kart: Arduino Uno R3
//  HC-SR04 ile mesafe olcer; RGB LED ile 4 bolgede renk,
//  en yakin bolgede buzzer ile uyarir.
//
//  Baglantilar:
//    HC-SR04  TRIG -> D9, ECHO -> D10, VCC 5V, GND
//    RGB LED  R -> D3, G -> D5, B -> D6, ortak bacak GND
//    Buzzer   -> D8, diger bacak GND
//
//  Serial Monitor: 9600 baud
// =============================================================

//---------------- Pin Tanimlari ----------------

const int trigPin = 9;
const int echoPin = 10;

const int redPin   = 3;   // Not: tone() Timer2 kullanir ve D3'te PWM'i bozar.
const int greenPin = 5;   // Kirmizi sadece 0/255 (tam kapali/acik) kullanildigi
const int bluePin  = 6;   // icin sorun olmaz; ara ton gerekirse D9'a tasinmali.

const int buzzerPin = 8;

//---------------- Bolge Esikleri (cm) ----------------

const float GUVENLI_CM  = 100;  // > 100 cm  : yesil
const float DIKKAT_CM   = 50;   // 50-100 cm : sari
const float TEHLIKE_CM  = 20;   // 20-50 cm  : turuncu,  < 20 cm : kirmizi + buzzer

// HC-SR04 en fazla ~4 m olcer: 4 m gidis-donus ~23 ms.
// Zaman asimi olmazsa pulseIn() yanki gelmediginde 1 SANIYE bekler ve 0 doner;
// 0 cm "cok yakin" sayilip yanlis alarm calar.
const unsigned long ECHO_TIMEOUT_US = 30000;

//---------------- Degiskenler ----------------

long duration;
float distance;

//------------------------------------------------

void renk(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // Ultrasonik sensoru tetikle: en az 10 us HIGH darbe
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Yanki suresini olc (zaman asimli)
  duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) {
    // Yanki yok: nesne menzil disinda (ya da sensor kablosu kopuk)
    Serial.println("Mesafe: menzil disi");
    renk(0, 255, 0);          // guvenli kabul et
    noTone(buzzerPin);
    delay(100);
    return;
  }

  // Ses hizi ~343 m/s = 0.0343 cm/us; yol gidis-donus oldugu icin /2
  distance = duration * 0.0343 / 2;

  // Seri Monitore yazdir
  Serial.print("Mesafe: ");
  Serial.print(distance);
  Serial.println(" cm");

  //--------------- LED ve Buzzer ----------------

  if (distance > GUVENLI_CM) {
    renk(0, 255, 0);          // Yesil
    noTone(buzzerPin);
  }
  else if (distance > DIKKAT_CM) {
    renk(255, 255, 0);        // Sari
    noTone(buzzerPin);
  }
  else if (distance > TEHLIKE_CM) {
    renk(255, 120, 0);        // Turuncu
    noTone(buzzerPin);
  }
  else {
    renk(255, 0, 0);          // Kirmizi
    tone(buzzerPin, 1000);
  }

  delay(100);
}
