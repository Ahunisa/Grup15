/*
 * Dosya: Instructor.h
 * Hazirlayan: Ahunisa Dogdu (152120251138)
 * Tarih: 21.12.2026
 * Aciklama: Ders veren ogretim elemani sinifinin tanimi.
 */

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

// User sinifindan kalitim alan ogretim elemani sinifi
class Instructor : public User {
private:
    string title; // Akademik unvan (ornegin Dr., Prof. Dr.)

public:
    Instructor(int id, string name, string username, string password, string title);
    string getTitle() const;

    // User sinifindaki saf sanal metotlarin ogretim elemanina ozel gerceklemeleri
    string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif
