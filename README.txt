CT077-3-2-DSTR Lab Work #1 - Member 2 README
================================================

Project Title
-------------
Student Record Management System using Dynamic Array in C++

Member Role
-----------
Member 2 - Part A: Array-based implementation

Development Environment
-----------------------
Operating System : macOS
Editor           : Visual Studio Code
Language         : C++
Compiler         : g++ / clang++

Implemented Data Structure
--------------------------
This program uses a dynamic array implemented from scratch. No STL containers such as vector, list, array, map, queue, stack, or algorithm are used.

Implemented Algorithms
----------------------
1. Merge Sort by CGPA
   Time Complexity  : O(n log n)
   Space Complexity : O(n)

2. Linear Search by Student ID / Name
   Time Complexity  : O(n)
   Space Complexity : O(1)

3. Binary Search by Student ID
   Time Complexity  : O(log n)
   Space Complexity : O(1)
   Note: The array is sorted by Student ID before binary search is performed.

Implemented Operations
----------------------
1. Add student record
2. Delete student by Student ID
3. Search student by Student ID
4. Search student by Full Name
5. Display all records / preview records
6. Sort records by CGPA ascending and descending
7. Binary search by Student ID after sorting by ID
8. Load records from CSV files
9. Measure performance using chrono in microseconds
10. Estimate memory usage using size * sizeof(Student)

Error Handling Included
-----------------------
1. Empty structure search and delete
2. Duplicate Student ID rejection
3. Delete non-existent Student ID
4. Invalid CGPA rejection, including values below 0.0 or above 4.0
5. Malformed CSV line handling
6. Empty CSV file handling
7. Wrong data type handling for Year and CGPA
8. Extra CSV column detection

Project Files
-------------
main.cpp                 Main driver program, edge-case tests, demonstration, performance tests
Student.h                Student class definition and display function
Student.cpp              Empty implementation file because Student methods are defined in Student.h
StudentArray.h           Dynamic array class declaration
StudentArray.cpp         Dynamic array operations, merge sort, binary search, memory estimate
CSVReader.h              CSV reader class declaration
CSVReader.cpp            CSV parsing, validation, and loading logic
Member2_PerfRecord.txt   Performance result file generated after running the program
datasets/                Required CSV dataset folder

Dataset Files Required
----------------------
The following files must be inside the datasets folder:

datasets/students_500.csv
datasets/students_2000.csv
datasets/students_8000.csv
datasets/students_30000.csv
datasets/programmes.csv
datasets/DATASET_README.txt

How to Compile on macOS Terminal
--------------------------------
Open Terminal in this project folder and run:

g++ -std=c++11 -Wall -Wextra -pedantic main.cpp StudentArray.cpp CSVReader.cpp Student.cpp -o member2_app

How to Run on macOS Terminal
----------------------------
After compiling, run:

./member2_app

How to Compile and Run in VS Code on macOS
------------------------------------------
1. Open Visual Studio Code.
2. Open the folder named "datawork_member 2".
3. Open a new terminal in VS Code using Terminal > New Terminal.
4. Make sure the terminal path is inside the project folder.
5. Run the compile command:

   g++ -std=c++11 -Wall -Wextra -pedantic main.cpp StudentArray.cpp CSVReader.cpp Student.cpp -o member2_app

6. Run the program:

   ./member2_app

Expected Program Output
-----------------------
The program will display:

1. Edge case tests
2. Dataset loading result
3. Preview of student records
4. Linear search by Student ID
5. Search by student name
6. Merge sort by CGPA ascending
7. Merge sort by CGPA descending
8. Binary search by Student ID
9. Performance tests for all four dataset sizes
10. Final summary

Performance Record
------------------
After running the program, the file below will be generated or updated:

Member2_PerfRecord.txt

This file contains timing results in microseconds for:

1. Add / Insert
2. Delete by Student ID
3. Linear Search
4. Binary Search
5. Sort by CGPA
6. Display / Traverse All
7. Estimated memory usage

Notes for Submission
--------------------
1. Keep the datasets folder in the same directory as the source code.
2. Do not remove Member2_PerfRecord.txt after running the program.
3. The implementation does not use forbidden STL containers.
4. The program was developed and tested on macOS using Visual Studio Code.
5. If submitting as one source file is required, combine the contents of the .h and .cpp files into one file named according to the required format.
