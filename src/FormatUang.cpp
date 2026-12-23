#ifndef FORMAT_UANG_CPP
#define FORMAT_UANG_CPP

#include <string>
#include <cmath>

// Format angka menjadi rupiah dengan pemisah ribuan, contoh: 100000 -> "Rp 100.000"
std::string formatRupiah(double jumlah) {
    long long bulat = (long long)std::llround(jumlah);
    std::string angka = std::to_string(bulat);
    std::string hasil;
    int hitung = 0;
    for (int i = (int)angka.size() - 1; i >= 0; --i) {
        hasil.insert(hasil.begin(), angka[i]);
        hitung++;
        if (hitung % 3 == 0 && i > 0 && angka[i - 1] != '-') {
            hasil.insert(hasil.begin(), '.');
        }
    }
    return "Rp " + hasil;
}

#endif
