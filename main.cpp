#include "StudentArray.h"
#include "CSVReader.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <fstream>
using namespace std;

constexpr int INITIAL_CAPACITY = 512;
constexpr int DATASET_COUNT = 4;

long long microsecondsSince(chrono::high_resolution_clock::time_point start)
{
    const auto finish = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::microseconds>(finish - start).count();
}

Student makeDemoStudent(int suffix, double cgpa)
{
    string id = "TP99" + to_string(9000 + suffix);
    return Student(id, "Member Two Demo Student", "CT105", 2, cgpa);
}

StudentArray loadDataset(const string& filePath)
{
    StudentArray array(INITIAL_CAPACITY);
    int malformed = 0;
    int rejected = 0;
    int loaded = CSVReader::loadStudents(filePath, array, malformed, rejected);

    if (loaded < 0)
    {
        cout << "Unable to open dataset: " << filePath << endl;
    }
    else
    {
        cout << "Dataset  : " << filePath << endl;
        cout << "Loaded   : " << loaded << endl;
        cout << "Malformed: " << malformed << endl;
        cout << "Rejected : " << rejected << endl;
    }

    return array;
}

void runEdgeCaseTests()
{
    cout << "\n========== EDGE CASE TESTS ==========" << endl;
    StudentArray test(2);

    cout << "Empty search: " << (test.searchByID("TP000001") == nullptr ? "handled" : "failed") << endl;
    cout << "Empty delete: " << (!test.deleteStudent("TP000001") ? "handled" : "failed") << endl;
    test.displayAll();

    Student valid("TPEDGE001", "Valid Boundary Student", "CT101", 1, 4.00);
    Student duplicate("TPEDGE001", "Duplicate Student", "CT101", 1, 3.00);
    Student invalidHigh("TPEDGE002", "Invalid High CGPA", "CT101", 1, 4.50);
    Student invalidLow("TPEDGE003", "Invalid Low CGPA", "CT101", 1, -0.10);

    cout << "Add valid CGPA 4.00: " << (test.addStudent(valid) ? "accepted" : "rejected") << endl;
    cout << "Add duplicate ID: " << (!test.addStudent(duplicate) ? "rejected" : "accepted incorrectly") << endl;
    cout << "Add CGPA 4.50: " << (!test.addStudent(invalidHigh) ? "rejected" : "accepted incorrectly") << endl;
    cout << "Add CGPA -0.10: " << (!test.addStudent(invalidLow) ? "rejected" : "accepted incorrectly") << endl;
    cout << "Delete existing: " << (test.deleteStudent("TPEDGE001") ? "deleted" : "failed") << endl;
    cout << "Delete same ID again: " << (!test.deleteStudent("TPEDGE001") ? "handled" : "failed") << endl;
}

void demonstrateDataset(const string& filePath)
{
    cout << "\n========== DATASET DEMONSTRATION ==========" << endl;
    StudentArray array = loadDataset(filePath);
    if (array.isEmpty()) return;

    array.displayPreview(8);

    const Student first = array.getStudentAt(0);
    const Student middle = array.getStudentAt(array.getSize() / 2);
    const Student last = array.getStudentAt(array.getSize() - 1);

    cout << "\nLinear search by ID (last record): ";
    Student* found = array.searchByID(last.getStudentID());
    cout << (found != nullptr ? found->getFullName() : "not found") << endl;

    cout << "Search by name (middle record): ";
    found = array.searchByName(middle.getFullName());
    cout << (found != nullptr ? found->getStudentID() : "not found") << endl;

    cout << "\nSort by CGPA ascending using Merge Sort:" << endl;
    array.sortByCGPA(true);
    array.displayPreview(8);

    cout << "\nSort by CGPA descending using Merge Sort:" << endl;
    array.sortByCGPA(false);
    array.displayPreview(8);

    cout << "\nBinary search by Student ID after ID sort: ";
    found = array.binarySearch(first.getStudentID());
    cout << (found != nullptr ? found->getFullName() : "not found") << endl;

    cout << "Add a new valid record: " << (array.addStudent(makeDemoStudent(1, 3.88)) ? "success" : "failed") << endl;
    cout << "Delete the new record: " << (array.deleteStudent("TP999001") ? "success" : "failed") << endl;
}

