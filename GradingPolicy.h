/*
 * Dosya: GradingPolicy.h
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: Strategy tasarim desenini uygulayan soyut notlandirma politikasi sinifi.
 */

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>
using namespace std;

// Strategy Pattern: Ortalamayi harf notuna ceviren soyut arayuz sinifi
class GradingPolicy {
public:
    virtual ~GradingPolicy(); // Sanal yikici
    // Ortalama ve baraj gecme durumuna gore harf notu ureten saf sanal metot
    virtual string letterFor(double average, bool passed) const = 0;
};

#endif
