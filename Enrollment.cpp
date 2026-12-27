/*
 * Dosya: Enrollment.cpp
 * Hazirlayan: Rana Mutlu (151320241023)
 * Tarih: 24.12.2026
 * Aciklama: Enrollment sinifinin not kaydetme ve ortalama hesaplama metotlari.
 */

#include "Enrollment.h"
#include <cmath>
#include <stdexcept>

// Kayit nesnesini olusturur; girilmemis notlar baslangicta 0.0 olarak atanir
Enrollment::Enrollment(Student* student, int assessmentCount)
    : student(student), scores(assessmentCount, 0.0), average(0.0), letterGrade("-") {}

// Kayitli ogrenciyi dondurur
Student* Enrollment::getStudent() const {
    return student;
}

// Not vektorunu salt okunur olarak dondurur
const vector<double>& Enrollment::getScores() const {
    return scores;
}

// Hesaplanan ortalamayi dondurur
double Enrollment::getAverage() const {
    return average;
}

// Atanan harf notunu dondurur
string Enrollment::getLetterGrade() const {
    return letterGrade;
}

// Belirtilen indeksteki degerlendirmeye not kaydeder
void Enrollment::setScore(int index, double score) {
    if (index < 0 || index >= (int)scores.size()) {
        throw out_of_range("Gecersiz degerlendirme indeksi.");
    }
    scores[index] = score;
}

// Tum degerlendirme katkilarini toplar, 100 ile sinirlar ve iki ondaliga yuvarlar
double Enrollment::calculateAverage(const vector<Assessment*>& assessments) {
    double total = 0.0;
    for (size_t i = 0; i < assessments.size(); i++) {
        double s = (i < scores.size()) ? scores[i] : 0.0;
        total += assessments[i]->contribution(s);
    }
    if (total > 100.0) total = 100.0; // Bonus nedeniyle 100 ustu 100 kabul edilir
    average = round(total * 100.0) / 100.0;
    return average;
}

// Kesinlesen harf notunu atar
void Enrollment::setLetterGrade(const string& g) {
    letterGrade = g;
}
