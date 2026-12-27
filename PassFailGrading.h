/*
 * Dosya: PassFailGrading.h
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: Gecti/Kaldi (YT/YZ) notlandirma politikasi sinifi tanimi.
 */

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

// Gecti/Kaldi (YT/YZ) strateji sinifi
class PassFailGrading : public GradingPolicy {
public:
    string letterFor(double average, bool passed) const override;
};

#endif
