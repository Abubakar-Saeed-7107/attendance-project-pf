#ifndef REPORTS_H
#define REPORTS_H

#include <string>
using namespace std;

// M7 - Reports. Depends on: grades, attendance, billing_center (and below them).

void printMeritList();                              // active students by CGPA desc
void printAttendanceDefaulters();                   // any course < 75%
void printFeeDefaulters();                          // outstanding + weeks overdue
void printSemesterResult(const string& semester);   // bordered result sheet
void printDepartmentSummary();                      // per-dept count/avg/pass rate

// Redirects cout to a file, runs one report, then restores cout.
// choice: 1=merit 2=attendance 3=fee 4=dept
void exportReportToFile(int choice, const string& filename);

#endif
