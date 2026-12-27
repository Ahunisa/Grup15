/*
 * Dosya: PassFailGrading.cpp
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: PassFailGrading sinifinin YT/YZ hesaplama metodu.
 */

#include "PassFailGrading.h"

// Ortalama en az 60 ve tum barajlar saglandiysa YT, aksi halde YZ dondurur
string PassFailGrading::letterFor(double average, bool passed) const {
    if (passed && average >= 60.0) return "YT";
    return "YZ";
}
