#ifndef FASTCHARGINGDC_H
#define FASTCHARGINGDC_H

#include "DispenserPengisi.h"

class FastChargingDC : public DispenserPengisi {
public:
    explicit FastChargingDC(int id);
    void salurkanDayaBerdasarkanWaktu(double durasiMenit, double& outKwhTerisi,
                                      double& outDurasiAktif) override;
};

#endif
