/*
 * Dosya: Student.h
 * Hazirlayan: Ahunisa Dogdu (152120251138)
 * Tarih: 21.12.2026
 * Aciklama: Derslere kaydolan ogrenci sinifinin tanimi.
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

// User sinifindan kalitim alan ogrenci sinifi
class Student : public User {
private:
    int maxCredits; // Ogrencinin donem icinde alabilecegi en yuksek kredi

public:
    Student(int id, string name, string username, string password, int maxCredits = 30);
    int getMaxCredits() const;

    // User sinifindaki saf sanal metotlarin ogrenciye ozel gerceklemeleri
    string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
