#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0
#define METIN_BOYUT 128

/* --- Yardimci Metin ve Girdi Fonksiyonlari --- */

/* Metnin sonundaki yeni satir karakterlerini pointer aritmetigi ile temizler. */
void satirSonuTemizle(char *metin) {
    char *p = metin;
    while (*p != '\0') {
        if (*p == '\n' || *p == '\r') {
            *p = '\0';
            break;
        }
        p++;
    }
}

/* Metnin tamamen bosluklardan olusup olusmadigini kontrol eder. */
int bosMetinMi(const char *metin) {
    const char *p = metin;
    while (*p != '\0') {
        if (*p != ' ' && *p != '\t') {
            return 0;
        }
        p++;
    }
    return 1;
}

/* Kullanicidan bos olmayan bir metin satiri okur. */
void metinOku(const char *istek, char *hedef, int boyut) {
    while (1) {
        printf("%s", istek);
        if (fgets(hedef, boyut, stdin) == NULL) {
            printf("Hata: Girdi okunamadi, tekrar deneyiniz.\n");
            continue;
        }
        satirSonuTemizle(hedef);
        if (bosMetinMi(hedef)) {
            printf("Uyari: Bu alan bos birakilamaz.\n");
            continue;
        }
        break;
    }
}

/* Virgulle yazilan ondalik ayiracini noktaya cevirir (or. 1,5 -> 1.5). */
void virgulNoktayaCevir(char *metin) {
    char *p = metin;
    while (*p != '\0') {
        if (*p == ',') {
            *p = '.';
        }
        p++;
    }
}

/* Kullanicidan gecerli bir double sayi okur. */
double sayiOku(const char *istek) {
    char tampon[METIN_BOYUT];
    char *bitis = NULL;
    double deger = 0.0;

    while (1) {
        printf("%s", istek);
        if (fgets(tampon, METIN_BOYUT, stdin) == NULL) {
            printf("Hata: Girdi okunamadi.\n");
            continue;
        }
        satirSonuTemizle(tampon);
        if (bosMetinMi(tampon)) {
            printf("Uyari: Lutfen sayisal bir deger giriniz.\n");
            continue;
        }
        virgulNoktayaCevir(tampon);
        deger = strtod(tampon, &bitis);

        /* Sayidan sonra yalnizca bosluk kaldigini dogrula */
        while (*bitis == ' ' || *bitis == '\t') {
            bitis++;
        }
        if (*bitis != '\0') {
            printf("Uyari: Gecersiz sayi formati. Tekrar giriniz.\n");
            continue;
        }
        return deger;
    }
}

/* Kullanicidan gecerli bir tam sayi okur (menu secimi icin). */
int tamSayiOku(const char *istek) {
    char tampon[METIN_BOYUT];
    char *bitis = NULL;
    long deger = 0;

    while (1) {
        printf("%s", istek);
        if (fgets(tampon, METIN_BOYUT, stdin) == NULL) {
            printf("Hata: Girdi okunamadi.\n");
            continue;
        }
        satirSonuTemizle(tampon);
        if (bosMetinMi(tampon)) {
            printf("Uyari: Lutfen bir tam sayi giriniz.\n");
            continue;
        }
        deger = strtol(tampon, &bitis, 10);

        while (*bitis == ' ' || *bitis == '\t') {
            bitis++;
        }
        if (*bitis != '\0') {
            printf("Uyari: Gecersiz secim formati. Lutfen tam sayi giriniz.\n");
            continue;
        }
        return (int)deger;
    }
}

/* Ternary operator kullanarak mutlak deger dondurur (if ve abs/fabs kullanilmaz). */
double mutlakDeger(double deger) {
    return (deger < 0.0) ? -deger : deger;
}

/* IEEE 754 -0.0 degerini +0.0'a cevirerek ekranda "-0.00" cikmasini onler. */
double sifirNormalize(double deger) {
    return (deger == 0.0) ? 0.0 : deger;
}

/* Negatif olamayan buyuklukleri okur ve negatif girilirse ternary ile mutlak degere cevirir. */
double negatifOlamazOku(const char *istek) {
    double hamDeger = sayiOku(istek);
    (hamDeger < 0.0)
        ? printf("Uyari: Negatif deger girildi (%.2f); ternary operator ile mutlak degeri (%.2f) alindi.\n",
                 hamDeger, mutlakDeger(hamDeger))
        : 0;
    return mutlakDeger(hamDeger);
}

