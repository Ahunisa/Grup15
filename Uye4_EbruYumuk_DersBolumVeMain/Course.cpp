/*
 * Dosya: Course.cpp
 * Hazirlayan: Ebru Yumuk (152120231046)
 * Tarih: 25.12.2026
 * Aciklama: Course sinifinin kayit, degerlendirme ve not kesinlestirme kurallari.
 */

#include "Course.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

// Ders nesnesini Acik (Open) durumunda baslatir
Course::Course(int id, string name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy)
    : courseID(id), name(name), credits(credits), capacity(capacity),
      status(CourseStatus::Open), instructor(instructor), policy(policy) {}

// Dinamik olusturulan degerlendirme ve politika nesnelerini bellekten temizler
Course::~Course() {
    for (Assessment* a : assessments) delete a;
    delete policy;
}

int Course::getID() const { return courseID; }
string Course::getName() const { return name; }
int Course::getCredits() const { return credits; }
Instructor* Course::getInstructor() const { return instructor; }
CourseStatus Course::getStatus() const { return status; }

// Ders durumunu ekranda gostermek uzere metin olarak dondurur
string Course::getStatusString() const {
    if (status == CourseStatus::Open) return "Acik";
    if (status == CourseStatus::Grading) return "Not Girisi";
    return "Kesinlesti";
}

// Verilen ogrencinin bu derse kayitli olup olmadigini kontrol eder
bool Course::isStudentEnrolled(int studentID) const {
    for (const Enrollment& e : enrollments) {
        if (e.getStudent()->getID() == studentID) return true;
    }
    return false;
}

// Derse eklenen tum degerlendirmelerin toplam yuzde agirligini hesaplar
double Course::getTotalWeight() const {
    double sum = 0.0;
    for (Assessment* a : assessments) sum += a->getWeight();
    return sum;
}

// Kural kontrollu olarak derse yeni bir degerlendirme ekler
void Course::addAssessment(Assessment* a) {
    if (status != CourseStatus::Open) {
        delete a;
        throw runtime_error("Degerlendirmeler yalnizca ders Acik iken eklenebilir.");
    }
    if (getTotalWeight() + a->getWeight() > 100.0) {
        delete a;
        throw runtime_error("Toplam agirlik 100'u asamaz.");
    }
    assessments.push_back(a);
}

// Strategy Pattern: dersin notlandirma politikasini gunceller
void Course::setPolicy(GradingPolicy* p) {
    if (status != CourseStatus::Open) {
        delete p;
        throw runtime_error("Notlandirma politikasi yalnizca ders Acik iken degistirilebilir.");
    }
    delete policy;
    policy = p;
}

// Kapasite, mukerrer kayit ve ders durumu kontrolu ile ogrenci ekler
void Course::enroll(Student* s) {
    if (status != CourseStatus::Open) {
        throw runtime_error("Kayit yalnizca ders Acik iken yapilabilir.");
    }
    if ((int)enrollments.size() >= capacity) {
        throw runtime_error("Ders kapasitesi dolu.");
    }
    if (isStudentEnrolled(s->getID())) {
        throw runtime_error("Ogrenci bu derse zaten kayitli.");
    }
    enrollments.push_back(Enrollment(s, assessments.size()));
}

// Ogrenciyi dersten cikarir (yalnizca ders Open durumundayken)
void Course::drop(int studentID) {
    if (status != CourseStatus::Open) {
        throw runtime_error("Ders birakma yalnizca ders Acik iken yapilabilir.");
    }
    for (auto it = enrollments.begin(); it != enrollments.end(); ++it) {
        if (it->getStudent()->getID() == studentID) {
            enrollments.erase(it);
            return;
        }
    }
    throw runtime_error("Ogrenci bu derse kayitli degil.");
}

// Toplam agirlik tam 100 ise not girisi asamasina gecer (Open -> Grading)
void Course::startGrading() {
    if (status != CourseStatus::Open) {
        throw runtime_error("Not girisi yalnizca Acik durumundan baslatilabilir.");
    }
    if (getTotalWeight() != 100.0) {
        throw runtime_error("Not girisi icin toplam agirlik tam 100 olmalidir.");
    }
    status = CourseStatus::Grading;
}

// Belirtilen ogrencinin ilgili degerlendirme notunu dogrulayip kaydeder
void Course::enterScore(int studentID, int index, double score) {
    if (status != CourseStatus::Grading) {
        throw runtime_error("Notlar yalnizca Not Girisi asamasinda girilebilir.");
    }
    if (index < 0 || index >= (int)assessments.size()) {
        throw out_of_range("Gecersiz degerlendirme indeksi.");
    }
    assessments[index]->validateScore(score);
    for (Enrollment& e : enrollments) {
        if (e.getStudent()->getID() == studentID) {
            e.setScore(index, score);
            return;
        }
    }
    throw runtime_error("Ogrenci bu derse kayitli degil.");
}

// Ortalamalari hesaplar, barajlari kontrol eder ve harf notlarini kesinlestirir
void Course::finalizeGrades() {
    if (status != CourseStatus::Grading) {
        throw runtime_error("Notlar yalnizca Not Girisi asamasinda kesinlestirilebilir.");
    }
    for (Enrollment& e : enrollments) {
        double avg = e.calculateAverage(assessments);
        bool passed = true;
        const vector<double>& sc = e.getScores();
        for (size_t i = 0; i < assessments.size(); i++) {
            double s = (i < sc.size()) ? sc[i] : 0.0;
            if (!assessments[i]->isPassing(s)) {
                passed = false;
                break;
            }
        }
        e.setLetterGrade(policy->letterFor(avg, passed));
    }
    status = CourseStatus::Finalized;
}

// Dersteki tum ogrencilerin notlarini tablo halinde ekrana yazdirir
void Course::printGradeList() const {
    cout << "\n" << courseID << " " << name << " (" << getStatusString() << ")\n";
    cout << left << setw(8) << "No" << setw(20) << "Ad Soyad";
    for (Assessment* a : assessments) cout << setw(10) << a->getName();
    cout << setw(10) << "Ortalama" << "Harf\n";

    cout << fixed << setprecision(2);
    for (const Enrollment& e : enrollments) {
        cout << left << setw(8) << e.getStudent()->getID()
             << setw(20) << e.getStudent()->getName();
        const vector<double>& sc = e.getScores();
        for (size_t i = 0; i < assessments.size(); i++) {
            cout << setw(10) << ((i < sc.size()) ? sc[i] : 0.0);
        }
        cout << setw(10) << e.getAverage() << e.getLetterGrade() << endl;
    }
}

// Tek bir ogrencinin bu dersteki durum ve not ozetini yazdirir
void Course::printStudentRecord(int studentID) const {
    for (const Enrollment& e : enrollments) {
        if (e.getStudent()->getID() == studentID) {
            cout << fixed << setprecision(2);
            cout << courseID << " - " << name << " (" << credits << " kredi) | "
                 << "Durum: " << getStatusString()
                 << " | Ortalama: " << e.getAverage()
                 << " | Harf: " << e.getLetterGrade() << endl;
            return;
        }
    }
}

// Dersin genel bilgilerini ekrana yazdirir
void Course::printProperties() const {
    cout << courseID << " - " << name << " | Kredi: " << credits
         << " | Kapasite: " << enrollments.size() << "/" << capacity
         << " | Hoca: " << instructor->getTitle() << " " << instructor->getName()
         << " | Durum: " << getStatusString() << endl;
}
