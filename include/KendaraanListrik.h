#ifndef KENDARAANLISTRIK_H
#define KENDARAANLISTRIK_H

#include <string>

// Kelas abstrak kendaraan listrik (CPMK-02: abstraksi)
class KendaraanListrik {
protected:
    std::string platNomor;
    double kapasitasBaterai; // kWh
    double kwhTerisi;        // kWh

    // Tolak energi negatif/nol dan batasi SOC maksimal 100%
    void tambahEnergi(double kwh);

public:
    KendaraanListrik(std::string plat, double kapasitas, double socAwal);
    virtual ~KendaraanListrik();

    virtual void terimaArus(double kwh) = 0;
    virtual double getSOC() = 0;
    virtual double getKapasitasBaterai() = 0;
    virtual double getBatasDayaKW() const = 0;

    std::string getPlat() const;
    double getKwhTerisi() const;
};

#endif
