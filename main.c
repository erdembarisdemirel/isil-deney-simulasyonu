/* Isil Deney Simulasyonu - Algoritmalar ve Programlama proje odevi
 * Erdem Baris Demirel
 * Derleme: gcc -std=c99 -Wall -Wextra main.c -o deney */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 8
#define C_SU 4186.0
#define CIZGI "------------------------------------\n"

/* Turkce karakterler UTF-8'de 2 bayt tuttugu icin hizalamayi elle yapiyoruz */
void adYaz(const char *s)
{
    int uzunluk = 0;
    const char *p;
    for (p = s; *p != '\0'; p++)
        if ((*p & 0xC0) != 0x80) uzunluk++;
    printf("%s%*s: ", s, 11 - uzunluk, "");
}

/* Gecerli bir sayi girilene kadar sorar */
void oku(const char *mesaj, double *x)
{
    char satir[128], fazla;
    char *virgul;
    for (;;) {
        printf("%s > ", mesaj);
        fflush(stdout);
        if (fgets(satir, sizeof satir, stdin) == NULL) exit(0);
        virgul = strchr(satir, ',');          /* 2,5 yazilirsa 2.5 olsun */
        if (virgul != NULL) *virgul = '.';
        if (sscanf(satir, "%lf %c", x, &fazla) == 1) return;
        printf("Uyarı: Lütfen sayı giriniz.\n");
    }
}

/* Negatif olamayan buyuklukler: ternary ile mutlak deger */
void pozitifOku(const char *mesaj, double *x)
{
    oku(mesaj, x);
    *x = (*x < 0) ? -*x : *x;
}

void sifirsizOku(const char *mesaj, double *x)
{
    pozitifOku(mesaj, x);
    while (*x == 0) {
        printf("Uyarı: Bu değer sıfır olamaz (sıfıra bölme).\n");
        pozitifOku(mesaj, x);
    }
}

double *diziAyir(void)
{
    double *s = (double *)malloc(N * sizeof(double));
    if (s == NULL) printf("Uyarı: Bellek ayrılamadı!\n");
    return s;
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    int i;
    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}

void tutanakBasligi(const char *ad, const char *sicil)
{
    printf("\n========== DENEY TUTANAĞI ==========\n");
    printf("Mühendis : %s\nSicil No : %s\n", ad, sicil);
}

/* Sonuclari yazdirir, en yuksek/en dusuk malzemeyi bulur */
void raporla(const char **adlar, const double *s, const char *sembol, const char *birim)
{
    int i, enB, enK;
    printf(CIZGI);
    for (i = 0; i < N; i++) {
        adYaz(*(adlar + i));
        printf("%s = %.2f %s\n", sembol, *(s + i), birim);
    }
    enBuyukEnKucuk(s, N, &enB, &enK);
    printf(CIZGI);
    printf("En yüksek : %s (%.2f %s)\n", *(adlar + enB), *(s + enB), birim);
    printf("En düşük  : %s (%.2f %s)\n", *(adlar + enK), *(s + enK), birim);
}

void isiMiktari(const char **adlar, const double *c, const double *m, const double *dT)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *m * *(c + i) * *dT;
    printf("Deney 1  : Isı Miktarı (m = %.2f kg, ΔT = %.2f °C)\n", *m, *dT);
    raporla(adlar, s, "Q", "J");
    printf("Yorum: %s\n", *dT < 0 ? "cisim ısı verdi" : *dT > 0 ? "cisim ısı aldı" : "ısı alışverişi olmadı");
    free(s);
}

void sicaklikDegisimi(const char **adlar, const double *c, const double *Q, const double *m)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *Q / (*m * *(c + i));
    printf("Deney 2  : Sıcaklık Değişimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    raporla(adlar, s, "ΔT", "°C");
    printf("Yorum: %s\n", *Q < 0 ? "ısı verildiği için sıcaklık düşer" : "özgül ısısı küçük olan daha çok ısınır");
    free(s);
}

void kutleOlcumu(const char **adlar, const double *ro, const double *V)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *(ro + i) * *V;
    printf("Deney 3  : Kütle Ölçümü (V = %g m³)\n", *V);
    raporla(adlar, s, "m", "kg");
    printf("Yorum: aynı hacimde özkütlesi büyük olan daha ağırdır\n");
    free(s);
}

