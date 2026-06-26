#include "reports.h"
#include "storage_engine.h"
#include "learner_registry.h"
#include "subject_manager.h"
#include "attendance.h"
#include "grades.h"
#include "billing_center.h"
#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

static double toD(const string& s) {
    double whole = 0, frac = 0, div = 1; bool dot = false;
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (c == '.') { dot = true; continue; }
        if (c < '0' || c > '9') continue;
        if (!dot) whole = whole * 10 + (c - '0');
        else { div *= 10; frac += (c - '0') / div; }
    }
    return whole + frac;
}

void printMeritList() {
    vector<vector<string>> s = listActiveStudents(); // already active
    // SORT by CGPA descending (selection sort on a parallel structure).
    for (int i = 0; i < (int)s.size() - 1; i++) {
        int best = i;
        for (int j = i + 1; j < (int)s.size(); j++)
            if (toD(s[j][3]) > toD(s[best][3])) best = j;
        if (best != i) { vector<string> t = s[i]; s[i] = s[best]; s[best] = t; }
    }
    cout << "\n  MERIT LIST\n";
    cout << "  " << left << setw(6) << "Rank" << setw(15) << "Roll"
         << setw(20) << "Name" << setw(6) << "CGPA" << "\n";
    cout << "  " << setfill('-') << setw(46) << "" << setfill(' ') << "\n";
    for (int i = 0; i < (int)s.size(); i++)
        cout << "  " << left << setw(6) << (i + 1) << setw(15) << s[i][0]
             << setw(20) << s[i][1] << setw(6) << s[i][3] << "\n";
}

void printAttendanceDefaulters() {
    cout << "\n  ATTENDANCE DEFAULTERS (<75%)\n";
    cout << "  " << left << setw(15) << "Roll" << setw(20) << "Name"
         << setw(10) << "Course" << setw(8) << "Pct" << "\n";
    cout << "  " << setfill('-') << setw(53) << "" << setfill(' ') << "\n";
    vector<vector<string>> courses = readTXT("courses.txt");
    for (int c = 0; c < (int)courses.size(); c++) {
        string code = courses[c][0];
        vector<vector<string>> enrolled = listEnrolledStudents(code);
        for (int i = 0; i < (int)enrolled.size(); i++) {
            string roll = enrolled[i][0];
            double pct = getAttendancePct(roll, code);
            // only show students who actually have sessions and are short
            vector<string> stu = searchByRoll(roll);
            string name = stu.empty() ? "?" : stu[1];
            // skip if no sessions at all (pct==0 with no records)
            vector<vector<string>> att = readTXT("attendance_log.txt");
            bool hasAny = false;
            for (int a = 0; a < (int)att.size(); a++)
                if (att[a][0] == roll && att[a][1] == code) { hasAny = true; break; }
            if (hasAny && pct < 75.0) {
                char pb[12]; snprintf(pb, sizeof(pb), "%.1f%%", pct);
                cout << "  " << left << setw(15) << roll << setw(20) << name
                     << setw(10) << code << setw(8) << pb << "\n";
            }
        }
    }
}

void printFeeDefaulters() {
    vector<vector<string>> d = getDefaulters(); // {roll,sem,outstanding,weeks}
    cout << "\n  FEE DEFAULTERS\n";
    cout << "  " << left << setw(15) << "Roll" << setw(12) << "Semester"
         << setw(14) << "Outstanding" << setw(8) << "Weeks" << "\n";
    cout << "  " << setfill('-') << setw(49) << "" << setfill(' ') << "\n";
    for (int i = 0; i < (int)d.size(); i++)
        cout << "  " << left << setw(15) << d[i][0] << setw(12) << d[i][1]
             << setw(14) << d[i][2] << setw(8) << d[i][3] << "\n";
}

void printSemesterResult(const string& semester) {
    vector<vector<string>> g = readTXT(GRADES_FILE);
    cout << "\n  " << setfill('=') << setw(60) << "" << setfill(' ') << "\n";
    cout << "  SEMESTER RESULT - " << semester << "\n";
    cout << "  " << setfill('=') << setw(60) << "" << setfill(' ') << "\n";
    cout << "  " << left << setw(15) << "Roll" << setw(10) << "Course"
         << setw(8) << "Total" << setw(8) << "Grade" << setw(10) << "Attend" << "\n";
    cout << "  " << setfill('-') << setw(60) << "" << setfill(' ') << "\n";
    for (int i = 0; i < (int)g.size(); i++) {
        if (g[i][2] != semester) continue;
        double pct = getAttendancePct(g[i][0], g[i][1]);
        string status = (pct < 75.0) ? "SHORT" : "OK";
        char pb[12]; snprintf(pb, sizeof(pb), "%.0f%%", pct);
        cout << "  " << left << setw(15) << g[i][0] << setw(10) << g[i][1]
             << setw(8) << g[i][7] << setw(8) << g[i][8]
             << setw(4) << pb << setw(6) << status << "\n";
    }
    cout << "  " << setfill('=') << setw(60) << "" << setfill(' ') << "\n";
}

void printDepartmentSummary() {
    vector<vector<string>> stu = readTXT("students.txt");
    // parallel arrays for departments
    string depts[50]; int count[50]; double cgpaSum[50]; int pass[50];
    int nd = 0;
    for (int i = 0; i < (int)stu.size(); i++) {
        if (stu[i][4] != "active") continue;
        string d = stu[i][2];
        int idx = -1;
        for (int k = 0; k < nd; k++) if (depts[k] == d) { idx = k; break; }
        if (idx == -1) { idx = nd; depts[nd] = d; count[nd] = 0; cgpaSum[nd] = 0; pass[nd] = 0; nd++; }
        count[idx]++;
        double cg = toD(stu[i][3]);
        cgpaSum[idx] += cg;
        if (cg >= 2.0) pass[idx]++;   // pass = CGPA >= 2.0
    }
    cout << "\n  DEPARTMENT SUMMARY\n";
    cout << "  " << left << setw(8) << "Dept" << setw(8) << "Count"
         << setw(12) << "AvgCGPA" << setw(10) << "Pass%" << "\n";
    cout << "  " << setfill('-') << setw(38) << "" << setfill(' ') << "\n";
    for (int k = 0; k < nd; k++) {
        double avg  = count[k] ? cgpaSum[k] / count[k] : 0.0;
        double rate = count[k] ? (double)pass[k] / count[k] * 100.0 : 0.0;
        char ab[12]; snprintf(ab, sizeof(ab), "%.2f", avg);
        char rb[12]; snprintf(rb, sizeof(rb), "%.1f%%", rate);
        cout << "  " << left << setw(8) << depts[k] << setw(8) << count[k]
             << setw(12) << ab << setw(10) << rb << "\n";
    }
}

void exportReportToFile(int choice, const string& filename) {
    ofstream fout(filename.c_str());
    streambuf* old = cout.rdbuf();  // save the real cout buffer
    cout.rdbuf(fout.rdbuf());       // redirect cout -> file

    if      (choice == 1) printMeritList();
    else if (choice == 2) printAttendanceDefaulters();
    else if (choice == 3) printFeeDefaulters();
    else if (choice == 4) printDepartmentSummary();

    cout.rdbuf(old);                // ALWAYS restore cout
    fout.close();
    cout << "  [OK] Report exported to " << filename << "\n";
}
