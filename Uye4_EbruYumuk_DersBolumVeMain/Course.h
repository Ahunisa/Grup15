/*
 * Dosya: Course.h
 * Hazirlayan: Ebru Yumuk (152120231046)
 * Tarih: 25.12.2026
 * Aciklama: Ders durumunu, degerlendirmeleri ve ogrenci kayitlarini yoneten sinif tanimi.
 */

#ifndef COURSE_H
#define COURSE_H

#include <string>
#include <vector>
#include "Instructor.h"
#include "Student.h"
#include "Assessment.h"
#include "Enrollment.h"
#include "GradingPolicy.h"
using namespace std;

// Dersin yasam dongusu durumlari (yalnizca ileri yonlu degisir)
enum class CourseStatus { Open, Grading, Finalized };

// Bir dersi, degerlendirmelerini, kayitlarini ve notlandirma politikasini tutan sinif
class Course {
private:
    int courseID;
    string name;
    int credits;
    int capacity;
    CourseStatus status;
    Instructor* instructor;
    vector<Assessment*> assessments;
    vector<Enrollment> enrollments;
    GradingPolicy* policy;

public:
    Course(int id, string name, int credits, int capacity, Instructor* instructor, GradingPolicy* policy);
    ~Course();

    int getID() const;
    string getName() const;
    int getCredits() const;
    Instructor* getInstructor() const;
    CourseStatus getStatus() const;
    string getStatusString() const;
    bool isStudentEnrolled(int studentID) const;
    double getTotalWeight() const;

    void addAssessment(Assessment* a);
    void setPolicy(GradingPolicy* p);
    void enroll(Student* s);
    void drop(int studentID);
    void startGrading();
    void enterScore(int studentID, int index, double score);
    void finalizeGrades();
    void printGradeList() const;
    void printStudentRecord(int studentID) const;
    void printProperties() const;
};

#endif
