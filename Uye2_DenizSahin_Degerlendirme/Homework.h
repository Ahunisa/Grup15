/*
 * Dosya: Homework.h
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Esnek maksimum puan uzerinden notlandirilan odev sinifi tanimi.
 */

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

// Assessment sinifindan turetilen odev sinifi
class Homework : public Assessment {
private:
    double maxScore; // Odevin en yuksek puani (ornegin 10 veya 20)

public:
    Homework(string name, double weight, double maxScore);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
