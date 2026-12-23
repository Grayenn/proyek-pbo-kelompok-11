#ifndef STANDARDCHARGINGAC_H
#define STANDARDCHARGINGAC_H

#include <iostream>
#include <iomanip>
#include "DispenserPengisi.cpp"

class StandardChargingAC : public DispenserPengisi {
public:
    StandardChargingAC(int id) : DispenserPengisi(id, "Standard Charging (AC)", 7.4) {}

    void salurkanDayaBerdasarkanWaktu(double durasiMenit, double& outKwhTerisi, double& outDurasiAktif) override {
        if (kendaraanTerpasang != nullptr) {
            if (durasiMenit <= 0) {
                outKwhTerisi = 0.0;
                outDurasiAktif = 0.0;
                cout << "\n[Error] Durasi pengisian harus lebih dari 0 menit!\n";
                return;
            }
            double kwhKurang = kendaraanTerpasang->getKapasitasBaterai() - kendaraanTerpasang->getKwhTerisi();
            double kwhDirencanakan = (dayaOutputKW / 60.0) * durasiMenit;

            if (kwhDirencanakan > kwhKurang) {
                outKwhTerisi = kwhKurang;
                outDurasiAktif = (kwhKurang / dayaOutputKW) * 60.0;
            } else {
                outKwhTerisi = kwhDirencanakan;
                outDurasiAktif = durasiMenit;
            }

            cout << "\n[Dispenser #" << idDispenser << " - " << jenisDispenser << "] Menyalurkan daya selama "
                 << fixed << setprecision(1) << outDurasiAktif << " menit...\n";

            // Eksekusi polimorfik memanggil terimaArus() sesuai jenis kendaraan (CPMK-02)
            kendaraanTerpasang->terimaArus(outKwhTerisi);
        } else {
            cout << "[Error] Tidak ada kendaraan di slot dispenser!\n";
        }
    }
};

#endif
