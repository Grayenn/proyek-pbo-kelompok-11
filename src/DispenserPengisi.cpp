#ifndef DISPENSER_PENGISI_H
#define DISPENSER_PENGISI_H

#include <string>
#include "KendaraanListrik.cpp"
using namespace std;

// Kelas Abstrak, DispenserPengisi (Agregasi ke KendaraanListrik - CPMK-01 & CPMK-02)
class DispenserPengisi {
protected:
    int idDispenser;
    string jenisDispenser;
    double dayaOutputKW;
    KendaraanListrik* kendaraanTerpasang; // Agregasi ke KendaraanListrik*

public:
    DispenserPengisi(int id, string jenis, double daya)
        : idDispenser(id), jenisDispenser(jenis), dayaOutputKW(daya), kendaraanTerpasang(nullptr) {}
    virtual ~DispenserPengisi() {}

    void pasangKendaraan(KendaraanListrik* k) { kendaraanTerpasang = k; }
    void lepasKendaraan() { kendaraanTerpasang = nullptr; }

    KendaraanListrik* getKendaraan() const { return kendaraanTerpasang; }
    int getId() const { return idDispenser; }
    string getJenisDispenser() const { return jenisDispenser; }
    double getDayaOutput() const { return dayaOutputKW; }

    virtual void salurkanDayaBerdasarkanWaktu(double durasiMenit, double& outKwhTerisi, double& outDurasiAktif) = 0;
};

#endif
