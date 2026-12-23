#ifndef MOTORLISTRIK_H
#define MOTORLISTRIK_H

#include "KendaraanListrik.h"

class MotorListrik : public KendaraanListrik {
public:
    MotorListrik(std::string plat, double kap, double socAwal);

    void terimaArus(double kwh) override;
    double getSOC() override;
    double getKapasitasBaterai() override;
    double getBatasDayaKW() const override;
};

#endif
