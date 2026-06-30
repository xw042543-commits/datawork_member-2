#ifndef CSVREADER_H
#define CSVREADER_H

#include "StudentArray.h"
#include <string>

/******************************************************************************
 * Class: CSVReader
 * Purpose:
 *     Read student records from a CSV file and load them into StudentArray.
 ******************************************************************************/

class CSVReader
{
private:
    // Remove leading and trailing whitespace
    static std::string trim(const std::string& value);

    // Parse one line of CSV into a Student object
    static bool parseStudentLine(const std::string& line,
                                 Student& student);

public:
    // Load all students from a CSV file
    // Return:
    //   -1 : File not found
    //   -2 : Empty file
    //   >=0: Number of successfully loaded students
    static int loadStudents(
        const std::string& filePath,
        StudentArray& array,
        int& malformedLines,
        int& duplicateOrInvalidLines);
};

#endif