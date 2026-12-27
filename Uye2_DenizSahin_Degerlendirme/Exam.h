/*
 * Dosya: Exam.h
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: 100 uzerinden degerlendirilen ve baraj notu iceren sinav sinifi tanimi.
 */

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

// Assessment sinifindan turetilen sinav sinifi
class Exam : public Assessment {
private:
    double minScore; // Dersi gecmek icin gereken asgari baraj notu

public:
    Exam(string name, double weight, double minScore = 0);

    double getMaxScore() const override;
    double contribution(double score) const override;
    bool isPassing(double score) const override;
};

#endif
