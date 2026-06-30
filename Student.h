#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

class Student
{
private:
    string studentID;
    string fullName;
    string programme;
    int yearOfStudy;
    double cgpa;

public:
    // Default Constructor
    Student()
    {
        studentID = "";
        fullName = "";
        programme = "";
        yearOfStudy = 0;
        cgpa = 0.0;
    }

    // Parameterized Constructor
    Student(const string& id,
            const string& name,
            const string& prog,
            int year,
            double gpa)
        : studentID(id),
          fullName(name),
          programme(prog),
          yearOfStudy(year),
          cgpa(gpa)
    {
    }

    // Getters
    string getStudentID() const { return studentID; }
    string getFullName() const { return fullName; }
    string getProgramme() const { return programme; }
    int getYearOfStudy() const { return yearOfStudy; }
    double getCGPA() const { return cgpa; }

    // Setters
    void setStudentID(const string& id) { studentID = id; }
    void setFullName(const string& name) { fullName = name; }
    void setProgramme(const string& prog) { programme = prog; }
    void setYearOfStudy(int year) { yearOfStudy = year; }
    void setCGPA(double gpa) { cgpa = gpa; }

    // Display Student Information
    void display() const
    {
        cout << left
             << setw(12) << studentID
             << setw(30) << fullName.substr(0, 29)
             << setw(12) << programme
             << setw(8) << yearOfStudy
             << fixed << setprecision(2)
             << cgpa << endl;
    }
};

#endif