/*
 * Dosya: Instructor.cpp
 * Hazirlayan: Ahunisa Dogdu (152120251138)
 * Tarih: 21.12.2026
 * Aciklama: Instructor sinifinin metot ve konsol menu gerceklemeleri.
 */

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include <stdexcept>

// Ogretim elemani nesnesini olusturur ve akademik unvanini atar
Instructor::Instructor(int id, string name, string username, string password, string title)
    : User(id, name, username, password), title(title) {}

// Akademik unvani dondurur
string Instructor::getTitle() const {
    return title;
}

// Kullanici rol bilgisini "Instructor" olarak dondurur
string Instructor::getRole() const {
    return "Instructor";
}

// Ogretim elemaninin bilgilerini ekrana yazdirir
void Instructor::printProperties() const {
    cout << "ID: " << userID << " | " << title << " " << name
         << " | Rol: " << getRole() << endl;
}

// Ogretim elemanina ozel konsol menusunu gosterir ve ders yonetim islemlerini yurutur
void Instructor::showMenu(Department& dept) {
    int choice;
    do {
        cout << "\n--- Ogretim Elemani Menusu (" << title << " " << name << ") ---\n";
        cout << "1. Derslerimi goster\n";
        cout << "2. Degerlendirme ekle\n";
        cout << "3. Notlandirma politikasini degistir\n";
        cout << "4. Not girisini baslat\n";
        cout << "5. Not gir\n";
        cout << "6. Notlari kesinlestir\n";
        cout << "7. Not listesini goster\n";
        cout << "8. Oturumu kapat\n";
        cout << "Seciminiz: ";
        cin >> choice;

        try {
            if (choice == 1) {
                dept.printInstructorCourses(userID);
            } else if (choice >= 2 && choice <= 7) {
                int courseID;
                cout << "Ders kimligi: ";
                cin >> courseID;
                Course* c = dept.findCourse(courseID);

                // Guvenlik kontrolu: hoca yalnizca kendi dersini yonetebilir
                if (c->getInstructor()->getID() != userID) {
                    throw runtime_error("Yalnizca kendi dersleriniz uzerinde islem yapabilirsiniz.");
                }

                if (choice == 2) {
                    // Secilen ture gore polimorfik Assessment alt sinifi olusturulur
                    int type;
                    string aName;
                    double weight;
                    cout << "Tur (1: Exam, 2: Homework, 3: Project): ";
                    cin >> type;
                    cout << "Degerlendirme adi (bosluksuz): ";
                    cin >> aName;
                    cout << "Agirlik (%): ";
                    cin >> weight;

                    if (type == 1) {
                        double minScore;
                        cout << "Minimum gecme notu (yoksa 0): ";
                        cin >> minScore;
                        c->addAssessment(new Exam(aName, weight, minScore));
                    } else if (type == 2) {
                        double maxScore;
                        cout << "En yuksek odev notu: ";
                        cin >> maxScore;
                        c->addAssessment(new Homework(aName, weight, maxScore));
                    } else if (type == 3) {
                        double bonus;
                        cout << "Bonus limiti: ";
                        cin >> bonus;
                        c->addAssessment(new Project(aName, weight, bonus));
                    } else {
                        throw invalid_argument("Gecersiz degerlendirme turu.");
                    }
                    cout << "Degerlendirme eklendi.\n";
                } else if (choice == 3) {
                    // Strategy Pattern: dersin notlandirma politikasi calisma zamaninda degistirilir
                    int pType;
                    cout << "Politika (1: LetterGrading, 2: PassFailGrading): ";
                    cin >> pType;
                    if (pType == 1) c->setPolicy(new LetterGrading());
                    else if (pType == 2) c->setPolicy(new PassFailGrading());
                    else throw invalid_argument("Gecersiz politika secimi.");
                    cout << "Notlandirma politikasi guncellendi.\n";
                } else if (choice == 4) {
                    c->startGrading();
                    cout << "Not girisi baslatildi.\n";
                } else if (choice == 5) {
                    int studentID, index;
                    double score;
                    cout << "Ogrenci ID: ";
                    cin >> studentID;
                    cout << "Degerlendirme indeksi (0'dan baslar): ";
                    cin >> index;
                    cout << "Not: ";
                    cin >> score;
                    c->enterScore(studentID, index, score);
                    cout << "Not kaydedildi.\n";
                } else if (choice == 6) {
                    c->finalizeGrades();
                    cout << "Notlar kesinlestirildi.\n";
                } else if (choice == 7) {
                    c->printGradeList();
                }
            }
        } catch (const exception& e) {
            cout << "HATA: " << e.what() << endl;
        }
    } while (choice != 8);
}
