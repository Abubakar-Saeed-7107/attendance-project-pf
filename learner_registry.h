#ifndef STUDENT_OPS_H
#define STUDENT_OPS_H

#include <string>
#include <vector>
using namespace std;

// M2 - Student Operations. Depends on: storage_engine.
// students.txt columns:  0=roll 1=name 2=dept 3=cgpa 4=status

const string STUDENTS_FILE = "students.txt";

// Validates the roll format BSAI-YY-XXX (e.g. BSAI-23-001) using substr/char
// checks only - NO regex.
bool isValidRoll(const string& roll);

// Returns true if the name contains no digit characters.
bool nameHasNoDigits(const string& name);

// Adds a student after validating roll, duplicates, name and cgpa range.
// Returns true on success, false (with a printed reason) on failure.
bool addStudent(const string& roll, const string& name,
                const string& dept, double cgpa);

// Returns the student row, or empty vector if roll not found.
vector<string> searchByRoll(const string& roll);

// Returns all students whose NAME contains the given substring.
vector<vector<string>> searchByName(const string& sub);

// Updates one field (cannot be the roll = field 0). Rewrites the file.
bool updateStudent(const string& roll, int fieldIndex, const string& newValue);

// Soft delete: sets status to "inactive" (row stays in the file).
bool softDelete(const string& roll);

// Returns active students sorted by roll using SELECTION SORT.
vector<vector<string>> listActiveStudents();

#endif
