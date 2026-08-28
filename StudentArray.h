#ifndef STUDENTARRAY_H
#define STUDENTARRAY_H

#include "Student.h"
#include <string>

class StudentArray
{
private:
    Student* students;
    int size;
    int capacity;

    bool sortedByID;

    void resize(int newCapacity);

    void mergeByCGPA(int left, int mid, int right, bool ascending);
    void mergeSortByCGPA(int left, int right, bool ascending);

    void mergeByID(int left, int mid, int right);
    void mergeSortByID(int left, int right);

public:
    explicit StudentArray(int cap = 500);

    StudentArray(const StudentArray& other);

    StudentArray& operator=(const StudentArray& other);

    ~StudentArray();

    bool addStudent(const Student& student);

    bool deleteStudent(const std::string& studentID);

    Student* searchByID(const std::string& studentID);

    Student* searchByName(const std::string& fullName);

    void displayAll(bool printRecords = true) const;

    void displayPreview(int limit = 10) const;

    void sortByCGPA(bool ascending = true);

    void sortByStudentID();

    Student* binarySearch(const std::string& studentID);

    int getSize() const;

    bool isEmpty() const;

    bool isFull() const;

    void clear();

    const Student& getStudentAt(int index) const;

    long long estimatedMemoryBytes() const;

    bool loadFromCSV(const std::string& filename);
};

#endif
