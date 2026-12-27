/*
 * Dosya: Assessment.cpp
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Assessment soyut temel sinifinin metot gerceklemeleri.
 */

#include "Assessment.h"

// Degerlendirme adini ve agirligini atar; agirlik pozitif degilse hata firlatir
Assessment::Assessment(string name, double weight) : name(name), weight(weight) {
    if (weight <= 0) {
        throw invalid_argument("Agirlik 0'dan buyuk olmalidir.");
    }
}

// Sanal yikici fonksiyon
Assessment::~Assessment() {}

// Degerlendirme adini dondurur
string Assessment::getName() const {
    return name;
}

// Degerlendirme agirligini dondurur
double Assessment::getWeight() const {
    return weight;
}

// Girilen notun 0 ile ilgili turun maksimum notu arasinda olup olmadigini dogrular
void Assessment::validateScore(double score) const {
    if (score < 0 || score > getMaxScore()) {
        throw out_of_range("Not 0 ile " + to_string(getMaxScore()) + " arasinda olmalidir.");
    }
}

// Varsayilan gecme kontrolu (sinav sinifinda baraj kontrolu icin ezilir)
bool Assessment::isPassing(double score) const {
    return true;
}
