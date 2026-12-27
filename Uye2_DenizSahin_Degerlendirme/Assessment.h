/*
 * Dosya: Assessment.h
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Ders degerlendirme bilesenleri icin soyut temel sinif tanimi.
 */

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
#include <stdexcept>
using namespace std;

// Sinav, odev ve proje gibi degerlendirmeler icin soyut temel sinif
class Assessment {
protected:
    string name;   // Degerlendirme adi (ornegin Vize, Final)
    double weight; // Ortalamadaki yuzde agirligi (> 0)

public:
    Assessment(string name, double weight);
    virtual ~Assessment(); // Polimorfik silme islemi icin sanal yikici

    string getName() const;
    double getWeight() const;

    // Alt siniflarin uygulayacagi saf sanal metotlar
    virtual double getMaxScore() const = 0;
    virtual void validateScore(double score) const;
    virtual double contribution(double score) const = 0;
    // Varsayilan olarak tum notlar gecme kosulunu saglar
    virtual bool isPassing(double score) const;
};

#endif
