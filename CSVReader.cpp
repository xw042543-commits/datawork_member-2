#include "CSVReader.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cerrno>
using namespace std;

string CSVReader::trim(const string& value)
{
    int start = 0;
    int end = static_cast<int>(value.length()) - 1;

    while (start <= end && (value[start] == ' ' || value[start] == '\t' || value[start] == '\r')) start++;
    while (end >= start && (value[end] == ' ' || value[end] == '\t' || value[end] == '\r')) end--;

    if (start > end) return "";
    return value.substr(start, end - start + 1);
}

bool CSVReader::parseStudentLine(const string& line, Student& student)
{
    if (line.empty())
    {
        return false;
    }

    string fields[6];
    string token;
    stringstream ss(line);
    int count = 0;

    while (getline(ss, token, ','))
    {
        if (count >= 6) return false; // extra comma / extra column
        fields[count] = trim(token);
        count++;
    }

    if (count != 6) return false;
    for (int i = 0; i < 6; i++)
    {
        if (fields[i] == "") return false;
    }

    char* yearEnd = NULL;
    errno = 0;
    long year = strtol(fields[3].c_str(), &yearEnd, 10);
    if (errno != 0 || yearEnd == fields[3].c_str() || *yearEnd != '\0' || year <= 0 || year > 10)
    {
        return false;
    }

    char* cgpaEnd = NULL;
    errno = 0;
    double cgpa = strtod(fields[4].c_str(), &cgpaEnd);
    if (errno != 0 || cgpaEnd == fields[4].c_str() || *cgpaEnd != '\0' || cgpa < 0.0 || cgpa > 4.0)
    {
        return false;
    }

    student = Student(fields[0], fields[1], fields[2], static_cast<int>(year), cgpa);
    return true;
}

int CSVReader::loadStudents(const string& filePath, StudentArray& array, int& malformedLines, int& duplicateOrInvalidLines)
{
    ifstream file(filePath.c_str());
    if (!file.is_open())
    {
        return -1;
    }

    string line;
    int loaded = 0;
    malformedLines = 0;
    duplicateOrInvalidLines = 0;

    if (!getline(file, line))
    {
        file.close();
        return -2;
    }

    while (getline(file, line))
    {
        Student student;
        if (!parseStudentLine(line, student))
        {
            malformedLines++;
            continue;
        }

        if (array.addStudent(student))
        {
            loaded++;
        }
        else
        {
            duplicateOrInvalidLines++;
        }
    }

    file.close();
    return loaded;
}
