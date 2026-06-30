#include "StudentArray.h"
#include <iostream>
#include <iomanip>
using namespace std;

StudentArray::StudentArray(int cap)
{
    capacity = (cap > 0) ? cap : 1;
    size = 0;
    sortedByID = false;
    students = new Student[capacity];
}

StudentArray::StudentArray(const StudentArray& other)
{
    capacity = other.capacity;
    size = other.size;
    sortedByID = other.sortedByID;
    students = new Student[capacity];

    for (int i = 0; i < size; i++)
    {
        students[i] = other.students[i];
    }
}

StudentArray& StudentArray::operator=(const StudentArray& other)
{
    if (this == &other)
    {
        return *this;
    }

    delete[] students;
    capacity = other.capacity;
    size = other.size;
    sortedByID = other.sortedByID;
    students = new Student[capacity];

    for (int i = 0; i < size; i++)
    {
        students[i] = other.students[i];
    }

    return *this;
}

StudentArray::~StudentArray()
{
    delete[] students;
}

void StudentArray::resize(int newCapacity)
{
    if (newCapacity <= capacity) return;

    Student* larger = new Student[newCapacity];
    for (int i = 0; i < size; i++)
    {
        larger[i] = students[i];
    }

    delete[] students;
    students = larger;
    capacity = newCapacity;
}

bool StudentArray::addStudent(const Student& student)
{
    if (student.getStudentID() == "" || student.getFullName() == "" ||
        student.getProgramme() == "" || student.getYearOfStudy() <= 0 ||
        student.getCGPA() < 0.0 || student.getCGPA() > 4.0)
    {
        return false;
    }

    if (searchByID(student.getStudentID()) != NULL)
    {
        return false;
    }

    if (isFull())
    {
        resize(capacity * 2);
    }

    students[size] = student;
    size++;
    sortedByID = false;
    return true;
}

bool StudentArray::deleteStudent(const string& studentID)
{
    if (isEmpty()) return false;

    int index = -1;
    for (int i = 0; i < size; i++)
    {
        if (students[i].getStudentID() == studentID)
        {
            index = i;
            break;
        }
    }

    if (index == -1) return false;

    for (int i = index; i < size - 1; i++)
    {
        students[i] = students[i + 1];
    }

    size--;
    return true;
}

Student* StudentArray::searchByID(const string& studentID)
{
    for (int i = 0; i < size; i++)
    {
        if (students[i].getStudentID() == studentID)
        {
            return &students[i];
        }
    }
    return NULL;
}

Student* StudentArray::searchByName(const string& fullName)
{
    for (int i = 0; i < size; i++)
    {
        if (students[i].getFullName() == fullName)
        {
            return &students[i];
        }
    }
    return NULL;
}

void StudentArray::displayAll(bool printRecords) const
{
    if (isEmpty())
    {
        if (printRecords) cout << "No student records available." << endl;
        return;
    }

    if (printRecords)
    {
        cout << left << setw(12) << "StudentID" << setw(30) << "Full Name"
             << setw(12) << "Programme" << setw(8) << "Year" << "CGPA" << endl;
        cout << string(68, '-') << endl;
    }

    // The accumulator prevents aggressive optimisation during non-print timing.
    long long checksum = 0;
    for (int i = 0; i < size; i++)
    {
        if (printRecords)
        {
            students[i].display();
        }
        else
        {
            checksum += students[i].getStudentID().length();
        }
    }

    if (!printRecords && checksum == -1)
    {
        cout << "";
    }
}

void StudentArray::displayPreview(int limit) const
{
    if (isEmpty())
    {
        cout << "No student records available." << endl;
        return;
    }

    int rows = (limit < size) ? limit : size;
    cout << "Showing " << rows << " of " << size << " records" << endl;
    cout << left << setw(12) << "StudentID" << setw(30) << "Full Name"
         << setw(12) << "Programme" << setw(8) << "Year" << "CGPA" << endl;
    cout << string(68, '-') << endl;
    for (int i = 0; i < rows; i++)
    {
        students[i].display();
    }
}

void StudentArray::mergeByCGPA(int left, int mid, int right, bool ascending)
{
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Student* leftArray = new Student[leftSize];
    Student* rightArray = new Student[rightSize];

    for (int i = 0; i < leftSize; i++) leftArray[i] = students[left + i];
    for (int j = 0; j < rightSize; j++) rightArray[j] = students[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < leftSize && j < rightSize)
    {
        bool takeLeft = ascending
            ? leftArray[i].getCGPA() <= rightArray[j].getCGPA()
            : leftArray[i].getCGPA() >= rightArray[j].getCGPA();

        if (takeLeft) students[k++] = leftArray[i++];
        else students[k++] = rightArray[j++];
    }

    while (i < leftSize) students[k++] = leftArray[i++];
    while (j < rightSize) students[k++] = rightArray[j++];

    delete[] leftArray;
    delete[] rightArray;
}

void StudentArray::mergeSortByCGPA(int left, int right, bool ascending)
{
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSortByCGPA(left, mid, ascending);
    mergeSortByCGPA(mid + 1, right, ascending);
    mergeByCGPA(left, mid, right, ascending);
}

void StudentArray::sortByCGPA(bool ascending)
{
    if (size > 1)
    {
        mergeSortByCGPA(0, size - 1, ascending);
        sortedByID = false;
    }
}

void StudentArray::mergeByID(int left, int mid, int right)
{
    int leftSize = mid - left + 1;
    int rightSize = right - mid;
    Student* leftArray = new Student[leftSize];
    Student* rightArray = new Student[rightSize];

    for (int i = 0; i < leftSize; i++) leftArray[i] = students[left + i];
    for (int j = 0; j < rightSize; j++) rightArray[j] = students[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < leftSize && j < rightSize)
    {
        if (leftArray[i].getStudentID() <= rightArray[j].getStudentID())
        {
            students[k++] = leftArray[i++];
        }
        else
        {
            students[k++] = rightArray[j++];
        }
    }

    while (i < leftSize) students[k++] = leftArray[i++];
    while (j < rightSize) students[k++] = rightArray[j++];

    delete[] leftArray;
    delete[] rightArray;
}

void StudentArray::mergeSortByID(int left, int right)
{
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSortByID(left, mid);
    mergeSortByID(mid + 1, right);
    mergeByID(left, mid, right);
}

void StudentArray::sortByStudentID()
{
    if (size > 1)
    {
        mergeSortByID(0, size - 1);
    }
    sortedByID = true;
}

Student* StudentArray::binarySearch(const string& studentID)
{
    if (isEmpty()) return NULL;
    if (!sortedByID) sortByStudentID();

    int left = 0;
    int right = size - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        string currentID = students[mid].getStudentID();

        if (currentID == studentID) return &students[mid];
        if (currentID < studentID) left = mid + 1;
        else right = mid - 1;
    }

    return NULL;
}

int StudentArray::getSize() const
{
    return size;
}

bool StudentArray::isEmpty() const
{
    return size == 0;
}

bool StudentArray::isFull() const
{
    return size == capacity;
}

void StudentArray::clear()
{
    size = 0;
    sortedByID = false;
}

const Student& StudentArray::getStudentAt(int index) const
{
    static Student emptyStudent;
    if (index < 0 || index >= size)
    {
        return emptyStudent;
    }
    return students[index];
}

long long StudentArray::estimatedMemoryBytes() const
{
    return static_cast<long long>(size) * static_cast<long long>(sizeof(Student));
}
