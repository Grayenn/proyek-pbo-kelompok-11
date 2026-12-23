#ifndef INPUTVALIDASI_H
#define INPUTVALIDASI_H

#include <string>

void bersihkanInput();
int bacaInt(const std::string& pesan, int minVal, int maxVal);
double bacaDouble(const std::string& pesan, double minVal, double maxVal);

#endif
