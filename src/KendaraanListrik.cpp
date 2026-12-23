#ifndef KENDARAAN_LISTRIK_H
#define KENDARAAN_LISTRIK_H

#include <string>
using namespace std;

// Kelas Abstrak, KendaraanListrik (CPMK-02)
class KendaraanListrik {
protected:
    string platNomor;
    double kapasitasBaterai; // dalam kWh (Enkapsulasi)
    double kwhTerisi;        // dalam kWh (Enkapsulasi)

public:
    KendaraanListrik(string plat, double kapasitas, double socAwal)
        : platNomor(plat), kapasitasBaterai(kapasitas) {
        if (socAwal < 0) socAwal = 0;
        if (socAwal > 100) socAwal = 100;
        kwhTerisi = (socAwal / 100.0) * kapasitasBaterai;
    }
    virtual ~KendaraanListrik() {}

    // Method abstrak, virtual void terimaArus(double kwh) = 0
    virtual void terimaArus(double kwh) = 0;
    virtual double getSOC() = 0;
    virtual double getKapasitasBaterai() = 0;

    string getPlat() const { return platNomor; }
    double getKwhTerisi() const { return kwhTerisi; }
};

#endif
