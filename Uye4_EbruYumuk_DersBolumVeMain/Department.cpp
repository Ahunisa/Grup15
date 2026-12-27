/*
 * Dosya: Department.cpp
 * Hazirlayan: Ebru Yumuk (152120231046)
 * Tarih: 25.12.2026
 * Aciklama: Department sinifinin giris, ders arama ve kredi kontrol metotlari.
 */

#include "Department.h"
#include <stdexcept>
#include <iostream>

// Bolum adini atayan kurucu fonksiyon
Department::Department(string name) : name(name) {}

// Dinamik kullanici ve ders nesnelerini temizler
Department::~Department() {
    for (User* u : users) delete u;
    for (Course* c : courses) delete c;
}

void Department::addUser(User* u) { users.push_back(u); }
void Department::addCourse(Course* c) { courses.push_back(c); }

// Kullanici adi ve sifreye gore giris kontrolu yapar
User* Department::login(const string& user, const string& pass) {
    for (User* u : users) {
        if (u->checkAccount(user, pass)) return u;
    }
    throw runtime_error("Kullanici adi veya sifre hatali.");
}

// Ders kimligine gore ilgili Course nesnesini dondurur
Course* Department::findCourse(int courseID) {
    for (Course* c : courses) {
        if (c->getID() == courseID) return c;
    }
    throw runtime_error("Bu kimlige sahip bir ders bulunamadi.");
}

// Ogrencinin kayitli oldugu tum derslerin toplam kredisini hesaplar
int Department::totalCredits(int studentID) const {
    int total = 0;
    for (Course* c : courses) {
        if (c->isStudentEnrolled(studentID)) {
            total += c->getCredits();
        }
    }
    return total;
}

// Kredi sinirini kontrol ederek ogrenciyi derse kaydeder
void Department::enroll(Student* s, int courseID) {
    Course* c = findCourse(courseID);
    if (totalCredits(s->getID()) + c->getCredits() > s->getMaxCredits()) {
        throw runtime_error("Kredi siniri asildi.");
    }
    c->enroll(s);
}

// Bolumdeki tum dersleri listeler
void Department::listCourses() const {
    cout << "\n--- " << name << " Bolumu Ders Listesi ---\n";
    for (Course* c : courses) c->printProperties();
}

// Belirtilen ogrencinin kayitli oldugu dersleri ve toplam kredisini yazdirir
void Department::printStudentCourses(int studentID) const {
    cout << "\n--- Kayitli Derslerim ve Notlarim ---\n";
    for (Course* c : courses) {
        if (c->isStudentEnrolled(studentID)) {
            c->printStudentRecord(studentID);
        }
    }
    cout << "Toplam Kredi: " << totalCredits(studentID) << endl;
}

// Belirtilen ogretim elemaninin verdigi dersleri listeler
void Department::printInstructorCourses(int instructorID) const {
    cout << "\n--- Verdigim Dersler ---\n";
    for (Course* c : courses) {
        if (c->getInstructor()->getID() == instructorID) {
            c->printProperties();
        }
    }
}
