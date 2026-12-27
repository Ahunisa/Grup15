/*
 * Dosya: Homework.cpp
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Homework sinifinin dogrulama ve katki hesaplama metotlari.
 */

#include "Homework.h"

// Odev nesnesini olusturur; maksimum not pozitif degilse hata firlatir
Homework::Homework(string name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0) {
        throw invalid_argument("Odev maksimum notu 0'dan buyuk olmalidir.");
    }
}

// Odevin maksimum notunu dondurur
double Homework::getMaxScore() const {
    return maxScore;
}

// Odev notunun ortalamaya katkisini maxScore'a oranlayarak hesaplar
double Homework::contribution(double score) const {
    return weight * score / maxScore;
}