void isiSigasi(const char **adlar, const double *ro, const double *c, const double *V)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *(ro + i) * *V * *(c + i);
    printf("Deney 4  : Isı Sığası (V = %g m³)\n", *V);
    raporla(adlar, s, "C", "J/K");
    printf("Yorum: ısı sığası büyük cismi 1 K ısıtmak daha çok enerji ister\n");
    free(s);
}

void boycaUzama(const char **adlar, const double *alfa, const double *L0, const double *dT)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *L0 * *(alfa + i) * *dT * 1000.0;   /* mm */
    printf("Deney 5  : Boyca Uzama (L0 = %.2f m, ΔT = %.2f °C)\n", *L0, *dT);
    raporla(adlar, s, "ΔL", "mm");
    printf("Son boylar:\n");
    for (i = 0; i < N; i++) {
        adYaz(*(adlar + i));
        printf("L = %.6f m\n", *L0 + *(s + i) / 1000.0);
    }
    printf("Yorum: %s\n", *dT < 0 ? "soğuyan çubuklar kısaldı" : *dT > 0 ? "ısınan çubuklar uzadı" : "boy değişmedi");
    free(s);
}

void hacimGenlesmesi(const char **adlar, const double *alfa, const double *V0, const double *dT)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *V0 * 3.0 * *(alfa + i) * *dT * 1e6;   /* cm3 */
    printf("Deney 6  : Hacimce Genleşme (V0 = %g m³, ΔT = %.2f °C)\n", *V0, *dT);
    raporla(adlar, s, "ΔV", "cm³");
    printf("Yorum: %s\n", *dT < 0 ? "cisimler büzüldü" : *dT > 0 ? "cisimler genleşti" : "hacim değişmedi");
    free(s);
}

void isiIletimi(const char **adlar, const double *k, const double *A, const double *d,
                const double *T1, const double *T2)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *(k + i) * *A * (*T1 - *T2) / *d;
    printf("Deney 7  : Isı İletimi (A = %g m², d = %g m, T1 = %.2f °C, T2 = %.2f °C)\n", *A, *d, *T1, *T2);
    raporla(adlar, s, "P", "W");
    printf("Yorum: %s\n", *T1 < *T2 ? "eksi işaret: ısı T2 tarafından T1 tarafına akar"
                        : *T1 > *T2 ? "ısı sıcak taraftan soğuk tarafa akar" : "ısı akışı yok");
    free(s);
}

void isiticiSuresi(const char **adlar, const double *c, const double *m, const double *dT, const double *P)
{
    int i;
    long sn;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++) *(s + i) = *m * *(c + i) * *dT / *P;
    printf("Deney 8  : Isıtıcı Süresi (m = %.2f kg, ΔT = %.2f °C, P = %.2f W)\n", *m, *dT, *P);
    raporla(adlar, s, "t", "s");
    printf("Dakika : saniye biçiminde:\n");
    for (i = 0; i < N; i++) {
        sn = (long)(*(s + i) + 0.5);
        adYaz(*(adlar + i));
        printf("%ld:%02ld\n", sn / 60, sn % 60);
    }
    printf("Yorum: süresi uzun olan malzeme daha çok enerji ister\n");
    free(s);
}

void isilDenge(const char **adlar, const double *c, const double *m1, const double *T1,
               const double *m2, const double *T2)
{
    int i;
    double *s = diziAyir();
    if (s == NULL) return;
    for (i = 0; i < N; i++)
        *(s + i) = (*m1 * *(c + i) * *T1 + *m2 * C_SU * *T2) / (*m1 * *(c + i) + *m2 * C_SU);
    printf("Deney 9  : Isıl Denge (m1 = %.2f kg, T1 = %.2f °C, m2 = %.2f kg, T2 = %.2f °C)\n", *m1, *T1, *m2, *T2);
    raporla(adlar, s, "Tson", "°C");
    if (*T1 > *T2) printf("Yorum: malzeme ısı verdi, su ısı aldı\n");
    else if (*T1 < *T2) printf("Yorum: malzeme ısı aldı, su ısı verdi\n");
    else printf("Yorum: ısı alışverişi olmadı\n");
    free(s);
}

