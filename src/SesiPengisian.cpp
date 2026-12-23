#ifndef SESI_PENGISIAN_CPP
#define SESI_PENGISIAN_CPP

#include <iostream>
#include <iomanip>
#include <string>
#include "KendaraanListrik.cpp"
#include "GerbangPembayaran.cpp"
#include "FormatUang.cpp"
using namespace std;

class SesiPengisian {
private:
    double durasiMenit;
    double energiKwh;
    double tarifPerKwh;
public:
    SesiPengisian(double tarif) : durasiMenit(0.0), energiKwh(0.0), tarifPerKwh(tarif) {}

    void setDurasi(double menit) { durasiMenit = menit; }
    void setEnergi(double kwh) { energiKwh = kwh; }

    // Tagihan berdasarkan energi (kWh), bukan durasi
    double hitungTagihan() const { return energiKwh * tarifPerKwh; }

    // Asosiasi dengan GerbangPembayaran: pembayaran diproses dulu, lalu struk dicetak (CPMK-01)
    void cetakStruk(GerbangPembayaran& gateway, KendaraanListrik* k, string namaDispenser, double kwhTerisiSesi) {
        double tagihan = hitungTagihan();
        gateway.verifikasiDanCetak(tagihan);

        cout << fixed;
        cout << "\n========================================\n";
        cout << "         STRUK TRANSAKSI SPKLU          \n";
        cout << "========================================\n";
        cout << "Nomor Plat          : " << k->getPlat() << "\n";
        cout << "Jenis Charger       : " << namaDispenser << "\n";
        cout << "Durasi Pengisian    : " << setprecision(1) << durasiMenit << " menit\n";
        cout << "Energi Masuk        : " << setprecision(2) << kwhTerisiSesi << " kWh\n";
        cout << "Kapasitas Baterai   : " << setprecision(2) << k->getKapasitasBaterai() << " kWh\n";
        cout << "SOC Akhir           : " << setprecision(1) << k->getSOC() << " %\n";
        cout << "Tarif per kWh       : " << formatRupiah(tarifPerKwh) << "\n";
        cout << "----------------------------------------\n";
        cout << "Total Tagihan       : " << formatRupiah(tagihan) << "\n";
        cout << "Status Pembayaran   : LUNAS\n";
        cout << "========================================\n\n";
    }
};

#endif
