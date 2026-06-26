#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
#include <vector>
using namespace std;

// M4 - Attendance. Depends on: storage_engine, subject_manager.
// attendance_log.txt: 0=roll 1=course_code 2=date 3=status (P/A/L)

const string ATTENDANCE_FILE = "attendance_log.txt";

// Prompts P/A/L for every enrolled student of a course on a given date.
// Takes a backup snapshot of the file BEFORE writing, so it can be undone.
void markAttendance(const string& code, const string& semester, const string& date);

// (present + 0.5*late) / totalSessions * 100  for one student in one course.
double getAttendancePct(const string& roll, const string& code);

// Rolls of enrolled students with attendance < 75% in this course.
vector<string> getShortageList(const string& code);

// Restores the file from the pre-session backup. False if no backup exists.
bool undoLastSession();

// Formatted console table: every enrolled student's status for one date.
void printDailySheet(const string& code, const string& date);

#endif
