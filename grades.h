#ifndef GRADES_H
#define GRADES_H

#include <string>
#include <vector>
using namespace std;

// M5 - Grades. Depends on: storage_engine, learner_registry, attendance.
// grades.txt: 0 roll,1 code,2 semester,3 quiz,4 asgn,5 mid,6 final,7 total,8 grade
const string GRADES_FILE = "grades.txt";

struct Stats { double highest; double lowest; double mean; double median; };

// Average of the best 3 of up to 5 quiz marks (excludes the two lowest).
// Handles n < 3 by averaging whatever is present.
double bestThreeOfFive(double q[], int n);

// quiz*0.10 + asgn*0.10 + mid*0.30 + final*0.50  -> double out of 100.
double computeWeightedTotal(double quiz, double asgn, double mid, double finalM);

// >=85 A, >=80 B+, >=70 B, >=65 C+, >=60 C, >=50 D, else F.
string getLetterGrade(double total);

// Maps a letter grade to GPA points (A=4.0, B+=3.5, ...).
double gradeToPoints(const string& grade);

// Credit-weighted GPA across all graded courses in a semester (manual loop).
double computeGPA(const string& roll, const string& semester);

// highest / lowest / mean / median of all "total" marks in a course.
Stats computeClassStats(const string& code);

// If attendance < 75% in the course, returns "F"; else returns 'grade' unchanged.
string applyAttendancePenalty(const string& roll, const string& code,
                              const string& grade);

// Interactive entry: reads up to 5 quizzes + asgn + mid + final, validates,
// computes total + grade, applies attendance penalty, writes to grades.txt.
void enterMarks(const string& roll, const string& code, const string& semester);

#endif
