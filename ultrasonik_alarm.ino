//---------------- Pin Tanımları ----------------

const int trigPin = 9;
const int echoPin = 10;

const int redPin = 3;
const int greenPin = 5;
const int bluePin = 6;

const int buzzerPin = 8;

//---------------- Değişkenler ----------------

long duration;
float distance;

//------------------------------------------------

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

  // Ultrasonik sensörü tetikle
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Yankı süresini ölç
  duration = pulseIn(echoPin, HIGH);

  // Mesafeyi santimetre olarak hesapla
  distance = duration * 0.0343 / 2;

  // Seri Monitöre yazdır
  Serial.print("Mesafe: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Mavi LED kullanılmıyor
  analogWrite(bluePin, 0);

  //--------------- LED ve Buzzer ----------------

  if (distance > 100) {

    // Yeşil
    analogWrite(redPin, 0);
    analogWrite(greenPin, 255);

    noTone(buzzerPin);

  }

  else if (distance > 50) {

    // Sarı
    analogWrite(redPin, 255);
    analogWrite(greenPin, 255);

    noTone(buzzerPin);

  }

  else if (distance > 20) {

    // Turuncu
    analogWrite(redPin, 255);
    analogWrite(greenPin, 120);

    noTone(buzzerPin);

  }

  else {

    // Kırmızı
    analogWrite(redPin, 255);
    analogWrite(greenPin, 0);

    tone(buzzerPin, 1000);

  }

  delay(100);
}