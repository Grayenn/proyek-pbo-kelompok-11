#ifndef STASIUN_SPKLU_H
#define STASIUN_SPKLU_H

#include <iostream>
#include <string>
#include <vector>
#include "TransformatorDaya.cpp"
#include "ProteksiArusLebih.cpp"
#include "DispenserPengisi.cpp"
using namespace std;

// Komposisi (Transformator, Proteksi) & Agregasi (Dispenser) - CPMK-01
class StasiunSPKLU {
private:
    string namaStasiun;
    TransformatorDaya transformator;           // Komposisi Mutlak
    ProteksiArusLebih proteksi;                // Komposisi Mutlak
    vector<DispenserPengisi*> daftarDispenser; // Agregasi Dispenser

public:
    StasiunSPKLU(string nama, double kapTransformator, double batasArus)
        : namaStasiun(nama), transformator(kapTransformator), proteksi(batasArus) {}

    ~StasiunSPKLU() {
        for (auto d : daftarDispenser) delete d;
    }

    void tambahDispenser(DispenserPengisi* dispenser) {
        daftarDispenser.push_back(dispenser);
    }

    void infoStasiun() const {
        cout << "========================================\n";
        cout << "    SISTEM MANAJEMEN STASIUN " << namaStasiun << "\n";
        cout << "========================================\n";
        cout << "Kapasitas Transformator : " << transformator.getKapasitas() << " kW\n";
        cout << "Jumlah Slot Dispenser   : " << daftarDispenser.size() << "\n";
        cout << "----------------------------------------\n";
    }

    DispenserPengisi* cariDispenser(int id) {
        for (auto d : daftarDispenser) {
            if (d->getId() == id) return d;
        }
        return nullptr;
    }
};

#endif
