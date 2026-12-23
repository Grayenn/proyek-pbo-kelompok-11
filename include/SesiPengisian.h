#ifndef SESIPENGISIAN_H
#define SESIPENGISIAN_H

#include <string>
#include "GerbangPembayaran.h"
#include "KendaraanListrik.h"

class SesiPengisian {
private:
    double durasiMenit;
    double energiKwh;
    double tarifPerKwh;

public:
    explicit SesiPengisian(double tarif);
    void setDurasi(double menit);
    void setEnergi(double kwh);
    double hitungTagihan() const;
    // Asosiasi dengan GerbangPembayaran
    void cetakStruk(GerbangPembayaran& gateway, KendaraanListrik* k,
                    std::string namaDispenser, double kwhTerisiSesi);
};

#endif
