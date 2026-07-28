# Student Record Management System

A C++ student record management system built around a custom dynamic array. The
project supports CSV import, record management, sorting, searching, validation,
and performance measurement without using STL containers.

## Features

- Add and delete student records
- Search by student ID or full name
- Sort records by CGPA in ascending or descending order
- Perform binary search by student ID after sorting
- Load and validate records from CSV files
- Reject duplicate IDs, invalid CGPA values, malformed rows, and incorrect data types
- Measure execution time and estimate memory usage across datasets of up to 30,000 records

## Data Structures and Algorithms

| Component | Implementation | Complexity |
| --- | --- | --- |
| Storage | Dynamic array implemented from scratch | Amortised O(1) resize |
| CGPA sorting | Merge sort | O(n log n) time, O(n) space |
| ID/name search | Linear search | O(n) time, O(1) space |
| Student ID search | Binary search after ID sorting | O(log n) time, O(1) space |

## Technologies

- C++11
- Visual Studio Code
- g++ or clang++
- C++ `chrono` for performance measurement

## My Contribution

This was an academic team project. I was responsible for the array-based module,
including the custom dynamic array, record operations, merge sort, linear and
binary search, CSV parsing and validation, edge-case checks, and performance
measurement.

## Project Structure

```text
.
├── main.cpp                  # Demonstration, edge-case checks, and performance tests
├── Student.h                 # Student model
├── StudentArray.h/.cpp       # Dynamic array and record operations
├── CSVReader.h/.cpp          # CSV parsing and validation
├── Member2_PerfRecord.txt    # Generated performance results
└── datasets/                 # Test datasets containing 500 to 30,000 records
```

## Build and Run

From the project directory, compile with:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp StudentArray.cpp CSVReader.cpp -o student_record_system
```

Run the program:

```bash
./student_record_system
```

The program runs edge-case checks, demonstrates record operations, evaluates the
four included datasets, and writes timing results to `Member2_PerfRecord.txt`.

## Validation Covered

- Empty structure searches and deletions
- Duplicate student IDs
- Missing or malformed CSV fields
- Invalid year and CGPA values
- Empty and unavailable CSV files
- Unexpected extra CSV columns
