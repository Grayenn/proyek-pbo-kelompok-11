#ifndef MOBILLISTRIK_H
#define MOBILLISTRIK_H

#include "KendaraanListrik.h"

class MobilListrik : public KendaraanListrik {
public:
    MobilListrik(std::string plat, double kap, double socAwal);

    void terimaArus(double kwh) override;
    double getSOC() override;
    double getKapasitasBaterai() override;
    double getBatasDayaKW() const override;
};

#endif
