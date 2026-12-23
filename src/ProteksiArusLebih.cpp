#ifndef PROTEKSI_ARUS_LEBIH_H
#define PROTEKSI_ARUS_LEBIH_H

// Komponen gardu catu daya (Komposisi Mutlak - CPMK-01)
class ProteksiArusLebih {
private:
    double batasArusMaks;
public:
    ProteksiArusLebih(double batas) : batasArusMaks(batas) {}
    bool cekAman(double arus) const { return arus <= batasArusMaks; }
};

#endif
