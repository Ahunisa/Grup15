/*
 * Dosya: LetterGrading.cpp
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: LetterGrading sinifinin harf notu donusum tablosu.
 */

#include "LetterGrading.h"

// Yuvarlanmis ortalamaya ve baraj durumuna gore AA-FF arasi harf notu dondurur
string LetterGrading::letterFor(double average, bool passed) const {
    if (!passed) return "FF"; // Herhangi bir baraj saglanmadiysa dogrudan FF
    if (average >= 90.0) return "AA";
    if (average >= 85.0) return "BA";
    if (average >= 80.0) return "BB";
    if (average >= 75.0) return "CB";
    if (average >= 70.0) return "CC";
    if (average >= 65.0) return "DC";
    if (average >= 60.0) return "DD";
    if (average >= 50.0) return "FD";
    return "FF";
}
