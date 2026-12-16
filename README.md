# Isıl Deney Simülasyonu

Bir malzeme mühendisinin laboratuvarda yaptığı ısıl deneyleri taklit eden, C ile yazılmış konsol programı.
Bursa Teknik Üniversitesi, Bilgisayar Mühendisliği, Algoritmalar ve Programlama proje ödevi.

## Özellikler
- 8 malzeme: Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam
- Her deneyde en yüksek ve en düşük sonucu veren malzeme
- Pointer aritmetiği ve dinamik bellek (malloc/free)
- Hatalı giriş kontrolü (negatif değer, sıfıra bölme, menü dışı seçim)

## Deneyler
1. Isı Miktarı
2. Sıcaklık Değişimi
3. Kütle Ölçümü
4. Isı Sığası
5. Boyca Uzama
6. Hacimce Genleşme
7. Isı İletimi
8. Isıtıcı Süresi
9. Isıl Denge (Kalorimetre)

## Derleme ve Çalıştırma
```
gcc -std=c99 -Wall -Wextra main.c -o deney
./deney
```
Windows'ta derledikten sonra `deney.exe` dosyasını çalıştırın.

## Kullanım
Önce mühendisin adı ve sicil numarası girilir, ardından menüden deney seçilir.
`0` seçildiğinde oturum özeti yazdırılır ve program kapanır.
Ondalık sayılar nokta veya virgülle girilebilir.

## Hazırlayan
Erdem Barış Demirel

## Alınan Yardım
Projenin hazırlanmasında yapay zekâ aracından (Claude) yardım alınmıştır.
