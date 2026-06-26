#include "attendance.h"
#include "storage_engine.h"
#include "subject_manager.h"
#include <iostream>
#include <iomanip>
using namespace std;

// --- module-level backup snapshot (the "pre-session vector") --------------
static vector<vector<string>> g_backupRows;
static vector<string>         g_backupHeader;
static bool                   g_hasBackup = false;

void markAttendance(const string& code, const string& semester, const string& date) {
    vector<vector<string>> enrolled = listEnrolledStudents(code);
    if (enrolled.empty()) {
        cout << "  [X] No enrolled students for " << code << ".\n";
        return;
    }
    // 1) Snapshot the CURRENT file before we change anything.
    g_backupHeader = readHeader(ATTENDANCE_FILE);
    g_backupRows   = readTXT(ATTENDANCE_FILE);
    g_hasBackup    = true;

    // 2) Prompt for each enrolled student and append.
    for (int i = 0; i < (int)enrolled.size(); i++) {
        string roll = enrolled[i][0];
        string mark;
        cout << "  " << roll << " - enter P/A/L: ";
        cin  >> mark;
        if (mark != "P" && mark != "A" && mark != "L") mark = "A"; // default
        vector<string> row;
        row.push_back(roll);
        row.push_back(code);
        row.push_back(date);
        row.push_back(mark);
        appendTXT(ATTENDANCE_FILE, row);
    }
    cout << "  [OK] Attendance recorded for " << date << ".\n";
}

double getAttendancePct(const string& roll, const string& code) {
    vector<vector<string>> att = readTXT(ATTENDANCE_FILE);
    double present = 0.0, late = 0.0, total = 0.0;
    for (int i = 0; i < (int)att.size(); i++) {
        if (att[i][0] == roll && att[i][1] == code) {
            total += 1.0;
            if      (att[i][3] == "P") present += 1.0;
            else if (att[i][3] == "L") late    += 1.0;
        }
    }
    if (total == 0.0) return 0.0;
    return (present + 0.5 * late) / total * 100.0;
}

vector<string> getShortageList(const string& code) {
    vector<string> shortage;
    vector<vector<string>> enrolled = listEnrolledStudents(code);
    for (int i = 0; i < (int)enrolled.size(); i++) {
        string roll = enrolled[i][0];
        if (getAttendancePct(roll, code) < 75.0) shortage.push_back(roll);
    }
    return shortage;
}

bool undoLastSession() {
    if (!g_hasBackup) {
        cout << "  [X] No session backup to undo.\n";
        return false;
    }
    writeTXT(ATTENDANCE_FILE, g_backupHeader, g_backupRows);
    g_hasBackup = false;
    cout << "  [OK] Last session undone.\n";
    return true;
}

void printDailySheet(const string& code, const string& date) {
    vector<vector<string>> enrolled = listEnrolledStudents(code);
    vector<vector<string>> att      = readTXT(ATTENDANCE_FILE);

    cout << "\n  Daily sheet - " << code << " (" << date << ")\n";
    cout << "  " << left << setw(15) << "Roll" << setw(8) << "Status" << "\n";
    cout << "  -----------------------\n";
    for (int i = 0; i < (int)enrolled.size(); i++) {
        string roll = enrolled[i][0];
        string status = "-";
        for (int j = 0; j < (int)att.size(); j++) {
            if (att[j][0] == roll && att[j][1] == code && att[j][2] == date) {
                status = att[j][3];
                break;
            }
        }
        cout << "  " << left << setw(15) << roll << setw(8) << status << "\n";
    }
}
