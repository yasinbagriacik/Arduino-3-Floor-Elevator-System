# Audio Setup / Ses Dosyalarının Kurulumu

## Audio System

- Module: DFPlayer Mini
- Storage: 1 GB microSD
- File system: FAT32
- Audio format: MP3
- Voice: Microsoft Emel Neural
- Language: Turkish
- Speech rate: 90%
- DFPlayer volume: 15/30

## File Structure

All audio files must be placed in the `mp3` folder
on the microSD card.

| File | Turkish Announcement | English Translation |
|---|---|---|
| 0001.mp3 | Birinci kat. | First floor. |
| 0002.mp3 | İkinci kat. | Second floor. |
| 0003.mp3 | Üçüncü kat. | Third floor. |
| 0004.mp3 | Asansör yukarı çıkıyor. | Elevator going up. |
| 0005.mp3 | Asansör aşağı iniyor. | Elevator going down. |
| 0006.mp3 | Asansör hazır. | Elevator ready. |

## Audio Playback

The Arduino software uses the playMp3Folder()
function to play the corresponding announcements.

The original audio files are not distributed
in this repository due to licensing considerations.
Users can create their own compatible recordings.

---

## Ses Sisteminin Kurulumu

1. MicroSD kartı FAT32 olarak biçimlendirin.
2. Kart içerisinde `mp3` isimli klasör oluşturun.
3. Yukarıdaki tabloda belirtilen anonsları hazırlayın.
4. Dosyaları dört basamaklı sayılarla isimlendirin.
5. Ses dosyalarını mp3 klasörüne kopyalayın.
6. MicroSD kartı DFPlayer Mini modülüne takın.

Prototipte Türkçe Microsoft Emel Neural kadın sesi
kullanılmıştır.

Ses dosyaları, yeniden dağıtım koşulları nedeniyle
bu depoda doğrudan paylaşılmamaktadır. Kullanıcılar
kendi uyumlu ses kayıtlarını oluşturabilirler.
