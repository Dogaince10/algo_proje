# Malzeme Laboratuvarı Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği Bölümü **Algoritmalar ve Programlama** dersi proje ödevi kapsamında geliştirilen, C dili tabanlı konsol simülasyonudur.

Program açılışında mühendis adı ve laboratuvar sicil numarasını alır; ardından seçilen ısıl deneyi 8 farklı malzeme için ayrı ayrı hesaplayarak **"DENEY TUTANAĞI"** biçiminde sonuçları, fiziksel yorumları ve en yüksek/en düşük sonuç veren malzemeleri ekrana yazdırır.

## Özellikler

- Saf C dili (`C99`), yalnızca standart kütüphaneler (`stdio.h`, `stdlib.h`, `string.h`) ile metin tabanlı konsol arayüzü
- `struct` kullanılmadan paralel dizilerde tutulan 8 malzeme verisi
- Tüm dizi ve metin erişimlerinde köşeli parantez (`[...]`) yerine **pointer aritmetiği** (`*(dizi + i)`)
- Her deneyde 8 elemanlı sonuç dizisi için `malloc` ile dinamik bellek ayırma, `NULL` kontrolü ve işlem sonunda `free` ile serbest bırakma
- Tüm deneylerde ortak `enBuyukEnKucuk` fonksiyonu ile işaretli karşılaştırma (eşitlikte küçük indis korunur)
- Negatif olamayan büyüklükler (`m`, `L0`, `V`, `V0`, `A`, `d`, `P`) için `if` ve `abs`/`fabs` kullanılmadan **ternary operatör (`?:`)** ile mutlak değer dönüşümü
- Sıfıra bölme (`m = 0`, `d = 0`, `P = 0`, `m1 = m2 = 0`), Deney 8'de negatif `deltaT` ve menü dışı seçimlere karşı girdi doğrulaması

## Malzeme Verileri

| İndis | Malzeme | Özgül Isı `c` (J/kg·K) | Özkütle `ρ` (kg/m³) | Boyca Uzama `α` (1/K) | Isı İletkenliği `k` (W/m·K) |
| :---: | :--- | :---: | :---: | :---: | :---: |
| 0 | Alüminyum | 900 | 2700 | `23 × 10⁻⁶` | 237 |
| 1 | Bakır | 385 | 8960 | `17 × 10⁻⁶` | 401 |
| 2 | Demir | 450 | 7870 | `12 × 10⁻⁶` | 80 |
| 3 | Gümüş | 235 | 10490 | `19 × 10⁻⁶` | 429 |
| 4 | Altın | 129 | 19300 | `14 × 10⁻⁶` | 318 |
| 5 | Kurşun | 128 | 11340 | `29 × 10⁻⁶` | 35 |
| 6 | Titanyum | 523 | 4510 | `8.6 × 10⁻⁶` | 22 |
| 7 | Cam | 840 | 2500 | `9 × 10⁻⁶` | 1.0 |

> Suyun özgül ısısı `C_SU = 4186.0` J/kg·K olarak tanımlanmıştır.

## Simülasyondaki Deneyler

| No | Deney | Girdiler | Formül | Çıktı Birimi |
| :-: | :--- | :--- | :--- | :--- |
| 1 | Isı Miktarı Deneyi | `m`, `ΔT` | `Q = m · c · ΔT` | J |
| 2 | Sıcaklık Değişimi Deneyi | `Q`, `m` | `ΔT = Q / (m · c)` | °C |
| 3 | Kütle Ölçüm Deneyi | `V` | `m = ρ · V` | kg |
| 4 | Isı Sığası Deneyi | `V` | `C = ρ · V · c` | J/K |
| 5 | Boyca Uzama Deneyi | `L₀`, `ΔT` | `ΔL = L₀ · α · ΔT`, `L = L₀ + ΔL` | mm (`ΔL`), m (`L`) |
| 6 | Hacimce Genleşme Deneyi | `V₀`, `ΔT` | `ΔV = V₀ · (3α) · ΔT` | cm³ |
| 7 | Isı İletimi Deneyi | `A`, `d`, `T₁`, `T₂` | `P = k · A · (T₁ - T₂) / d` | W |
| 8 | Isıtıcı Süresi Deneyi | `m`, `ΔT`, `P` | `t = (m · c · ΔT) / P` | s ve `dk : sn` |
| 9 | Isıl Denge (Kalorimetre) Deneyi | `m₁`, `T₁`, `m₂`, `T₂` | `T_son = (m₁·c·T₁ + m₂·c_su·T₂) / (m₁·c + m₂·c_su)` | °C |

## Derleme ve Çalıştırma

GCC kullanarak derlemek için:

```bash
gcc -std=c99 -Wall -Wextra main.c -o simulasyon
```

Windows PowerShell üzerinde çalıştırmak için:

```powershell
gcc -std=c99 -Wall -Wextra main.c -o simulasyon.exe
.\simulasyon.exe
```

## Dosya Yapısı

- `main.c`: Tüm deney fonksiyonları, girdi doğrulama ve konsol simülasyonu kaynak kodu
- `README.md`: Proje tanıtım ve kullanım dokümanı
- `.gitignore`: Derleme çıktılarını hariç tutan Git yapılandırması