int main(void)
{
    const char *malzemeler[8] = {"Alüminyum", "Bakır", "Demir", "Gümüş", "Altın", "Kurşun", "Titanyum", "Cam"};
    const double ozgulIsi[8] = {900, 385, 450, 235, 129, 128, 523, 840};
    const double ozkutle[8] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    const double uzama[8] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    const double iletkenlik[8] = {237, 401, 80, 429, 318, 35, 22, 1.0};
    char ad[64], sicil[32];
    double secim, a, b, x, y;
    int sayac = 0;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    printf("=== ISIL DENEY SİMÜLASYONU ===\nMühendisin adı > ");
    fflush(stdout);
    if (fgets(ad, sizeof ad, stdin) == NULL) return 0;
    *(ad + strcspn(ad, "\r\n")) = '\0';
    printf("Laboratuvar sicil no > ");
    fflush(stdout);
    if (fgets(sicil, sizeof sicil, stdin) == NULL) return 0;
    *(sicil + strcspn(sicil, "\r\n")) = '\0';

    for (;;) {
        printf("\n------------- MENÜ -------------\n"
               "1. Isı Miktarı       2. Sıcaklık Değişimi\n"
               "3. Kütle Ölçümü      4. Isı Sığası\n"
               "5. Boyca Uzama       6. Hacimce Genleşme\n"
               "7. Isı İletimi       8. Isıtıcı Süresi\n"
               "9. Isıl Denge        0. Çıkış\n");
        oku("Seçiminiz", &secim);
        if (secim == 0) break;
        if (secim < 1 || secim > 9 || secim != (int)secim) {
            printf("Uyarı: Menü dışı seçim! 0-9 arasında giriniz.\n");
            continue;
        }
        switch ((int)secim) {
        case 1:
            pozitifOku("Kütle m (kg)", &a);
            oku("Sıcaklık değişimi ΔT (°C)", &b);
            tutanakBasligi(ad, sicil);
            isiMiktari(malzemeler, ozgulIsi, &a, &b);
            break;
        case 2:
            oku("Verilen ısı Q (J)", &a);
            sifirsizOku("Kütle m (kg)", &b);
            tutanakBasligi(ad, sicil);
            sicaklikDegisimi(malzemeler, ozgulIsi, &a, &b);
            break;
        case 3:
            pozitifOku("Hacim V (m³)", &a);
            tutanakBasligi(ad, sicil);
            kutleOlcumu(malzemeler, ozkutle, &a);
            break;
        case 4:
            pozitifOku("Hacim V (m³)", &a);
            tutanakBasligi(ad, sicil);
            isiSigasi(malzemeler, ozkutle, ozgulIsi, &a);
            break;
        case 5:
            pozitifOku("İlk boy L0 (m)", &a);
            oku("Sıcaklık değişimi ΔT (°C)", &b);
            tutanakBasligi(ad, sicil);
            boycaUzama(malzemeler, uzama, &a, &b);
            break;
        case 6:
            pozitifOku("İlk hacim V0 (m³)", &a);
            oku("Sıcaklık değişimi ΔT (°C)", &b);
            tutanakBasligi(ad, sicil);
            hacimGenlesmesi(malzemeler, uzama, &a, &b);
            break;
        case 7:
            pozitifOku("Alan A (m²)", &a);
            sifirsizOku("Kalınlık d (m)", &b);
            oku("Sıcak taraf T1 (°C)", &x);
            oku("Soğuk taraf T2 (°C)", &y);
            tutanakBasligi(ad, sicil);
            isiIletimi(malzemeler, iletkenlik, &a, &b, &x, &y);
            break;
        case 8:
            pozitifOku("Kütle m (kg)", &a);
            oku("Sıcaklık artışı ΔT (°C)", &b);
            while (b < 0) {
                printf("Uyarı: Isıtıcı soğutma yapamaz, ΔT negatif olamaz.\n");
                oku("Sıcaklık artışı ΔT (°C)", &b);
            }
            sifirsizOku("Güç P (W)", &x);
            tutanakBasligi(ad, sicil);
            isiticiSuresi(malzemeler, ozgulIsi, &a, &b, &x);
            break;
        case 9:
            for (;;) {
                pozitifOku("Malzeme kütlesi m1 (kg)", &a);
                oku("Malzeme sıcaklığı T1 (°C)", &x);
                pozitifOku("Su kütlesi m2 (kg)", &b);
                oku("Su sıcaklığı T2 (°C)", &y);
                if (a != 0 || b != 0) break;
                printf("Uyarı: m1 ve m2 birlikte sıfır olamaz, tekrar giriniz.\n");
            }
            tutanakBasligi(ad, sicil);
            isilDenge(malzemeler, ozgulIsi, &a, &x, &b, &y);
            break;
        }
        sayac++;
    }
    printf("\n=== OTURUM ÖZETİ ===\nMühendis: %s (%s)\nYapılan deney sayısı: %d\n", ad, sicil, sayac);
    return 0;
}
