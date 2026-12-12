
 // ---------- 1- KUTUPHANELER ----------
#include <Stepper.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// ---------- 2- PIN TANIMLAMALARI ----------

// Kat butonlari
const int buton1 = 4;
const int buton2 = 5;
const int buton3 = 6;

// Kat LED'leri
const int led1 = 13;
const int led2 = 12;
const int led3 = 11;

// TCRT5000 sensorleri
const int sensor1 = A2;
const int sensor2 = A1;
const int sensor3 = A0;

// ULN2003A motor surucusu
const int motorPin1 = 10;
const int motorPin2 = 9;
const int motorPin3 = 8;
const int motorPin4 = 7;

// ---------- 3- SISTEM AYARLARI ----------

const int sensorEsik = 500;
const int motorAdimSayisi = 2048;
const int motorHizi = 8;
const int yukariEkAdim = 5714;
const int asagiEkAdim = 5357;

const long birKatAdim = 12143;
const long adimToleransi = 500;

// ---------- 4- MODUL TANIMLAMALARI ----------

Stepper motor(motorAdimSayisi, motorPin1, motorPin3,
              motorPin2, motorPin4);

LiquidCrystal_I2C lcd(0x27, 16, 2);

SoftwareSerial sesSeri(2, 3);

DFRobotDFPlayerMini player;

bool sesHazir = false;

// ---------- 5- MEVCUT KAT BILGISI ----------

int mevcutKat = 0;

// ---------- 6- SENSOR OKUMA FONKSIYONU ----------

// ---------- SENSOR OKUMA FONKSIYONLARI ----------

int katOku() {
  if (analogRead(sensor1) < sensorEsik) {
    return 1;
  }

  if (analogRead(sensor2) < sensorEsik) {
    return 2;
  }

  if (analogRead(sensor3) < sensorEsik) {
    return 3;
  }

  return 0;
}

bool hedefSensorAlgiladi(int kat) {
  if (kat == 1) {
    return analogRead(sensor1) < sensorEsik;
  }

  if (kat == 2) {
    return analogRead(sensor2) < sensorEsik;
  }

  if (kat == 3) {
    return analogRead(sensor3) < sensorEsik;
  }

  return false;
}

// ---------- 7- LED FONKSIYONLARI ----------

void ledleriSondur() {
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
}

void ledYak(int kat) {
  ledleriSondur();

  if (kat == 1) {
    digitalWrite(led1, HIGH);
  }

  if (kat == 2) {
    digitalWrite(led2, HIGH);
  }

  if (kat == 3) {
    digitalWrite(led3, HIGH);
  }
}

// ---------- 8- LCD FONKSIYONLARI ----------

void lcdKatGoster(int kat) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Asansor Sistemi");

  lcd.setCursor(0, 1);
  lcd.print("Bulundugu Kat: ");
  lcd.print(kat);
}

// Hareket yonunu ve hedef kati gosterir.
void lcdHareketGoster(int yon, int hedefKat) {
  lcd.clear();
  lcd.setCursor(0, 0);

  if (yon == 1) {
    lcd.print("Yukari Cikiyor");
  } else {
    lcd.print("Asagi Iniyor");
  }

  lcd.setCursor(0, 1);
  lcd.print("Hedef Kat: ");
  lcd.print(hedefKat);
}

// ---------- 9- MOTORU DURDURMA ----------

void motoruBirak() {
  digitalWrite(motorPin1, LOW);
  digitalWrite(motorPin2, LOW);
  digitalWrite(motorPin3, LOW);
  digitalWrite(motorPin4, LOW);
}

// ---------- 10- SES FONKSIYONLARI ----------

// 0001.mp3 -> Birinci kat
// 0002.mp3 -> Ikinci kat
// 0003.mp3 -> Ucuncu kat
// 0004.mp3 -> Asansor yukari cikiyor
// 0005.mp3 -> Asansor asagi iniyor
// 0006.mp3 -> Asansor hazir

void sesCal(int dosyaNo) {
  if (sesHazir == true) {
    player.playMp3Folder(dosyaNo);

    // Sesin tamamlanmasi icin bekle.
    delay(3000);
  }
}

void katSesiCal(int kat) {
  sesCal(kat);
}

// ---------- 11- HEDEF KATA GITME ----------


