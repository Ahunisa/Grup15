/*
 * Dosya: main.cpp
 * Hazirlayan: Ebru Yumuk (152120231046)
 * Tarih: 25.12.2026
 * Aciklama: Ornek verileri olusturan ve ana konsol menusunu calistiran ana program.
 */

#include <iostream>
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
using namespace std;

int main() {
    // Bolum nesnesi olusturulur
    Department dept("Bilgisayar Muhendisligi");

    // En az 2 ogretim elemani eklenir
    Instructor* i1 = new Instructor(101, "Ahmet Telceken", "atelceken", "123", "Dr.");
    Instructor* i2 = new Instructor(102, "Zeynep Kaya", "zkaya", "123", "Dr.");
    dept.addUser(i1);
    dept.addUser(i2);

    // En az 5 ogrenci eklenir
    Student* s1 = new Student(1001, "Ali Kaya", "akaya", "12345", 30);
    Student* s2 = new Student(1002, "Ayse Demir", "ademir", "12345", 30);
    Student* s3 = new Student(1003, "Mehmet Can", "mcan", "12345", 30);
    Student* s4 = new Student(1004, "Elif Nur", "enur", "12345", 30);
    Student* s5 = new Student(1005, "Burak Ozturk", "bozturk", "12345", 30);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    // En az 4 ders olusturulur; tum degerlendirme ve politika turleri kullanilir
    Course* c1 = new Course(101, "Nesne Tabanli Programlama I", 4, 2, i1, new LetterGrading());
    c1->addAssessment(new Exam("Vize", 30, 0));
    c1->addAssessment(new Homework("Odev", 20, 10));
    c1->addAssessment(new Exam("Final", 50, 40));

    Course* c2 = new Course(102, "Veri Yapilari", 4, 3, i1, new LetterGrading());
    c2->addAssessment(new Exam("Vize", 30, 0));
    c2->addAssessment(new Project("Proje", 30, 10));
    c2->addAssessment(new Exam("Final", 40, 40));

    Course* c3 = new Course(103, "Sayisal Tasarim", 3, 4, i2, new PassFailGrading());
    c3->addAssessment(new Exam("Vize", 40, 0));
    c3->addAssessment(new Homework("Lab", 20, 10));
    c3->addAssessment(new Exam("Final", 40, 0));

    Course* c4 = new Course(104, "Algoritmalar", 3, 5, i2, new LetterGrading());
    c4->addAssessment(new Exam("Vize", 30, 0));
    c4->addAssessment(new Homework("Odev", 20, 20));
    c4->addAssessment(new Exam("Final", 50, 35));

    dept.addCourse(c1);
    dept.addCourse(c2);
    dept.addCourse(c3);
    dept.addCourse(c4);

    // Ana konsol menusu dongusu
    int choice;
    do {
        cout << "\n=== Ana Menu ===\n";
        cout << "1. Giris yap\n";
        cout << "2. Dersleri listele\n";
        cout << "3. Cikis\n";
        cout << "Seciminiz: ";
        cin >> choice;

        if (choice == 1) {
            string u, p;
            cout << "Kullanici adini giriniz: ";
            cin >> u;
            cout << "Sifreyi giriniz: ";
            cin >> p;
            try {
                // Polimorfik giris: kullanicinin rolune uygun menu acilir
                User* active = dept.login(u, p);
                cout << "Hos geldiniz, " << active->getName()
                     << " (" << active->getRole() << ")\n";
                active->showMenu(dept);
            } catch (const exception& e) {
                cout << "HATA: " << e.what() << endl;
            }
        } else if (choice == 2) {
            dept.listCourses();
        }
    } while (choice != 3);

    return 0;
}
