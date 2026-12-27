/*
 * Dosya: Exam.cpp
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Exam sinifinin katki ve baraj kontrol metotlari.
 */

#include "Exam.h"

// Sinav nesnesini olusturur ve baraj notunu atar
Exam::Exam(string name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {}

// Sinavlar her zaman 100 uzerinden degerlendirilir
double Exam::getMaxScore() const {
    return 100.0;
}

// Sinav notunun genel ortalamaya katkisini hesaplar
double Exam::contribution(double score) const {
    return weight * score / 100.0;
}

// Ogrencinin baraj notunu gecip gecmedigini kontrol eder
bool Exam::isPassing(double score) const {
    return score >= minScore;
}
