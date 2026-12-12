#ifndef SENSOR_SUHU_H
#define SENSOR_SUHU_H

#include <stdbool.h>

/* Batas maksimum sensor yang dapat dikelola sesuai spesifikasi */
#define MAX_SENSOR 20

/* Ambang batas persentase temperatur untuk menentukan status operasi */
#define BATAS_PERSEN_WARNING  80.0f
#define BATAS_PERSEN_OVERHEAT 100.0f

/* Konstanta konversi suhu ke satuan Celsius */
#define OFFSET_KELVIN         273.15f
#define OFFSET_FAHRENHEIT     32.0f
#define FAKTOR_FAHRENHEIT_NUM 5.0f
#define FAKTOR_FAHRENHEIT_DEN 9.0f

/* ADT Record: menyimpan data mentah dan hasil evaluasi 1 sensor temperatur panel */
typedef struct {
    char kodeSensor[10];      /* Kode unik otomatis, misal: T01, T02, T03 */
    char namaPanel[50];       /* Nama panel listrik yang dipantau */
    int jenisSensor;          /* 1 = Celsius (°C), 2 = Fahrenheit (°F), 3 = Kelvin (K) */
    float nilaiSensor;        /* Nilai pembacaan awal dari sensor */
    float batasTemperatur;    /* Batas maksimum temperatur yang diizinkan (°C) */
    float temperaturAktual;   /* Hasil konversi temperatur dalam satuan °C */
    float persentaseTemp;     /* Persentase temperatur aktual terhadap batas (%) */
    float kelebihanTemp;      /* Selisih suhu saat status OVERHEAT (°C) */
    char status[15];          /* Status temperatur: NORMAL, WARNING, atau OVERHEAT */
} SensorTemperatur;

/* ADT Array of Record: menyimpan kumpulan sensor aktif dan kapasitas N */
typedef struct {
    SensorTemperatur data[MAX_SENSOR];
    int jumlahAktif;          /* Jumlah sensor yang sudah berhasil diinput */
    int kapasitasMaks;        /* Target jumlah sensor N (rentang 1 s.d. 20) */
} DaftarSensorTemp;

/* === MODUL INISIALISASI & VALIDASI === */
/* Menginisialisasi daftar sensor kosong dengan batas kapasitas N */
void createDaftarSensorTemp(DaftarSensorTemp *D, int N);

/* Memastikan jumlah sensor N berada pada rentang 1..20 */
bool isValidJumlahN(int N);

/* Memastikan pilihan menu utama hanya 1, 2, atau 3 */
bool isValidMenu(int opsi);

/* Memeriksa kode sensor tidak kosong */
bool isKodeValid(const char kode[]);

/* Memeriksa nama panel tidak kosong */
bool isNamaPanelValid(const char nama[]);

/* Memeriksa kode jenis sensor berada pada rentang 1..3 */
bool isJenisSensorValid(int jenis);

/* Memeriksa nilai sensor dan batas temperatur bernilai lebih besar dari 0 */
bool isNilaiBatasValid(float nilaiSensor, float batasTemperatur);

/* Menggabungkan seluruh aturan validasi data satu sensor temperatur */
bool isDataSensorTempValid(const SensorTemperatur *S);

/* === MODUL KOMPUTASI (DIPISAH PER RUMUS AGAR HIGH COHESION) === */
/* Mengonversi nilai pembacaan sensor ke satuan Celsius (°C) sesuai jenis sensor */
float hitungTemperaturAktual(int jenisSensor, float nilaiSensor);

/* Menghitung persentase temperatur: (Temperatur Aktual / Batas Temperatur) x 100% */
float hitungPersentaseTemperatur(float tempAktual, float batasTemp);

/* Menentukan status NORMAL (<80%), WARNING (80%..100%), atau OVERHEAT (>100%) */
void tentukanStatusTemperatur(float persentaseTemp, char statusOut[]);

/* Menghitung kelebihan temperatur khusus jika status OVERHEAT */
float hitungKelebihanTemperatur(float tempAktual, float batasTemp, const char status[]);

/* Menjalankan seluruh tahap komputasi pada satu record sensor temperatur */
void evaluasiSensorTemperatur(SensorTemperatur *S);

/* Mengubah kode jenis sensor (1/2/3) menjadi label nama satuan/sensor */
const char* getNamaJenisSensorTemp(int jenis);

/* === MODUL MANAJEMEN DATA & INPUT === */
/* Mengevaluasi lalu menambahkan satu data sensor ke array jika kapasitas mencukupi */
bool tambahSensorTempKeDaftar(DaftarSensorTemp *D, SensorTemperatur S);

/* Menangani input data sensor temperatur dari keyboard beserta validasi ulang */
void inputDataSensorTemp(DaftarSensorTemp *D);

/* === MODUL REKAPITULASI === */
/* Menghitung rata-rata temperatur aktual (°C) seluruh panel aktif */
float hitungRataRataTemperatur(const DaftarSensorTemp *D);

/* Menjumlahkan kelebihan temperatur hanya pada sensor berstatus OVERHEAT */
float hitungTotalKelebihanTemperatur(const DaftarSensorTemp *D);

/* Menghitung banyaknya sensor yang memiliki status tertentu (NORMAL/WARNING/OVERHEAT) */
int hitungJumlahStatusTemp(const DaftarSensorTemp *D, const char targetStatus[]);

/* Mencari indeks array sensor dengan temperatur aktual tertinggi (-1 jika kosong) */
int cariIndeksTemperaturTertinggi(const DaftarSensorTemp *D);

/* === MODUL LAPORAN / OUTPUT === */
/* Menampilkan informasi awal jenis dan karakteristik sensor temperatur */
void tampilkanHeaderInfoTemp(void);

/* Menampilkan tabel data sensor serta seluruh hasil rekapitulasi ke layar */
void cetakLaporanTemperatur(const DaftarSensorTemp *D);

#endif