void kataGit(int hedefKat) {

  int sensorKat = katOku();
  int yon = 1;
  long sayac = 0;
  int ekAdim = 0;

  // Baslangic kati kontrolu
  if (sensorKat == 0) {

    mevcutKat = 0;
    ledleriSondur();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Kat bilinmiyor");
    lcd.setCursor(0, 1);
    lcd.print("Sensoru kontrol");

    return;
  }

  mevcutKat = sensorKat;

  // Kabin zaten hedef kattaysa
  if (hedefKat == mevcutKat) {
    ledYak(mevcutKat);
    lcdKatGoster(mevcutKat);
    return;
  }

  // Toplam hareket siniri
  long adimSiniri =
    abs(hedefKat - mevcutKat) * birKatAdim
    + adimToleransi;

  // Hareket yonunu belirle
if (hedefKat > mevcutKat) {
  yon = 1;
  ekAdim = yukariEkAdim;
} else {
  yon = -1;
  ekAdim = asagiEkAdim;

  if (hedefKat == 1) {
    ekAdim = ekAdim + 360;
  }
}

  lcdHareketGoster(yon, hedefKat);
  ledleriSondur();

  // Hareket anonsu
  if (yon == 1) {
    sesCal(4);
  } else {
    sesCal(5);
  }

  // Hedef sensor algilayana kadar hareket
  while (hedefSensorAlgiladi(hedefKat) == false
         && sayac < adimSiniri) {

    motor.step(yon);
    sayac++;
  }

  // Hedef sensor algilandiysa ek hareket
  if (hedefSensorAlgiladi(hedefKat) == true) {

    Serial.println("Hedef sensor algilandi.");
    Serial.println("Hizalama basladi.");

    int ekSayac = 0;

    while (ekSayac < ekAdim
           && sayac < adimSiniri) {

      motor.step(yon);

      ekSayac++;
      sayac++;
    }

    motoruBirak();

    // Hizalama tamamlandi mi?
    if (ekSayac == ekAdim
        && hedefSensorAlgiladi(hedefKat)) {

      mevcutKat = hedefKat;

      ledYak(mevcutKat);
      lcdKatGoster(mevcutKat);
      katSesiCal(mevcutKat);

      Serial.print("Ulasilan kat: ");
      Serial.println(mevcutKat);

      Serial.print("Toplam adim: ");
      Serial.println(sayac);

      return;
    }
  }

  // Hareket basarisiz olursa
  motoruBirak();
  mevcutKat = 0;
  ledleriSondur();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hareket hatasi");
  lcd.setCursor(0, 1);
  lcd.print("Sensoru kontrol");

  Serial.println("Hedef kata ulasilamadi.");
}


// ---------- 12- SETUP ----------

void setup() {

  // Butonlar
  pinMode(buton1, INPUT_PULLUP);
  pinMode(buton2, INPUT_PULLUP);
  pinMode(buton3, INPUT_PULLUP);

  // LED'ler
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  // Motor pinleri
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(motorPin3, OUTPUT);
  pinMode(motorPin4, OUTPUT);

  motor.setSpeed(motorHizi);

  Serial.begin(9600);

  // LCD baslatma
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Asansor Sistemi");

  lcd.setCursor(0, 1);
  lcd.print("Baslatiliyor");

  ledleriSondur();
  motoruBirak();

  // DFPlayer baslatma
  sesSeri.begin(9600);

  if (player.begin(sesSeri)) {

    sesHazir = true;

    player.volume(15);

    Serial.println("DFPlayer hazir.");

  } else {

    sesHazir = false;

    Serial.println("DFPlayer bulunamadi!");
  }

  delay(1000);

  // Baslangic katini belirle.
  mevcutKat = katOku();

  if (mevcutKat != 0) {

    ledYak(mevcutKat);
    lcdKatGoster(mevcutKat);

  } else {

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Asansor Sistemi");

    lcd.setCursor(0, 1);
    lcd.print("Kat bekleniyor");
  }

  // Acilis anonsu
  sesCal(6);

  Serial.println("Asansor sistemi basladi.");
}

// ---------- 13- LOOP ----------

void loop() {

  int sensorKat = katOku();

  // Yalnizca kat degistiginde ekrani guncelle.
  if (sensorKat != 0 && sensorKat != mevcutKat) {

    mevcutKat = sensorKat;

    ledYak(mevcutKat);
    lcdKatGoster(mevcutKat);
  }

  // Birinci kat butonu
  if (digitalRead(buton1) == LOW) {
    kataGit(1);
    delay(250);
  }

  // Ikinci kat butonu
  if (digitalRead(buton2) == LOW) {
    kataGit(2);
    delay(250);
  }

  // Ucuncu kat butonu
  if (digitalRead(buton3) == LOW) {
    kataGit(3);
    delay(250);
  }
}
