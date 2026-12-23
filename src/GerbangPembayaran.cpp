#ifndef GERBANG_PEMBAYARAN_CPP
#define GERBANG_PEMBAYARAN_CPP

#include <iostream>
#include "FormatUang.cpp"

using namespace std;

class GerbangPembayaran {
public:
    bool verifikasiDanCetak(double jumlahTagihan) {
        cout << "\n[PaymentGateway] Memverifikasi saldo dan memproses pembayaran...\n";
        cout << "[PaymentGateway] Status: Pembayaran Lunas Sebesar " << formatRupiah(jumlahTagihan) << "\n";
        return true;
    }
};

#endif
