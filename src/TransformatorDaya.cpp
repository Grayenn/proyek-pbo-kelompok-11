#ifndef TRANSFORMATOR_DAYA_H
#define TRANSFORMATOR_DAYA_H

// Komponen gardu catu daya (Komposisi Mutlak - CPMK-01)
class TransformatorDaya {
private:
    double kapasitasKW;
public:
    TransformatorDaya(double kap) : kapasitasKW(kap) {}
    double getKapasitas() const { return kapasitasKW; }
};

#endif
