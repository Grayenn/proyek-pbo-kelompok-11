#ifndef TRANSFORMATORDAYA_H
#define TRANSFORMATORDAYA_H



// Bagian dari StasiunSPKLU (komposisi)
class TransformatorDaya {
private:
    double kapasitasKW;

public:
    explicit TransformatorDaya(double kap);
    ~TransformatorDaya();
    double getKapasitas() const;
};

#endif
