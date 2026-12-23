#ifndef DISPENSERPENGISI_H
#define DISPENSERPENGISI_H

#include <string>
#include "KendaraanListrik.h"

// Kelas abstrak dispenser, mengagregasi KendaraanListrik
class DispenserPengisi {
protected:
    int idDispenser;
    std::string jenisDispenser;
    double dayaOutputKW;
    KendaraanListrik* kendaraanTerpasang; // agregasi: tidak di-delete di sini

public:
    DispenserPengisi(int id, std::string jenis, double daya);
    virtual ~DispenserPengisi();

    void pasangKendaraan(KendaraanListrik* k);
    void lepasKendaraan();

    KendaraanListrik* getKendaraan() const;
    int getId() const;
    std::string getJenisDispenser() const;
    double getDayaOutput() const;
    double getDayaEfektif() const; // min(daya dispenser, batas kendaraan)

    virtual void salurkanDayaBerdasarkanWaktu(double durasiMenit, double& outKwhTerisi,
                                              double& outDurasiAktif) = 0;
};

#endif
