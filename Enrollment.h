/*
 * Dosya: Enrollment.h
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: Bir ogrencinin bir derse kaydini ve notlarini tutan sinif tanimi.
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <vector>
#include <string>
#include "Student.h"
#include "Assessment.h"
using namespace std;

// Ogrenci ile ders arasindaki kayit iliskisini ve notlari yoneten sinif
class Enrollment {
private:
    Student* student;      // Kayitli ogrenci isaretcisi
    vector<double> scores; // Degerlendirme sirasina gore girilen notlar
    double average;        // Hesaplanan agirlikli ortalama
    string letterGrade;    // Belirlenen harf notu

public:
    Enrollment(Student* student, int assessmentCount);

    Student* getStudent() const;
    const vector<double>& getScores() const;
    double getAverage() const;
    string getLetterGrade() const;

    void setScore(int index, double score);
    double calculateAverage(const vector<Assessment*>& assessments);
    void setLetterGrade(const string& g);
};

#endif