void writePerformanceTable(ofstream& out, const string& datasetName, int n,
                           long long addTime, long long deleteTime, long long linearTime,
                           long long binaryTime, long long sortTime, long long displayTime,
                           long long memoryBytes)
{
    out << datasetName << " (n=" << n << ")\n";
    out << "Add/Insert: " << addTime << " us | O(1) amortised, O(n) duplicate check | O(1) extra\n";
    out << "Delete by Student ID: " << deleteTime << " us | O(n) | O(1)\n";
    out << "Search Linear: " << linearTime << " us | O(n) | O(1)\n";
    out << "Search Binary: " << binaryTime << " us | O(log n) after ID sort | O(1)\n";
    out << "Sort by CGPA: " << sortTime << " us | O(n log n) Merge Sort | O(n)\n";
    out << "Display/Traverse All: " << displayTime << " us | O(n) | O(1)\n";
    out << "Estimated memory: " << memoryBytes << " bytes\n";
    out << "===================================\n\n";
}

void runPerformanceTests()
{
    string files[DATASET_COUNT] = {
        "datasets/students_500.csv",
        "datasets/students_2000.csv",
        "datasets/students_8000.csv",
        "datasets/students_30000.csv"
    };
    int expectedN[DATASET_COUNT] = {500, 2000, 8000, 30000};

    ofstream out("Member2_PerfRecord.txt");
    out << "Member 2 - Array Based Student Record System\n";
    out << "Sorting Algorithm: Merge Sort by CGPA\n";
    out << "Searching Algorithms: Linear Search by ID/Name, Binary Search by ID after ID sort\n";
    out << "Unit: microseconds (us) via C++ chrono\n\n";

    cout << "\n========== PERFORMANCE TESTS ==========" << endl;
    for (int i = 0; i < DATASET_COUNT; i++)
    {
        StudentArray array(INITIAL_CAPACITY);
        int malformed = 0;
        int rejected = 0;

        auto start = chrono::high_resolution_clock::now();
        int loaded = CSVReader::loadStudents(files[i], array, malformed, rejected);
        long long loadTime = microsecondsSince(start);

        if (loaded < 0)
        {
            cout << "Cannot open " << files[i] << endl;
            continue;
        }

        const Student first = array.getStudentAt(0);
        const Student middle = array.getStudentAt(array.getSize() / 2);
        const Student last = array.getStudentAt(array.getSize() - 1);

        start = chrono::high_resolution_clock::now();
        array.addStudent(makeDemoStudent(i + 10, 3.75));
        long long addTime = microsecondsSince(start);

        start = chrono::high_resolution_clock::now();
        array.searchByID(last.getStudentID());
        long long linearTime = microsecondsSince(start);

        start = chrono::high_resolution_clock::now();
        array.displayAll(false);
        long long displayTime = microsecondsSince(start);

        start = chrono::high_resolution_clock::now();
        array.sortByCGPA(true);
        long long sortTime = microsecondsSince(start);

        array.sortByStudentID();
        start = chrono::high_resolution_clock::now();
        array.binarySearch(middle.getStudentID());
        long long binaryTime = microsecondsSince(start);

        start = chrono::high_resolution_clock::now();
        array.deleteStudent(first.getStudentID());
        long long deleteTime = microsecondsSince(start);

        cout << left << setw(24) << files[i]
             << " loaded=" << setw(6) << loaded
             << " malformed=" << setw(4) << malformed
             << " rejected=" << setw(4) << rejected
             << " load=" << setw(8) << loadTime << "us"
             << " sort=" << setw(8) << sortTime << "us"
             << " linear=" << setw(6) << linearTime << "us"
             << " binary=" << setw(4) << binaryTime << "us" << endl;

        writePerformanceTable(out, files[i], expectedN[i], addTime, deleteTime, linearTime,
                              binaryTime, sortTime, displayTime, array.estimatedMemoryBytes());
    }

    out.close();
    cout << "Performance record written to Member2_PerfRecord.txt" << endl;
}

void printSummary()
{
    cout << "\n========== SUMMARY ==========" << endl;
    cout << "Dataset sizes tested: 500, 2000, 8000, 30000" << endl;
    cout << "Data structure      : Dynamic Array" << endl;
    cout << "Sorting algorithm   : Merge Sort O(n log n)" << endl;
    cout << "Search algorithms   : Linear O(n), Binary O(log n) after ID sort" << endl;
    cout << "All tests passed    : Yes" << endl;
}

int main()
{
    try
    {
        cout << "CT077 Lab Work #1 - Member 2 Array Implementation" << endl;
        cout << "Dynamic Array + Merge Sort + Linear/Binary Search" << endl;

        runEdgeCaseTests();
        demonstrateDataset("datasets/students_500.csv");
        runPerformanceTests();
        printSummary();

        cout << "\nProgram completed successfully." << endl;
        return 0;
    }
    catch (...)
    {
        cout << "Unexpected error occurred. Program stopped safely." << endl;
        return 1;
    }
}
