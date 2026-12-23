#ifndef BUSLISTRIK_H
#define BUSLISTRIK_H

#include "KendaraanListrik.h"

class BusListrik : public KendaraanListrik {
public:
    BusListrik(std::string plat, double kap, double socAwal);

    void terimaArus(double kwh) override;
    double getSOC() override;
    double getKapasitasBaterai() override;
    double getBatasDayaKW() const override;
};

#endif