/* Sifir olamayan ve negatif olamayan buyuklukleri (kutle, kalinlik, guc vb.) okur. */
double sifirdanFarkliPozitifOku(const char *istek, const char *sifirUyarisi) {
    double deger = 0.0;
    while (1) {
        deger = negatifOlamazOku(istek);
        if (deger == 0.0) {
            printf("%s\n", sifirUyarisi);
            continue;
        }
        return deger;
    }
}

/* --- Dinamik Bellek ve Ortak Analiz Fonksiyonlari --- */

/* n elemanli sonuc dizisini malloc ile ayirir ve NULL kontrolu yapar. */
double *sonucDizisiAyir(int n) {
    double *dizi = (double *)malloc((size_t)n * sizeof(double));
    if (dizi == NULL) {
        printf("Hata: Sonuc dizisi icin bellek ayrilamadi (malloc NULL dondu)!\n");
    }
    return dizi;
}

/* En yuksek ve en dusuk sonucu veren malzemenin indislerini bulur.
   Esitlik durumunda indisi kucuk olan malzeme korunur (< ve > kullanilarak). */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* --- Tutanak ve Menu Yazdirma Fonksiyonlari --- */

void tutanakBasligiYazdir(const char *muhendis, const char *sicil, int deneyNo,
                          const char *deneyAdi, const char *girdiOzeti) {
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s\n", muhendis);
    printf("Sicil No : %s\n", sicil);
    printf("Deney %d  : %s (%s)\n", deneyNo, deneyAdi, girdiOzeti);
    printf("------------------------------------\n");
}

