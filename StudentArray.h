#ifndef STUDENTARRAY_H
#define STUDENTARRAY_H

#include "Student.h"
#include <string>

class StudentArray
{
private:
    // Dynamic Array
    Student* students;
    int size;
    int capacity;

    // Indicates whether the array is sorted by Student ID
    bool sortedByID;

    // Internal Helper Functions
    void resize(int newCapacity);

    // Merge Sort (CGPA)
    void mergeByCGPA(int left, int mid, int right, bool ascending);
    void mergeSortByCGPA(int left, int right, bool ascending);

    // Merge Sort (Student ID)
    void mergeByID(int left, int mid, int right);
    void mergeSortByID(int left, int right);

public:

    /****************************
     * Constructors & Destructor
     ****************************/
    explicit StudentArray(int cap = 500);

    StudentArray(const StudentArray& other);

    StudentArray& operator=(const StudentArray& other);

    ~StudentArray();

    /****************************
     * Basic Operations
     ****************************/
    bool addStudent(const Student& student);

    bool deleteStudent(const std::string& studentID);

    Student* searchByID(const std::string& studentID);

    Student* searchByName(const std::string& fullName);

    /****************************
     * Display Functions
     ****************************/
    void displayAll(bool printRecords = true) const;

    void displayPreview(int limit = 10) const;

    /****************************
     * Sorting Functions
     ****************************/
    void sortByCGPA(bool ascending = true);

    void sortByStudentID();

    /****************************
     * Binary Search
     ****************************/
    Student* binarySearch(const std::string& studentID);

    /****************************
     * Utility Functions
     ****************************/
    int getSize() const;

    bool isEmpty() const;

    bool isFull() const;

    void clear();

    const Student& getStudentAt(int index) const;

    long long estimatedMemoryBytes() const;

    /****************************
     * File Operations
     ****************************/
    bool loadFromCSV(const std::string& filename);
};

#endif