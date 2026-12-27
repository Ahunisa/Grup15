/*
 * Dosya: Student.cpp
 * Hazirlayan: Ahunisa Dogdu (152120251138)
 * Tarih: 21.12.2026
 * Aciklama: Student sinifinin metot ve konsol menu gerceklemeleri.
 */

#include "Student.h"
#include "Department.h"
#include "Course.h"
#include <stdexcept>

// Ogrenci nesnesini olusturur ve maksimum kredi limitini atar
Student::Student(int id, string name, string username, string password, int maxCredits)
    : User(id, name, username, password), maxCredits(maxCredits) {}

// Ogrencinin maksimum kredi limitini dondurur
int Student::getMaxCredits() const {
    return maxCredits;
}

// Kullanici rol bilgisini "Student" olarak dondurur
string Student::getRole() const {
    return "Student";
}

// Ogrencinin temel ozelliklerini ekrana yazdirir
void Student::printProperties() const {
    cout << "ID: " << userID << " | Ad: " << name
         << " | Rol: " << getRole() << " | Max Kredi: " << maxCredits << endl;
}

// Ogrenciye ozel etkilesimli konsol menusunu gosterir ve secimleri yurutur
void Student::showMenu(Department& dept) {
    int choice;
    do {
        cout << "\n--- Ogrenci Menusu (" << name << ") ---\n";
        cout << "1. Dersleri listele\n";
        cout << "2. Derse kaydol\n";
        cout << "3. Dersi birak\n";
        cout << "4. Derslerimi ve notlarimi goster\n";
        cout << "5. Oturumu kapat\n";
        cout << "Seciminiz: ";
        cin >> choice;

        // Kural ihlallerinde programin cokmesini onlemek icin try-catch kullanilir
        try {
            if (choice == 1) {
                dept.listCourses();
            } else if (choice == 2) {
                int courseID;
                cout << "Ders kimligi: ";
                cin >> courseID;
                // Bolum uzerinden kredi siniri ve kapasite kontrolu yapilarak kayit olur
                dept.enroll(this, courseID);
                Course* c = dept.findCourse(courseID);
                cout << c->getID() << " " << c->getName() << " (" << c->getCredits()
                     << " kredi) dersine kaydoldunuz.\n";
                cout << "Toplam kredi: " << dept.totalCredits(userID) << "/" << maxCredits << endl;
            } else if (choice == 3) {
                int courseID;
                cout << "Birakilacak ders kimligi: ";
                cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->drop(userID);
                cout << "Dersten cikildi. Toplam kredi: "
                     << dept.totalCredits(userID) << "/" << maxCredits << endl;
            } else if (choice == 4) {
                dept.printStudentCourses(userID);
            }
        } catch (const exception& e) {
            cout << "HATA: " << e.what() << endl;
        }
    } while (choice != 5);
}
