#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "storage_engine.h"
#include "learner_registry.h"
#include "subject_manager.h"
#include "attendance.h"
#include "grades.h"
#include "billing_center.h"
#include "reports.h"
using namespace std;

void pause() { cout << "\n  (press Enter) "; cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get(); }

// ---- BONUS: search-as-you-type (prefix match, substr + length only) -------
void searchAsYouType() {
    cout << "\n  Type letters of a name; backspace not supported.\n";
    cout << "  Press Enter on a blank prefix to exit.\n";
    string prefix = "";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (true) {
        cout << "\n  Prefix > " << prefix << "\n";
        vector<vector<string>> all = readTXT("students.txt");
        for (int i = 0; i < (int)all.size(); i++) {
            string name = all[i][1];
            // prefix match using length compare + substr only
            if ((int)prefix.length() <= (int)name.length() &&
                name.substr(0, prefix.length()) == prefix) {
                cout << "    " << all[i][0] << "  " << name << "\n";
            }
        }
        cout << "  next char (or Enter to quit): ";
        char c = cin.get();
        if (c == '\n') break;
        prefix += c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // drop rest of line
    }
}

// ---------- LEVEL 2 MENUS ---------------------------------------------------
void studentMenu() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n  -- STUDENTS --\n"
             << "  1) Add  2) Search roll  3) Search name  4) Update CGPA\n"
             << "  5) Soft delete  6) List active  7) Search-as-you-type(BONUS)  0) Back\n  > ";
        cin >> ch;
        if (ch == 1) {
            string r, n, d; double c;
            cout << "  Roll: "; cin >> r;
            cin.ignore(); cout << "  Name: "; getline(cin, n);
            cout << "  Dept: "; cin >> d;
            cout << "  CGPA: "; cin >> c;
            addStudent(r, n, d, c);
        } else if (ch == 2) {
            string r; cout << "  Roll: "; cin >> r;
            vector<string> s = searchByRoll(r);
            if (s.empty()) cout << "  Not found.\n";
            else cout << "  " << s[0] << " | " << s[1] << " | " << s[2]
                      << " | CGPA " << s[3] << " | " << s[4] << "\n";
        } else if (ch == 3) {
            string sub; cout << "  Substring: "; cin >> sub;
            vector<vector<string>> r = searchByName(sub);
            for (int i = 0; i < (int)r.size(); i++)
                cout << "  " << r[i][0] << " | " << r[i][1] << "\n";
        } else if (ch == 4) {
            string r, v; cout << "  Roll: "; cin >> r; cout << "  New CGPA: "; cin >> v;
            updateStudent(r, 3, v);
        } else if (ch == 5) {
            string r; cout << "  Roll: "; cin >> r; softDelete(r);
        } else if (ch == 6) {
            vector<vector<string>> a = listActiveStudents();
            for (int i = 0; i < (int)a.size(); i++)
                cout << "  " << a[i][0] << " | " << a[i][1] << " | CGPA " << a[i][3] << "\n";
        } else if (ch == 7) {
            searchAsYouType();
        }
    }
}

void courseMenu() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n  -- COURSES --\n"
             << "  1) Enroll  2) Drop  3) Credit load  4) List enrolled  0) Back\n  > ";
        cin >> ch;
        if (ch == 1) {
            string r, c, s; cout << "  Roll: "; cin >> r;
            cout << "  Course: "; cin >> c; cout << "  Semester: "; cin >> s;
            EnrollResult res = enrollStudent(r, c, s);
            cout << "  " << enrollResultText(res) << "\n";
        } else if (ch == 2) {
            string r, c, s; cout << "  Roll: "; cin >> r;
            cout << "  Course: "; cin >> c; cout << "  Semester: "; cin >> s;
            dropCourse(r, c, s);
        } else if (ch == 3) {
            string r, s; cout << "  Roll: "; cin >> r; cout << "  Semester: "; cin >> s;
            cout << "  Credit load: " << getCreditLoad(r, s) << " hrs\n";
        } else if (ch == 4) {
            string c; cout << "  Course: "; cin >> c;
            vector<vector<string>> e = listEnrolledStudents(c);
            for (int i = 0; i < (int)e.size(); i++) cout << "  " << e[i][0] << "\n";
        }
    }
}

