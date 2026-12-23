#ifndef MOBIL_LISTRIK_H
#define MOBIL_LISTRIK_H

#include "KendaraanListrik.cpp"

// Kelas Konkret, Mobil Listrik
class MobilListrik : public KendaraanListrik {
public:
    MobilListrik(string plat, double kap, double socAwal) : KendaraanListrik(plat, kap, socAwal) {}

    void terimaArus(double kwh) override {
        if (kwh <= 0) return; // abaikan energi negatif/nol
        kwhTerisi += kwh;
        // Proteksi pengisian dihentikan otomatis saat SOC mencapai 100% (Enkapsulasi)
        if (kwhTerisi > kapasitasBaterai) {
            kwhTerisi = kapasitasBaterai;
        }
    }

    double getSOC() override {
        if (kapasitasBaterai <= 0) return 0.0; // hindari pembagian dengan nol
        return (kwhTerisi / kapasitasBaterai) * 100.0;
    }

    double getKapasitasBaterai() override {
        return kapasitasBaterai;
    }
};

#endif
