/*
 * Dosya: Project.h
 * Hazirlayan: Deniz Sahin (152120231043)
 * Tarih: 22.12.2026
 * Aciklama: Bonus puan limiti iceren proje degerlendirme sinifi tanimi.
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

// Assessment sinifindan turetilen proje sinifi
class Project : public Assessment {
private:
    double bonusLimit; // Istege bagli ek ozellikler icin ust bonus siniri

public:
    Project(string name, double weight, double bonusLimit = 0);

    double getMaxScore() const override;
    double contribution(double score) const override;
};

#endif
