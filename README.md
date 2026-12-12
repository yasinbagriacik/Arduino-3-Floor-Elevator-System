# Arduino 3-Floor Elevator System

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D)
![Version](https://img.shields.io/badge/Version-1.2-blue)
![Mechanical Design](https://img.shields.io/badge/Mechanical_Design-V6-orange)
![Status](https://img.shields.io/badge/Status-Working-success)
![Mechanical License](https://img.shields.io/badge/Mechanical_License-CC_BY_4.0-green)
![Elevator Front View](Elevator_Front_View.jpeg)

[English](#english) | [Türkçe](#türkçe)

---

## English

### Project Overview

This project is a functional three-floor elevator prototype developed using Arduino Uno for the System Analysis and Design course of the Control and Automation Technology program.

The system combines embedded programming, infrared sensors, stepper motor control, mechanical design, position calibration and Turkish voice announcements.

The prototype was physically assembled, calibrated and tested.

### Main Features

- Three-floor elevator control
- Bidirectional stepper motor movement
- TCRT5000 infrared floor detection
- Sensor-based positioning with additional calibrated motor steps
- 16x2 I2C LCD display
- Individual floor indicator LEDs
- Three floor selection buttons
- Six Turkish voice announcements
- DFPlayer Mini audio integration
- Software-based maximum movement limit
- Interlocking 3 mm MDF enclosure
- Lightweight cardboard cabin
- Improved cabin balance and rope attachment

### Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| 28BYJ-48 stepper motor | 1 |
| ULN2003 motor driver | 1 |
| TCRT5000 infrared sensor | 3 |
| 16x2 I2C LCD | 1 |
| DFPlayer Mini | 1 |
| 1 GB microSD card | 1 |
| 0.5 W speaker | 1 |
| Push button | 3 |
| Red, green and blue LEDs | 3 |
| 330 ohm resistor | 3 |
| 1 kΩ resistor | 1 |
| Breadboard | 1 |
| 3 mm MDF enclosure | 1 |
| Lightweight cardboard cabin | 1 |
| 3D-printed motor holder | 1 |
| 3D-printed winding shaft | 1 |
| 3D-printed sensor holder | 3 |

### Pin Configuration

| Arduino Pin | Component |
|---|---|
| D2 | DFPlayer TX |
| D3 | DFPlayer RX through 1 kΩ resistor |
| D4 | Floor 1 button |
| D5 | Floor 2 button |
| D6 | Floor 3 button |
| D7 | ULN2003 IN4 |
| D8 | ULN2003 IN3 |
| D9 | ULN2003 IN2 |
| D10 | ULN2003 IN1 |
| D11 | Floor 3 LED - Blue |
| D12 | Floor 2 LED - Green |
| D13 | Floor 1 LED - Red |
| A0 | Floor 3 sensor |
| A1 | Floor 2 sensor |
| A2 | Floor 1 sensor |
| A4 | LCD SDA |
| A5 | LCD SCL |

The push buttons use the internal INPUT_PULLUP resistors of the Arduino.

### Wiring Diagram

![Wiring Diagram](Elevator_System_V1_2_Wiring.png)

### Mechanical Design

The original elevator design was adapted into an interlocking MDF enclosure suitable for laser cutting.

| Parameter | Value |
|---|---:|
| MDF thickness | 3 mm |
| Internal guide wall height | 530 mm |
| Floor spacing | 170 mm |
| Cabin height | 155 mm |
| Winding shaft diameter | 9 mm |
| Sensor height above floor level | 75 mm |
| Mechanical design version | V6 |

The original heavy 3D-printed cabin was replaced with a lightweight cardboard cabin to reduce motor load.

A durable cord was used for lifting, and its attachment points were repositioned according to the cabin's center of gravity.

### MDF Laser-Cutting Layout

![MDF Cutting Layout](Asansor_V6_Birlesik_Onizleme.png)

### Mechanical and Electronic Assembly

![Internal Assembly](Elevator_Internal_Assembly.jpeg)

### Operating Principle

1. The Arduino initializes the hardware.
2. The current floor is determined using infrared sensors.
3. The corresponding floor LED and LCD information are updated.
4. The user selects a destination floor.
5. The movement direction is determined.
6. The corresponding voice announcement is played.
7. The stepper motor moves the cabin.
8. The destination sensor detects the cabin.
9. Additional calibrated motor steps align the cabin with the floor.
10. The motor stops and the arrival announcement is played.

### Position Calibration

The TCRT5000 sensors detect the cabin before it reaches the correct floor alignment.

To solve this problem, additional motor steps are applied after sensor detection.

An experimental calibration was performed using 1000 motor steps.

| Calibration Parameter | Value |
|---|---:|
| Measured movement | 14 mm |
| Calibration steps | 1000 |
| Approximate steps per mm | 71.43 |
| Floor spacing | 170 mm |
| Calculated steps per floor | 12143 |
| Initial upward alignment steps | 5714 |
| Initial downward alignment steps | 5357 |

This method combines sensor feedback with calibrated stepper motor positioning.

Final alignment values can be adjusted according to the mechanical assembly.

### Voice Announcements

| Audio File | Announcement |
|---|---|
| 0001.mp3 | Birinci kat. |
| 0002.mp3 | İkinci kat. |
| 0003.mp3 | Üçüncü kat. |
| 0004.mp3 | Asansör yukarı çıkıyor. |
| 0005.mp3 | Asansör aşağı iniyor. |
| 0006.mp3 | Asansör hazır. |

The audio system uses Turkish Microsoft Emel Neural voice announcements.

See [Audio Setup](AUDIO_SETUP.md) for installation instructions.

### Required Arduino Libraries

- Stepper
- Wire
- LiquidCrystal_I2C
- SoftwareSerial
- DFRobotDFPlayerMini

### Troubleshooting and Improvements

| Problem | Solution |
|---|---|
| Incorrect motor rotation | Corrected stepper motor phase sequence |
| Incorrect sensor detection | Adjusted sensor mounting position |
| Premature floor detection | Added calibrated motor steps |
| Incorrect floor alignment | Experimental movement calibration |
| Heavy 3D-printed cabin | Lightweight cardboard cabin |
| Cabin imbalance | Repositioned rope attachment points |
| Unreliable rope attachment | Improved cord and attachment method |
| Intermittent LED operation | Corrected loose cable connection |
| Power interruption | Corrected reversed motor driver supply connection |

### Demonstration Video

[Watch or download the demonstration video](Elevator_System_V1_2_Demo.mp4)

### Skills and Technologies

- Embedded Systems
- Arduino Programming
- Control and Automation
- Sensor Integration
- Stepper Motor Control
- Position Calibration
- Mechanical Prototyping
- Electronic Assembly
- System Integration
- Troubleshooting
- Technical Documentation

### Credits and References

This project was inspired by the Arduino elevator model published by ArduinoDestek.

The original motor holder, winding shaft and TCRT5000 sensor holder were used.

The MDF enclosure, interlocking rear panel, internal guide walls, control software, sensor positioning and cabin design were adapted and developed for this prototype.

- [ArduinoDestek - Original Project](https://arduinodestek.com/arduino-ile-asansor-maketi-yapimi/)
- [Thingiverse - Original Design Files](https://www.thingiverse.com/thing:5484349/files)

The original mechanical design is licensed under CC BY 4.0.

See [Mechanical Design License](MECHANICAL_LICENSE.md) for detailed attribution and licensing information.

### Project Status

- Hardware integration: Completed
- Mechanical assembly: Completed
- Sensor calibration: Completed
- Voice announcements: Completed
- Three-floor operation: Tested
- Current software version: V1.2
- Current mechanical design: V6

This project is an educational prototype, not a certified elevator control system. It must not be used to transport people or heavy loads.

---

## Türkçe

### Proje Hakkında

Bu proje, Kontrol ve Otomasyon Teknolojisi programı Sistem Analizi ve Tasarımı dersi kapsamında geliştirilen Arduino kontrollü üç katlı bir asansör maketidir.

Proje kapsamında elektronik montaj, mikrodenetleyici programlama, sensör entegrasyonu, step motor kontrolü, mekanik tasarım ve konum kalibrasyonu birlikte uygulanmıştır.

Sistem fiziksel olarak kurulmuş ve test edilmiştir.

### Projenin Özellikleri

- Üç katlı otomatik asansör kontrolü
- Çift yönlü step motor hareketi
- TCRT5000 kızılötesi kat sensörleri
- Sensör sonrası ilave adımlarla hassas konumlandırma
- 16x2 I2C LCD ekran
- Renkli kat gösterge LED'leri
- Üç adet kat seçim butonu
- Altı farklı Türkçe sesli anons
- DFPlayer Mini ses sistemi
- Yazılımsal maksimum hareket sınırı
- 3 mm MDF geçmeli gövde
- Hafif karton kabin
- Ağırlık merkezine göre düzenlenen ip bağlantısı

### Mekanik Tasarım

Orijinal asansör tasarımı, lazer kesime uygun 3 mm MDF geçmeli bir yapıya dönüştürülmüştür.

Arka panel ve iç kılavuz duvarlar V6 mekanik tasarım kapsamında yeniden düzenlenmiştir.

| Özellik | Değer |
|---|---:|
| MDF kalınlığı | 3 mm |
| İç kılavuz duvar yüksekliği | 530 mm |
| Katlar arası mesafe | 170 mm |
| Kabin yüksekliği | 155 mm |
| İp sarma mili çapı | 9 mm |
| Sensörlerin kat zemininden yüksekliği | 75 mm |

İlk aşamada kullanılan 3D baskı kabin, motor üzerindeki mekanik yükü azaltmak amacıyla hafif karton kabinle değiştirilmiştir.

Kabinin taşınması için dayanıklı tespih ipi kullanılmıştır. İp bağlantı noktaları kabinin ağırlık merkezine göre yeniden konumlandırılarak daha dengeli hareket sağlanmıştır.

### Çalışma Prensibi

1. Arduino sistemi başlatır.
2. Sensörler üzerinden mevcut kat belirlenir.
3. İlgili kat LED'i ve LCD ekran güncellenir.
4. Kullanıcı gitmek istediği katın butonuna basar.
5. Hareket yönü belirlenir.
6. Hareket yönüne uygun sesli anons yapılır.
7. Step motor kabini hedef kata doğru hareket ettirir.
8. Hedef kat sensörü kabini algılar.
9. Motor ilave adımlar atarak kabini kat hizasına getirir.
10. Motor durur, kat LED'i yanar ve varış anonsu yapılır.

### Hassas Kat Konumlandırma

Sensörlerin kabini kat hizasına ulaşmadan algılaması nedeniyle motorun erken durması problemi ortaya çıkmıştır.

Bu sorun, sensör algılamasından sonra motorun belirli sayıda ilave adım atması sağlanarak çözülmüştür.

Yapılan deneysel kalibrasyonda motorun 1000 adımda kabini 14 mm hareket ettirdiği ölçülmüştür.

| Kalibrasyon Parametresi | Değer |
|---|---:|
| Test adım sayısı | 1000 |
| Ölçülen hareket | 14 mm |
| Bir milimetre için adım | 71,43 |
| Bir kat için hesaplanan adım | 12143 |
| Başlangıç yukarı ilave adım | 5714 |
| Başlangıç aşağı ilave adım | 5357 |

Mekanik sistemin gerçek hareket değerlerine göre hassas konumlandırma ayarları yapılmıştır.

### Karşılaşılan Sorunlar ve Çözümler

| Sorun | Çözüm |
|---|---|
| Motorun yanlış yönde dönmesi | Motor bobin sıralamasının düzeltilmesi |
| Sensörlerin yanlış algılama yapması | Sensör montaj konumunun düzenlenmesi |
| Kabinin erken durması | Sensör sonrası ilave motor adımları |
| Kat hizalama problemi | Deneysel hareket kalibrasyonu |
| 3D baskı kabinin ağır olması | Hafif karton kabin kullanılması |
| Kabinin dengesiz hareket etmesi | İp bağlantı noktalarının değiştirilmesi |
| İp bağlantısının çözülmesi | Dayanıklı ip ve bağlantı iyileştirmesi |
| Kat LED'inin çalışmaması | Gevşek kablonun yeniden bağlanması |
| Besleme kesintisi | Motor sürücüsünün ters besleme bağlantısının düzeltilmesi |

### Ses Sistemi

DFPlayer Mini ve 1 GB microSD kart kullanılarak altı farklı Türkçe sesli anons sisteme entegre edilmiştir.

Ses dosyalarının hazırlanması ve microSD kart kurulumu için [AUDIO_SETUP.md](AUDIO_SETUP.md) dosyasını inceleyebilirsiniz.

### Proje Videosu

[Asansör çalışma videosunu izle veya indir](Elevator_System_V1_2_Demo.mp4)

### Kaynaklar ve Teşekkür

Bu proje ArduinoDestek tarafından yayımlanan Arduino ile Asansör Maketi Yapımı çalışmasından esinlenilerek geliştirilmiştir.

Orijinal motor tutucu, ip sarma mili ve TCRT5000 sensör tutucusu kullanılmıştır.

MDF gövde, geçmeli arka panel, iç kılavuz duvarlar, sensör yerleşimi, kontrol yazılımı ve hafif kabin bu proje kapsamında uyarlanmış ve geliştirilmiştir.

- [ArduinoDestek - Arduino ile Asansör Maketi Yapımı](https://arduinodestek.com/arduino-ile-asansor-maketi-yapimi/)
- [Thingiverse - Orijinal Tasarım Dosyaları](https://www.thingiverse.com/thing:5484349/files)

Orijinal mekanik tasarım CC BY 4.0 lisansına sahiptir.

Ayrıntılı lisans ve kaynak bilgileri için [MECHANICAL_LICENSE.md](MECHANICAL_LICENSE.md) dosyasını inceleyebilirsiniz.

Orijinal tasarımı ve ilham kaynağı için ArduinoDestek'e teşekkür ederim.

### Sonuç

Proje kapsamında çalışan üç katlı bir asansör maketi geliştirilmiştir.

Elektronik, mekanik ve yazılım bileşenleri bir araya getirilerek sensör kontrollü hareket, sesli bildirim ve hassas kat konumlandırma başarıyla uygulanmıştır.

- Yazılım sürümü: V1.2
- Mekanik tasarım sürümü: V6
- Proje durumu: Çalışıyor

Bu sistem eğitim amaçlı bir prototiptir. İnsan veya ağır yük taşımak için tasarlanmamıştır.

---

### Developer / Geliştirici

**Yasin Bağrıaçık**

Control and Automation Technology

Kontrol ve Otomasyon Teknolojisi

2026
