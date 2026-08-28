#ifndef CSVREADER_H
#define CSVREADER_H

#include "StudentArray.h"
#include <string>

class CSVReader
{
private:
    static std::string trim(const std::string& value);

    static bool parseStudentLine(const std::string& line,
                                 Student& student);

public:
    // Returns -1 for a missing file, -2 for an empty file, or the number loaded.
    static int loadStudents(
        const std::string& filePath,
        StudentArray& array,
        int& malformedLines,
        int& duplicateOrInvalidLines);
};

#endif
