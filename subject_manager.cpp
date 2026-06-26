#include "subject_manager.h"
#include "storage_engine.h"
#include "learner_registry.h"
#include <iostream>
using namespace std;

const string GRADES_FILE_C = "grades.txt"; // grades.txt col: 0 roll,1 code,...,9 grade

string enrollResultText(EnrollResult r) {
    if (r == ENROLL_OK)            return "Enrolled successfully.";
    if (r == ERR_STUDENT_INACTIVE) return "Student is inactive / not found.";
    if (r == ERR_COURSE_NOT_FOUND) return "Course does not exist.";
    if (r == ERR_NO_SEATS)         return "No seats available.";
    if (r == ERR_ALREADY_ENROLLED) return "Student already enrolled in this course.";
    if (r == ERR_CREDIT_LIMIT)     return "Credit load would exceed 21 hours.";
    if (r == ERR_PREREQ_NOT_MET)   return "Prerequisite not satisfied.";
    return "Unknown.";
}

int enrolledCount(const string& code) {
    vector<vector<string>> en = readTXT(ENROLLMENTS_FILE);
    int count = 0;
    for (int i = 0; i < (int)en.size(); i++)
        if (en[i][1] == code && en[i][3] == "enrolled") count++;
    return count;
}

int getCreditLoad(const string& roll, const string& semester) {
    vector<vector<string>> en  = readTXT(ENROLLMENTS_FILE);
    vector<vector<string>> crs = readTXT(COURSES_FILE);
    int total = 0;
    for (int i = 0; i < (int)en.size(); i++) {           // each enrollment
        if (en[i][0] == roll && en[i][2] == semester && en[i][3] == "enrolled") {
            for (int j = 0; j < (int)crs.size(); j++) {  // matching course
                if (crs[j][0] == en[i][1]) {
                    // convert credits string to int manually
                    int c = 0;
                    string cs = crs[j][2];
                    for (int k = 0; k < (int)cs.length(); k++)
                        if (cs[k] >= '0' && cs[k] <= '9') c = c * 10 + (cs[k] - '0');
                    total += c;
                    break;
                }
            }
        }
    }
    return total;
}

bool checkPrerequisite(const string& roll, const string& code) {
    vector<string> course = findRow(COURSES_FILE, 0, code);
    if (course.empty()) return false;
    string prereq = course[4];
    if (prereq == "NONE") return true;           // nothing required

    // Look in grades.txt for this student + prereq course, grade != F.
    vector<vector<string>> g = readTXT(GRADES_FILE_C);
    for (int i = 0; i < (int)g.size(); i++) {
        if (g[i][0] == roll && g[i][1] == prereq) {
            string grade = g[i][9];
            if (grade != "F") return true;
        }
    }
    return false;
}

EnrollResult enrollStudent(const string& roll, const string& code,
                           const string& semester) {
    vector<string> stu = searchByRoll(roll);
    if (stu.empty() || stu[4] != "active") return ERR_STUDENT_INACTIVE;

    vector<string> course = findRow(COURSES_FILE, 0, code);
    if (course.empty()) return ERR_COURSE_NOT_FOUND;

    // already enrolled?
    vector<vector<string>> en = readTXT(ENROLLMENTS_FILE);
    for (int i = 0; i < (int)en.size(); i++)
        if (en[i][0] == roll && en[i][1] == code && en[i][3] == "enrolled")
            return ERR_ALREADY_ENROLLED;

    // seats
    int seats = 0;
    string ss = course[3];
    for (int k = 0; k < (int)ss.length(); k++)
        if (ss[k] >= '0' && ss[k] <= '9') seats = seats * 10 + (ss[k] - '0');
    if (enrolledCount(code) >= seats) return ERR_NO_SEATS;

    // credit limit
    int courseCredits = 0;
    string cs = course[2];
    for (int k = 0; k < (int)cs.length(); k++)
        if (cs[k] >= '0' && cs[k] <= '9') courseCredits = courseCredits * 10 + (cs[k] - '0');
    if (getCreditLoad(roll, semester) + courseCredits > MAX_CREDIT_LOAD)
        return ERR_CREDIT_LIMIT;

    // prerequisite
    if (!checkPrerequisite(roll, code)) return ERR_PREREQ_NOT_MET;

    vector<string> row;
    row.push_back(roll);
    row.push_back(code);
    row.push_back(semester);
    row.push_back("enrolled");
    appendTXT(ENROLLMENTS_FILE, row);
    return ENROLL_OK;
}

bool dropCourse(const string& roll, const string& code, const string& semester) {
    // Block the drop if any attendance exists for this student+course.
    vector<vector<string>> att = readTXT("attendance_log.txt");
    for (int i = 0; i < (int)att.size(); i++) {
        if (att[i][0] == roll && att[i][1] == code) {
            cout << "  [X] Cannot drop: attendance already recorded.\n";
            return false;
        }
    }
    vector<string> header = readHeader(ENROLLMENTS_FILE);
    vector<vector<string>> en = readTXT(ENROLLMENTS_FILE);
    bool done = false;
    for (int i = 0; i < (int)en.size(); i++) {
        if (en[i][0] == roll && en[i][1] == code &&
            en[i][2] == semester && en[i][3] == "enrolled") {
            en[i][3] = "dropped";
            done = true;
            break;
        }
    }
    if (done) writeTXT(ENROLLMENTS_FILE, header, en);
    else cout << "  [X] Active enrollment not found.\n";
    return done;
}

vector<vector<string>> listEnrolledStudents(const string& code) {
    vector<vector<string>> result;
    vector<vector<string>> en = readTXT(ENROLLMENTS_FILE);
    for (int i = 0; i < (int)en.size(); i++)
        if (en[i][1] == code && en[i][3] == "enrolled")
            result.push_back(en[i]);
    return result;
}
