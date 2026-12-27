/*
 * Dosya: Department.h
 * Hazirlayan: Ebru Yumuk (152120231046)
 * Tarih: 25.12.2026
 * Aciklama: Bolumdeki kullanici ve dersleri yoneten ust sinif tanimi.
 */

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>
#include "User.h"
#include "Course.h"
using namespace std;

// Tum kullanicilari ve dersleri tutan, kayit ve giris islemlerini yoneten sinif
class Department {
private:
    string name;
    vector<User*> users;
    vector<Course*> courses;

public:
    Department(string name);
    ~Department();

    void addUser(User* u);
    void addCourse(Course* c);

    User* login(const string& user, const string& pass);
    Course* findCourse(int courseID);
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    void listCourses() const;
    void printStudentCourses(int studentID) const;
    void printInstructorCourses(int instructorID) const;
};

#endif
