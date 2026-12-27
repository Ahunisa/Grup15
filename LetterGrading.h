/*
 * Dosya: LetterGrading.h
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: Standart AA-FF harf notu politikasini uygulayan sinif tanimi.
 */

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

// Standart harf notu (AA-FF) strateji sinifi
class LetterGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
};

#endif
