#ifndef STASIUNSPKLU_H
#define STASIUNSPKLU_H

#include <string>
#include <vector>
#include "DispenserPengisi.h"
#include "ProteksiArusLebih.h"
#include "TransformatorDaya.h"

class StasiunSPKLU {
private:
    std::string namaStasiun;
    TransformatorDaya transformator;                // komposisi
    ProteksiArusLebih proteksi;                     // komposisi
    std::vector<DispenserPengisi*> daftarDispenser; // agregasi

public:
    StasiunSPKLU(std::string nama, double kapTransformator, double batasArus);
    ~StasiunSPKLU();

    void tambahDispenser(DispenserPengisi* dispenser);
    void infoStasiun() const;
    DispenserPengisi* cariDispenser(int id);
};

#endif
