#ifndef COURSE_OPS_H
#define COURSE_OPS_H

#include <string>
#include <vector>
using namespace std;

// M3 - Course Operations. Depends on: storage_engine, learner_registry.
// courses.txt:     0=code 1=title 2=credits 3=seats 4=prereq
// enrollments.txt: 0=roll 1=course_code 2=semester 3=status

const string COURSES_FILE     = "courses.txt";
const string ENROLLMENTS_FILE = "enrollments.txt";
const int    MAX_CREDIT_LOAD  = 21;

// Reasons returned by enrollStudent.
enum EnrollResult {
    ENROLL_OK,
    ERR_STUDENT_INACTIVE,
    ERR_COURSE_NOT_FOUND,
    ERR_NO_SEATS,
    ERR_ALREADY_ENROLLED,
    ERR_CREDIT_LIMIT,
    ERR_PREREQ_NOT_MET
};

EnrollResult enrollStudent(const string& roll, const string& code,
                           const string& semester);
string enrollResultText(EnrollResult r);   // human-readable message

// Drops a course only if NO attendance rows exist for this
// student + course + semester. Sets enrollment status to "dropped".
bool dropCourse(const string& roll, const string& code, const string& semester);

// Sums credit hours of all ENROLLED courses for a student in a semester.
// Nested loop over enrollments x courses.
int getCreditLoad(const string& roll, const string& semester);

// Checks the course's prereq field; if not NONE, confirms a non-F grade
// for that prereq in grades.txt.
bool checkPrerequisite(const string& roll, const string& code);

// Number of currently enrolled (not dropped) students in a course.
int enrolledCount(const string& code);

// All active enrolled students of a course (returns enrollment rows).
vector<vector<string>> listEnrolledStudents(const string& code);

#endif
