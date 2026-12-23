#ifndef STANDARDCHARGINGAC_H
#define STANDARDCHARGINGAC_H

#include "DispenserPengisi.h"

class StandardChargingAC : public DispenserPengisi {
public:
    explicit StandardChargingAC(int id);
    void salurkanDayaBerdasarkanWaktu(double durasiMenit, double& outKwhTerisi,
                                      double& outDurasiAktif) override;
};

#endif