void attendanceMenu() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n  -- ATTENDANCE --\n"
             << "  1) Mark session  2) View %  3) Shortage list  4) Daily sheet  5) Undo last  0) Back\n  > ";
        cin >> ch;
        if (ch == 1) {
            string c, s, d; cout << "  Course: "; cin >> c;
            cout << "  Semester: "; cin >> s; cout << "  Date(DD-MM-YYYY): "; cin >> d;
            markAttendance(c, s, d);
        } else if (ch == 2) {
            string r, c; cout << "  Roll: "; cin >> r; cout << "  Course: "; cin >> c;
            cout << "  Attendance: " << getAttendancePct(r, c) << "%\n";
        } else if (ch == 3) {
            string c; cout << "  Course: "; cin >> c;
            vector<string> sh = getShortageList(c);
            for (int i = 0; i < (int)sh.size(); i++) cout << "  " << sh[i] << "\n";
        } else if (ch == 4) {
            string c, d; cout << "  Course: "; cin >> c; cout << "  Date: "; cin >> d;
            printDailySheet(c, d);
        } else if (ch == 5) {
            undoLastSession();
        }
    }
}

void gradesMenu() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n  -- GRADES --\n"
             << "  1) Enter marks  2) Compute GPA  3) Class stats  0) Back\n  > ";
        cin >> ch;
        if (ch == 1) {
            string r, c, s; cout << "  Roll: "; cin >> r; cout << "  Course: "; cin >> c;
            cout << "  Semester: "; cin >> s; enterMarks(r, c, s);
        } else if (ch == 2) {
            string r, s; cout << "  Roll: "; cin >> r; cout << "  Semester: "; cin >> s;
            cout << "  GPA: " << computeGPA(r, s) << "\n";
        } else if (ch == 3) {
            string c; cout << "  Course: "; cin >> c;
            Stats st = computeClassStats(c);
            cout << "  High " << st.highest << " Low " << st.lowest
                 << " Mean " << st.mean << " Median " << st.median << "\n";
        }
    }
}

void feeMenu() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n  -- FEES --\n"
             << "  1) Record payment  2) Late fine  3) Receipt  4) Defaulters  0) Back\n  > ";
        cin >> ch;
        if (ch == 1) {
            string r, s, d; double a; cout << "  Roll: "; cin >> r;
            cout << "  Semester: "; cin >> s; cout << "  Amount: "; cin >> a;
            cout << "  Paid date(DD-MM-YYYY): "; cin >> d; recordPayment(r, s, a, d);
        } else if (ch == 2) {
            string r, s; cout << "  Roll: "; cin >> r; cout << "  Semester: "; cin >> s;
            cout << "  Late fine: " << computeLateFine(r, s) << "\n";
        } else if (ch == 3) {
            string r, s; cout << "  Roll: "; cin >> r; cout << "  Semester: "; cin >> s;
            generateReceipt(r, s);
        } else if (ch == 4) {
            printFeeDefaulters();
        }
    }
}

void reportsMenu() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n  -- REPORTS --\n"
             << "  1) Merit list  2) Attendance defaulters  3) Fee defaulters\n"
             << "  4) Semester result  5) Dept summary  6) Export to file  0) Back\n  > ";
        cin >> ch;
        if (ch == 1) printMeritList();
        else if (ch == 2) printAttendanceDefaulters();
        else if (ch == 3) printFeeDefaulters();
        else if (ch == 4) { string s; cout << "  Semester: "; cin >> s; printSemesterResult(s); }
        else if (ch == 5) printDepartmentSummary();
        else if (ch == 6) {
            int c; string f; cout << "  1=merit 2=att 3=fee 4=dept: "; cin >> c;
            cout << "  Filename: "; cin >> f; exportReportToFile(c, f);
        }
    }
}

// ---------- LEVEL 1 MAIN MENU ----------------------------------------------
int main() {
    int ch = -1;
    while (ch != 0) {
        cout << "\n==================================\n"
             << "    CAMPUS ANALYTICS ENGINE\n"
             << "==================================\n"
             << "  1) Students\n  2) Courses\n  3) Attendance\n"
             << "  4) Grades\n  5) Fees\n  6) Reports\n  0) Exit\n  > ";
        if (!(cin >> ch)) break;
        if      (ch == 1) studentMenu();
        else if (ch == 2) courseMenu();
        else if (ch == 3) attendanceMenu();
        else if (ch == 4) gradesMenu();
        else if (ch == 5) feeMenu();
        else if (ch == 6) reportsMenu();
    }
    cout << "  Goodbye.\n";
    return 0;
}
