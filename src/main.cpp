#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "KendaraanListrik.cpp"
#include "MobilListrik.cpp"
#include "MotorListrik.cpp"
#include "BusListrik.cpp"
#include "DispenserPengisi.cpp"
#include "FastChargingDC.cpp"
#include "StandardChargingAC.cpp"
#include "GerbangPembayaran.cpp"
#include "SesiPengisian.cpp"
#include "StasiunSPKLU.cpp"

using namespace std;

// FUNGSI BANTU VALIDASI INPUT
static void bersihkanInput() {
    if (cin.eof()) {
        cout << "\n[Error] Input berakhir tiba-tiba, program dihentikan.\n";
        exit(1);
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Membaca bilangan bulat dalam rentang [minVal, maxVal]
static int bacaInt(const string& pesan, int minVal, int maxVal) {
    while (true) {
        cout << pesan;
        int nilai;
        if (cin >> nilai && nilai >= minVal && nilai <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "[Error] Masukkan angka bulat antara " << minVal << " dan " << maxVal << ".\n";
        bersihkanInput();
    }
}

// Membaca bilangan desimal dalam rentang [minVal, maxVal]
static double bacaDouble(const string& pesan, double minVal, double maxVal) {
    while (true) {
        cout << pesan;
        double nilai;
        if (cin >> nilai && nilai >= minVal && nilai <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
        cout << "[Error] Masukkan angka antara " << minVal << " dan " << maxVal << ".\n";
        bersihkanInput();
    }
}

// PROGRAM UTAMA / DRIVER PROGRAM (CPMK-03 / Skenario Uji)
int main() {
    // Inisialisasi Stasiun SPKLU (Komposisi Transformator & Proteksi Arus Lebih)
    StasiunSPKLU spklu("SPKLU UNSOED UTAMA", 1500.0, 300.0);

    // Inisialisasi 4 Dispenser (2 Fast Charging DC, 2 Standard Charging AC) - Agregasi
    spklu.tambahDispenser(new FastChargingDC(1));
    spklu.tambahDispenser(new FastChargingDC(2));
    spklu.tambahDispenser(new StandardChargingAC(3));
    spklu.tambahDispenser(new StandardChargingAC(4));

    spklu.infoStasiun();

    // Input Pilihan Jenis Kendaraan
    cout << "Pilih Jenis Kendaraan:\n";
    cout << "1. Mobil Listrik\n";
    cout << "2. Motor Listrik\n";
    cout << "3. Bus Listrik\n";
    int pilihanKendaraan = bacaInt("Pilihan (1 - 3): ", 1, 3);

    cout << "\n=== INPUT DATA KENDARAAN ===\n";
    string platNomor;
    do {
        cout << "Masukkan Plat Nomor Kendaraan           : ";
        getline(cin, platNomor);
        if (cin.eof()) bersihkanInput();
        if (platNomor.empty()) cout << "[Error] Plat nomor tidak boleh kosong.\n";
    } while (platNomor.empty());

    double kapasitasBaterai = bacaDouble("Masukkan Kapasitas Total Baterai (kWh)  : ", 0.1, 1000.0);
    double socAwal = bacaDouble("Masukkan Persentase Baterai Saat Ini (%) : ", 0.0, 100.0);

    // Menampilkan pilihan dispenser
    cout << "\n=== PILIH DISPENSER PENGISIAN (AGREGASI SLOT) ===\n";
    cout << "- Dispenser ID 1 : Fast Charging (DC) [50 kW]\n";
    cout << "- Dispenser ID 2 : Fast Charging (DC) [50 kW]\n";
    cout << "- Dispenser ID 3 : Standard Charging (AC) [7.4 kW]\n";
    cout << "- Dispenser ID 4 : Standard Charging (AC) [7.4 kW]\n";
    int pilihanDispenser = bacaInt("Pilih Nomor Dispenser tujuan (1 - 4)    : ", 1, 4);

    cout << "\nPilih Mode Waktu Pengisian:\n";
    cout << "1. Masukkan jumlah menit tertentu\n";
    cout << "2. Full (Otomatis hingga 100% baterai dengan proteksi overcharge)\n";
    int opsiWaktu = bacaInt("Pilihan Mode (1/2): ", 1, 2);

    DispenserPengisi* dispenserPilihan = spklu.cariDispenser(pilihanDispenser);

    if (dispenserPilihan != nullptr) {
        // Alokasi objek kendaraan secara polimorfik berdasarkan pilihan user
        KendaraanListrik* kendaraanUser = nullptr;

        if (pilihanKendaraan == 1) {
            kendaraanUser = new MobilListrik(platNomor, kapasitasBaterai, socAwal);
        } else if (pilihanKendaraan == 2) {
            kendaraanUser = new MotorListrik(platNomor, kapasitasBaterai, socAwal);
        } else {
            kendaraanUser = new BusListrik(platNomor, kapasitasBaterai, socAwal);
        }

        // Memasang kendaraan ke slot dispenser (Agregasi)
        dispenserPilihan->pasangKendaraan(kendaraanUser);

        double durasiMenit = 0.0;
        double kwhTerisiSesi = 0.0;
        double durasiAktif = 0.0;

        if (opsiWaktu == 1) {
            durasiMenit = bacaDouble("Masukkan durasi pengisian (dalam menit)  : ", 0.1, 1440.0);
            dispenserPilihan->salurkanDayaBerdasarkanWaktu(durasiMenit, kwhTerisiSesi, durasiAktif);
        } else {
            // Opsi Full, pengisian dibatasi hingga 100% SOC (Enkapsulasi & Proteksi)
            double kwhKurang = kendaraanUser->getKapasitasBaterai() - kendaraanUser->getKwhTerisi();
            durasiMenit = (kwhKurang / dispenserPilihan->getDayaOutput()) * 60.0;
            if (durasiMenit > 0.0) {
                dispenserPilihan->salurkanDayaBerdasarkanWaktu(durasiMenit, kwhTerisiSesi, durasiAktif);
            } else {
                cout << "\n[Info] Baterai sudah penuh (100%), tidak ada energi yang perlu diisi.\n";
            }
        }

        // Tentukan tarif per kWh berdasarkan jenis dispenser (DC fast charging lebih mahal)
        double tarifPerKwh = (dispenserPilihan->getJenisDispenser().find("Fast") != string::npos) ? 2500.0 : 2000.0;

        // Inisialisasi Sesi Pengisian & Asosiasi dengan Gerbang Pembayaran
        SesiPengisian sesi(tarifPerKwh);
        sesi.setDurasi(durasiAktif);
        sesi.setEnergi(kwhTerisiSesi);

        GerbangPembayaran gateway;
        sesi.cetakStruk(gateway, kendaraanUser, dispenserPilihan->getJenisDispenser(), kwhTerisiSesi);

        // Dealokasi memori
        delete kendaraanUser;
    }

    return 0;
}
