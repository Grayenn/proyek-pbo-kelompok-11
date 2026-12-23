#ifndef PROTEKSIARUSLEBIH_H
#define PROTEKSIARUSLEBIH_H



// Bagian dari StasiunSPKLU (komposisi)
class ProteksiArusLebih {
private:
    double batasArusMaks;

public:
    explicit ProteksiArusLebih(double batas);
    ~ProteksiArusLebih();
    bool cekAman(double arus) const;
};

#endif
