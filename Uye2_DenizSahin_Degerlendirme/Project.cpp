/*
 * Dosya: Project.cpp
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Project sinifinin bonus limitli maksimum puan ve katki metotlari.
 */

#include "Project.h"

// Proje nesnesini olusturur; bonus limitinin negatif olmamasini saglar
Project::Project(string name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0) {
        throw invalid_argument("Bonus limiti negatif olamaz.");
    }
}

// Projede gecerli en yuksek not 100 + bonusLimit degeridir
double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

// Proje notunun ortalamaya katkisini hesaplar
double Project::contribution(double score) const {
    return weight * score / 100.0;
}
