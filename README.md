# Sistem Manajemen & Transaksi SPKLU

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue) ![Proyek Akhir PBO](https://img.shields.io/badge/Proyek%20Akhir-PBO%202026-green)

Simulasi Stasiun Pengisian Kendaraan Listrik Umum (SPKLU) berbasis konsol yang menerapkan konsep Pemrograman Berorientasi Objek dengan C++17. Proyek ini juga memiliki versi web sederhana.

**Mata kuliah:** Pemrograman Berorientasi Objek (Proyek 5)  
**Dosen pengampu:** Nur Alfi Ekowati, S.Kom., M.Sc.  
**Program studi:** Teknik Komputer, Fakultas Teknik, Universitas Jenderal Soedirman

## Daftar Isi

- [Anggota Kelompok](#anggota-kelompok)
- [Fitur](#fitur)
- [Penerapan Konsep PBO](#penerapan-konsep-pbo)
- [Struktur Repositori](#struktur-repositori)
- [Cara Menjalankan](#cara-menjalankan)
- [Pengujian](#pengujian)
- [Keterbatasan](#keterbatasan)

## Anggota Kelompok

Kelompok 11

| No | Nama | NIM |
| --- | --- | --- |
| 1 | Septia Fitri Ramadhani | H1H025019 |
| 2 | Rian Nur Hidayat | H1H025020 |
| 3 | Hanif Ihya Raharjo | H1H025021 |
| 4 | Dimas Adi Saputra | H1H025026 |

## Fitur

- Mendukung tiga jenis kendaraan: mobil, motor, dan bus listrik.
- Menyediakan empat dispenser: dua DC dan dua AC.
- Mengisi daya berdasarkan durasi atau hingga penuh, dengan batas SOC 100%.
- Menghitung energi (kWh) dan tagihan, lalu mencetak struk.
- Memvalidasi masukan pengguna.

| Dispenser | ID | Daya | Tarif per kWh |
| --- | --- | --- | --- |
| Fast Charging (DC) | 1, 2 | 50 kW | Rp2.500 |
| Standard Charging (AC) | 3, 4 | 7,4 kW | Rp2.000 |

Batas daya terima kendaraan (asumsi simulasi): mobil 100 kW, motor 7,4 kW, bus 150 kW.

## Penerapan Konsep PBO

| Konsep | Penerapan |
| --- | --- |
| Komposisi | `StasiunSPKLU` memiliki `TransformatorDaya` dan `ProteksiArusLebih` |
| Agregasi | `StasiunSPKLU` menyimpan `DispenserPengisi`, dan `DispenserPengisi` menyimpan `KendaraanListrik` |
| Asosiasi | `SesiPengisian` menggunakan `GerbangPembayaran` |
| Enkapsulasi | Atribut `private`/`protected` dengan validasi nilai |
| Pewarisan | `MobilListrik`, `MotorListrik`, `BusListrik`, `FastChargingDC`, `StandardChargingAC` |
| Abstraksi | Kelas abstrak `KendaraanListrik` dan `DispenserPengisi` |
| Polimorfisme | `terimaArus()` dan `salurkanDayaBerdasarkanWaktu()` |

Diagram kelas lengkap tersedia di [`doc/uml_class_diagram.png`](doc/uml_class_diagram.png).

## Struktur Repositori

```
proyek-pbo-kelompok-11/
├── include/    # Berkas header (.h)
├── src/        # Implementasi C++ (.cpp) dan versi web (index.html)
├── test/       # Pengujian skenario dan program demo
├── doc/        # Laporan akhir dan diagram UML
└── README.md
```

## Cara Menjalankan

**Prasyarat:** g++ yang mendukung C++17. Di Windows, gunakan Git Bash.

Jalankan perintah berikut dari folder utama repositori.

```bash
# Program utama
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o spklu
./spklu
```

**Versi web:** buka `src/index.html` di peramban.

## Pengujian

```bash
# Skenario pengujian
g++ -std=c++17 -Iinclude test/test_skenario.cpp $(ls src/*.cpp | grep -v main.cpp) -o test_skenario
./test_skenario

# Demo komposisi, agregasi, dan polimorfisme
g++ -std=c++17 -Iinclude test/demo.cpp $(ls src/*.cpp | grep -v main.cpp) -o demo
./demo
```

| Skenario | Hasil yang diharapkan |
| --- | --- |
| Mobil 60 kWh, SOC 20%, DC, 30 menit | 25 kWh, SOC 61,7%, Rp62.500 |
| Motor 3 kWh, SOC 50%, AC, penuh | 1,5 kWh, 12,2 menit, Rp3.000 |
| Mobil 60 kWh, SOC 50%, AC, 60 menit | 7,4 kWh, SOC 62,3%, Rp14.800 |
| Bus 300 kWh, SOC 100%, DC, penuh | 0 kWh, Rp0 |
| Masukan tidak valid | Ditolak dan diminta ulang |

## Keterbatasan

- Transformator dan proteksi arus lebih belum membatasi proses pengisian.
- Saldo pengguna belum diverifikasi.
- Dispenser belum dapat dicopot dari stasiun.
- Program utama melayani satu kendaraan setiap kali dijalankan.