void enYuksekEnDusukYazdir(const char *const *malzemeler, const double *sonuclar, int n,
                           const char *birim) {
    int maxIndis = 0;
    int minIndis = 0;

    enBuyukEnKucuk(sonuclar, n, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

void menuYazdir(void) {
    printf("\n================ DENEY MENUSU ================\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
    printf("==============================================\n");
}

/* --- 9 Deney Fonksiyonu --- */

/* 1. Isi Miktari Deneyi: Q = m * c * deltaT */
void deneyIsiMiktari(const char *const *malzemeler, const double *ozgulIsi, int n,
                     const char *muhendis, const char *sicil) {
    double m, deltaT;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 1: Isi Miktari Deneyi ---\n");
    m = negatifOlamazOku("Cismin kutlesi m (kg): ");
    deltaT = sayiOku("Sicaklik degisimi deltaT (C): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        *(sonuclar + i) = sifirNormalize(m * (*(ozgulIsi + i)) * deltaT);
    }

    snprintf(ozet, METIN_BOYUT, "m = %.2f kg, deltaT = %.2f C", m, deltaT);
    tutanakBasligiYazdir(muhendis, sicil, 1, "Isi Miktari", ozet);

    for (i = 0; i < n; i++) {
        printf("%-10s : Q = %12.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "J");

    if (deltaT < 0.0) {
        printf("Yorum     : deltaT < 0 oldugu icin sonuclar negatiftir; cisim isi verdi.\n");
    } else if (deltaT > 0.0) {
        printf("Yorum     : deltaT > 0 oldugu icin cisim isi aldi (ozgul isisi yuksek malzeme daha cok isi gerektirir).\n");
    } else {
        printf("Yorum     : Sicaklik degisimi olmadigindan isi alisverisi gerceklesmedi.\n");
    }

    free(sonuclar);
}

/* 2. Sicaklik Degisimi Deneyi: deltaT = Q / (m * c) */
void deneySicaklikDegisimi(const char *const *malzemeler, const double *ozgulIsi, int n,
                           const char *muhendis, const char *sicil) {
    double q, m;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 2: Sicaklik Degisimi Deneyi ---\n");
    q = sayiOku("Cisme verilen/alinan isi Q (J): ");
    m = sifirdanFarkliPozitifOku("Cismin kutlesi m (kg): ",
                                 "Uyari: Kutle sifir olamaz (sifira bolme hatasi). Lutfen yeniden giriniz.");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        *(sonuclar + i) = sifirNormalize(q / (m * (*(ozgulIsi + i))));
    }

    snprintf(ozet, METIN_BOYUT, "Q = %.2f J, m = %.2f kg", q, m);
    tutanakBasligiYazdir(muhendis, sicil, 2, "Sicaklik Degisimi", ozet);

    for (i = 0; i < n; i++) {
        printf("%-10s : deltaT = %10.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "C");

    if (q > 0.0) {
        printf("Yorum     : Cisim isi aldi ve sicakligi artti; ozgul isisi en dusuk malzeme en fazla isindi.\n");
    } else if (q < 0.0) {
        printf("Yorum     : Cisim isi verdi ve sicakligi dustu; ozgul isisi en dusuk malzemenin sicakligi en cok dustu.\n");
    } else {
        printf("Yorum     : Net isi aktarimi olmadigindan sicaklik degismedi.\n");
    }

    free(sonuclar);
}

/* 3. Kutle Olcum Deneyi: m = rho * V */
void deneyKutleOlcum(const char *const *malzemeler, const double *ozkutle, int n,
                     const char *muhendis, const char *sicil) {
    double v;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 3: Kutle Olcum Deneyi ---\n");
    v = negatifOlamazOku("Numunenin hacmi V (m^3): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        *(sonuclar + i) = (*(ozkutle + i)) * v;
    }

    snprintf(ozet, METIN_BOYUT, "V = %.2f m^3", v);
    tutanakBasligiYazdir(muhendis, sicil, 3, "Kutle Olcumu", ozet);

    for (i = 0; i < n; i++) {
        printf("%-10s : m = %12.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "kg");
    printf("Yorum     : Esit hacimde ozkutlesi buyuk olan malzeme daha agir gelir.\n");

    free(sonuclar);
}

/* 4. Isi Sigasi Deneyi: m = rho * V, C = m * c */
void deneyIsiSigasi(const char *const *malzemeler, const double *ozgulIsi, const double *ozkutle,
                    int n, const char *muhendis, const char *sicil) {
    double v, kutle;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 4: Isi Sigasi Deneyi ---\n");
    v = negatifOlamazOku("Numunenin hacmi V (m^3): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        kutle = (*(ozkutle + i)) * v;
        *(sonuclar + i) = kutle * (*(ozgulIsi + i));
    }

    snprintf(ozet, METIN_BOYUT, "V = %.2f m^3", v);
    tutanakBasligiYazdir(muhendis, sicil, 4, "Isi Sigasi", ozet);

    for (i = 0; i < n; i++) {
        kutle = (*(ozkutle + i)) * v;
        printf("%-10s : m = %10.2f kg | C = %12.2f J/K\n",
               *(malzemeler + i), kutle, *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "J/K");
    printf("Yorum     : Isi sigasi (rho * V * c), ayni hacimdeki numunenin sicakligini 1 K artirmak icin gereken isidir.\n");

    free(sonuclar);
}

/* 5. Boyca Uzama Deneyi: deltaL = L0 * alpha * deltaT, L = L0 + deltaL */
void deneyBoycaUzama(const char *const *malzemeler, const double *uzamaKatsayisi, int n,
                     const char *muhendis, const char *sicil) {
    double l0, deltaT, deltaL_m, sonBoy;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 5: Boyca Uzama Deneyi ---\n");
    l0 = negatifOlamazOku("Cubugun ilk boyu L0 (m): ");
    deltaT = sayiOku("Sicaklik degisimi deltaT (C): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        deltaL_m = l0 * (*(uzamaKatsayisi + i)) * deltaT;
        *(sonuclar + i) = sifirNormalize(deltaL_m * 1000.0); /* mm cinsinden sonuc dizisine yazilir */
    }

    snprintf(ozet, METIN_BOYUT, "L0 = %.2f m, deltaT = %.2f C", l0, deltaT);
    tutanakBasligiYazdir(muhendis, sicil, 5, "Boyca Uzama", ozet);

    for (i = 0; i < n; i++) {
        sonBoy = l0 + (*(sonuclar + i) / 1000.0);
        printf("%-10s : deltaL = %8.2f mm | L = %.6f m\n",
               *(malzemeler + i), *(sonuclar + i), sonBoy);
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "mm");

    if (deltaT > 0.0) {
        printf("Yorum     : Sicaklik artisiyla cubuklar uzadi; boyca uzama katsayisi buyuk malzeme daha cok uzadi.\n");
    } else if (deltaT < 0.0) {
        printf("Yorum     : Sicaklik dususuyle cubuklar kisaldi (buzulme gerceklesti).\n");
    } else {
        printf("Yorum     : Sicaklik degismedigi icin boyda degisim olmadi.\n");
    }

    free(sonuclar);
}

/* 6. Hacimce Genlesme Deneyi: deltaV = V0 * (3 * alpha) * deltaT (cm^3) */
void deneyHacimceGenlesme(const char *const *malzemeler, const double *uzamaKatsayisi, int n,
                          const char *muhendis, const char *sicil) {
    double v0, deltaT;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 6: Hacimce Genlesme Deneyi ---\n");
    v0 = negatifOlamazOku("Cismin ilk hacmi V0 (m^3): ");
    deltaT = sayiOku("Sicaklik degisimi deltaT (C): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        /* 1 m^3 = 1.000.000 cm^3 */
        *(sonuclar + i) = sifirNormalize(v0 * (3.0 * (*(uzamaKatsayisi + i))) * deltaT * 1000000.0);
    }

    snprintf(ozet, METIN_BOYUT, "V0 = %.2f m^3, deltaT = %.2f C", v0, deltaT);
    tutanakBasligiYazdir(muhendis, sicil, 6, "Hacimce Genlesme", ozet);

    for (i = 0; i < n; i++) {
        printf("%-10s : deltaV = %10.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "cm^3");

    if (deltaT > 0.0) {
        printf("Yorum     : Kati malzemeler isininca uc boyutta genlesir; hacim artisi 3*alpha ile orantilidir.\n");
    } else if (deltaT < 0.0) {
        printf("Yorum     : Soguma nedeniyle malzemelerin hacmi kuculdu.\n");
    } else {
        printf("Yorum     : Sicaklik sabit kaldigindan hacim degismedi.\n");
    }

    free(sonuclar);
}

/* 7. Isi Iletimi Deneyi: P = k * A * (T1 - T2) / d */
void deneyIsiIletimi(const char *const *malzemeler, const double *isiIletkenligi, int n,
                     const char *muhendis, const char *sicil) {
    double a, d, t1, t2;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 7: Isi Iletimi Deneyi ---\n");
    a = negatifOlamazOku("Levhanin alani A (m^2): ");
    d = sifirdanFarkliPozitifOku("Levhanin kalinligi d (m): ",
                                 "Uyari: Kalinlik sifir olamaz (sifira bolme hatasi). Lutfen yeniden giriniz.");
    t1 = sayiOku("Sicak tarafin sicakligi T1 (C): ");
    t2 = sayiOku("Soguk tarafin sicakligi T2 (C): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        *(sonuclar + i) = sifirNormalize(((*(isiIletkenligi + i)) * a * (t1 - t2)) / d);
    }

    snprintf(ozet, METIN_BOYUT, "A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C", a, d, t1, t2);
    tutanakBasligiYazdir(muhendis, sicil, 7, "Isi Iletimi", ozet);

    for (i = 0; i < n; i++) {
        printf("%-10s : P = %12.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "W");

    if (t1 > t2) {
        printf("Yorum     : Isi T1'den T2'ye dogru akar; isi iletkenligi (k) yuksek malzemeler isi hizla iletir.\n");
    } else if (t1 < t2) {
        printf("Yorum     : T2 > T1 oldugundan isi akis yonu terstir (sonuclar negatiftir).\n");
    } else {
        printf("Yorum     : Her iki yuzey ayni sicaklikta oldugundan isi iletimi yoktur.\n");
    }

    free(sonuclar);
}

/* 8. Isitici Suresi Deneyi: t = (m * c * deltaT) / P */
void deneyIsiticiSuresi(const char *const *malzemeler, const double *ozgulIsi, int n,
                        const char *muhendis, const char *sicil) {
    double m, deltaT, p;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 8: Isitici Suresi Deneyi ---\n");
    m = negatifOlamazOku("Cismin kutlesi m (kg): ");

    while (1) {
        deltaT = sayiOku("Istenen sicaklik artisi deltaT (C): ");
        if (deltaT < 0.0) {
            printf("Uyari: Isitici sogutma yapamayacagi icin deltaT negatif olamaz. Tekrar giriniz.\n");
            continue;
        }
        break;
    }

    p = sifirdanFarkliPozitifOku("Isiticinin gucu P (W): ",
                                 "Uyari: Guc sifir olamaz (sifira bolme hatasi). Lutfen yeniden giriniz.");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        *(sonuclar + i) = (m * (*(ozgulIsi + i)) * deltaT) / p;
    }

    snprintf(ozet, METIN_BOYUT, "m = %.2f kg, deltaT = %.2f C, P = %.2f W", m, deltaT, p);
    tutanakBasligiYazdir(muhendis, sicil, 8, "Isitici Suresi", ozet);

    for (i = 0; i < n; i++) {
        double toplamSn = *(sonuclar + i);
        int dakika = (int)(toplamSn / 60.0);
        double kalanSn = toplamSn - (dakika * 60.0);
        printf("%-10s : t = %10.2f s (%d dk : %05.2f sn)\n",
               *(malzemeler + i), toplamSn, dakika, kalanSn);
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "s");
    printf("Yorum     : Ozgul isisi yuksek olan malzemeyi ayni sicaklik artisina getirmek daha uzun surer.\n");

    free(sonuclar);
}

/* 9. Isil Denge (Kalorimetre) Deneyi: T_son = (m1*c*T1 + m2*c_su*T2) / (m1*c + m2*c_su) */
void deneyIsilDenge(const char *const *malzemeler, const double *ozgulIsi, int n,
                    const char *muhendis, const char *sicil) {
    double m1, t1, m2, t2;
    double *sonuclar;
    char ozet[METIN_BOYUT];
    int i;

    printf("\n--- Deney 9: Isil Denge (Kalorimetre) Deneyi ---\n");
    while (1) {
        m1 = negatifOlamazOku("Malzeme kutlesi m1 (kg): ");
        m2 = negatifOlamazOku("Su kutlesi m2 (kg): ");
        if (m1 == 0.0 && m2 == 0.0) {
            printf("Uyari: m1 ve m2 birlikte sifir olamaz (payda sifir olur). Iki degeri yeniden giriniz.\n");
            continue;
        }
        break;
    }
    t1 = sayiOku("Malzemenin ilk sicakligi T1 (C): ");
    t2 = sayiOku("Suyun ilk sicakligi T2 (C): ");

    sonuclar = sonucDizisiAyir(n);
    if (sonuclar == NULL) {
        return;
    }

    for (i = 0; i < n; i++) {
        double c = *(ozgulIsi + i);
        *(sonuclar + i) = ((m1 * c * t1) + (m2 * C_SU * t2)) / ((m1 * c) + (m2 * C_SU));
    }

    snprintf(ozet, METIN_BOYUT, "m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C", m1, t1, m2, t2);
    tutanakBasligiYazdir(muhendis, sicil, 9, "Isil Denge (Kalorimetre)", ozet);

    for (i = 0; i < n; i++) {
        printf("%-10s : T_son = %8.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enYuksekEnDusukYazdir(malzemeler, sonuclar, n, "C");

    if (t1 > t2) {
        printf("Yorum     : malzeme isi verdi, su isi aldi.\n");
    } else if (t1 < t2) {
        printf("Yorum     : su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum     : isi alisverisi olmadi.\n");
    }

    free(sonuclar);
}

/* --- Ana Program --- */

int main(void) {
    /* Sekiz malzeme Bolum 2.0'daki sira ve degerlerle paralel dizilerde tutulur (struct yok). */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0,
        129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0,
        19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6,
        14e-6, 29e-6, 8.6e-6, 9e-6
    };
    const double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0,
        318.0, 35.0, 22.0, 1.0
    };

    char muhendisAdi[METIN_BOYUT];
    char sicilNo[METIN_BOYUT];
    int secim = -1;
    int yapilanDeneySayisi = 0;

    printf("=====================================================\n");
    printf("  MALZEME LABORATUVARI ISIL DENEY SIMULASYONU\n");
    printf("=====================================================\n");

    metinOku("Muhendisin Adi Soyadi : ", muhendisAdi, METIN_BOYUT);
    metinOku("Laboratuvar Sicil No  : ", sicilNo, METIN_BOYUT);

    while (1) {
        menuYazdir();
        secim = tamSayiOku("Seciminiz (0-9): ");

        if (secim == 0) {
            printf("\n========== OTURUM OZETI ==========\n");
            printf("Muhendis            : %s\n", muhendisAdi);
            printf("Sicil No            : %s\n", sicilNo);
            printf("Yapilan Deney Sayisi: %d\n", yapilanDeneySayisi);
            printf("Simulasyon sonlandirildi. Iyi calismalar.\n");
            break;
        }

        switch (secim) {
            case 1:
                deneyIsiMiktari(malzemeler, ozgulIsi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 2:
                deneySicaklikDegisimi(malzemeler, ozgulIsi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 3:
                deneyKutleOlcum(malzemeler, ozkutle, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 4:
                deneyIsiSigasi(malzemeler, ozgulIsi, ozkutle, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 5:
                deneyBoycaUzama(malzemeler, uzamaKatsayisi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 6:
                deneyHacimceGenlesme(malzemeler, uzamaKatsayisi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 7:
                deneyIsiIletimi(malzemeler, isiIletkenligi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 8:
                deneyIsiticiSuresi(malzemeler, ozgulIsi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 9:
                deneyIsilDenge(malzemeler, ozgulIsi, MALZEME_SAYISI, muhendisAdi, sicilNo);
                yapilanDeneySayisi++;
                break;
            default:
                printf("Uyari: Gecersiz menu secimi (%d). Lutfen 0 ile 9 arasinda bir deger giriniz.\n", secim);
                break;
        }
    }

    return 0;
}
