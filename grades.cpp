#include "grades.h"
#include "storage_engine.h"
#include "learner_registry.h"
#include "attendance.h"
#include <iostream>
#include <iomanip>
using namespace std;

double bestThreeOfFive(double q[], int n) {
    if (n <= 0) return 0.0;
    if (n <= 3) {                      // not enough to drop any -> average all
        double s = 0.0;
        for (int i = 0; i < n; i++) s += q[i];
        return s / n;
    }
    // Find indices of the two LOWEST values by scanning (no sort()).
    int low1 = 0;
    for (int i = 1; i < n; i++) if (q[i] < q[low1]) low1 = i;
    int low2 = -1;
    for (int i = 0; i < n; i++) {
        if (i == low1) continue;
        if (low2 == -1 || q[i] < q[low2]) low2 = i;
    }
    double sum = 0.0; int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (i == low1 || i == low2) continue;
        sum += q[i]; cnt++;
    }
    return cnt == 0 ? 0.0 : sum / cnt;
}

double computeWeightedTotal(double quiz, double asgn, double mid, double finalM) {
    return quiz * 0.10 + asgn * 0.10 + mid * 0.30 + finalM * 0.50;
}

string getLetterGrade(double total) {
    if (total >= 85) return "A";
    if (total >= 80) return "B+";
    if (total >= 70) return "B";
    if (total >= 65) return "C+";
    if (total >= 60) return "C";
    if (total >= 50) return "D";
    return "F";
}

double gradeToPoints(const string& grade) {
    if (grade == "A")  return 4.0;
    if (grade == "B+") return 3.5;
    if (grade == "B")  return 3.0;
    if (grade == "C+") return 2.5;
    if (grade == "C")  return 2.0;
    if (grade == "D")  return 1.0;
    return 0.0; // F
}

// helper: parse a numeric string (handles a decimal point) to double
static double toDouble(const string& s) {
    double whole = 0.0, frac = 0.0, div = 1.0;
    bool afterDot = false, neg = false;
    for (int i = 0; i < (int)s.length(); i++) {
        char c = s[i];
        if (c == '-') { neg = true; continue; }
        if (c == '.') { afterDot = true; continue; }
        if (c < '0' || c > '9') continue;
        if (!afterDot) whole = whole * 10 + (c - '0');
        else { div *= 10.0; frac += (c - '0') / div; }
    }
    double v = whole + frac;
    return neg ? -v : v;
}

double computeGPA(const string& roll, const string& semester) {
    vector<vector<string>> g   = readTXT(GRADES_FILE);
    vector<vector<string>> crs = readTXT("courses.txt");
    double totalPoints = 0.0, totalCredits = 0.0;
    for (int i = 0; i < (int)g.size(); i++) {
        if (g[i][0] == roll && g[i][2] == semester) {
            double pts = gradeToPoints(g[i][8]);
            // find credits of this course
            double cr = 0.0;
            for (int j = 0; j < (int)crs.size(); j++)
                if (crs[j][0] == g[i][1]) { cr = toDouble(crs[j][2]); break; }
            totalPoints  += pts * cr;
            totalCredits += cr;
        }
    }
    if (totalCredits == 0.0) return 0.0;
    return totalPoints / totalCredits;
}

Stats computeClassStats(const string& code) {
    Stats st; st.highest = 0; st.lowest = 0; st.mean = 0; st.median = 0;
    vector<double> marks;
    vector<vector<string>> g = readTXT(GRADES_FILE);
    for (int i = 0; i < (int)g.size(); i++)
        if (g[i][1] == code) marks.push_back(toDouble(g[i][7]));
    int n = (int)marks.size();
    if (n == 0) return st;

    st.highest = marks[0]; st.lowest = marks[0];
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        if (marks[i] > st.highest) st.highest = marks[i];
        if (marks[i] < st.lowest)  st.lowest  = marks[i];
        sum += marks[i];
    }
    st.mean = sum / n;

    // median needs sorted order -> manual bubble sort on a copy
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (marks[j] > marks[j + 1]) {
                double t = marks[j]; marks[j] = marks[j + 1]; marks[j + 1] = t;
            }
    if (n % 2 == 1) st.median = marks[n / 2];
    else            st.median = (marks[n / 2 - 1] + marks[n / 2]) / 2.0;
    return st;
}

string applyAttendancePenalty(const string& roll, const string& code,
                              const string& grade) {
    if (getAttendancePct(roll, code) < 75.0) return "F";
    return grade;
}

void enterMarks(const string& roll, const string& code, const string& semester) {
    double q[5]; int nq;
    cout << "  How many quizzes (1-5)? "; cin >> nq;
    if (nq < 1) nq = 1;
    if (nq > 5) nq = 5;
    for (int i = 0; i < nq; i++) {
        cout << "  Quiz " << (i + 1) << " (0-100): "; cin >> q[i];
        if (q[i] < 0)   q[i] = 0;
        if (q[i] > 100) q[i] = 100;
    }
    double asgn, mid, finalM;
    cout << "  Assignment avg (0-100): "; cin >> asgn;
    cout << "  Mid (out of 40): ";        cin >> mid;
    cout << "  Final (out of 60): ";      cin >> finalM;

    // normalise mid/final to a 0-100 scale before weighting
    double quizAvg = bestThreeOfFive(q, nq);
    double midPct   = mid    / 40.0 * 100.0;
    double finalPct = finalM / 60.0 * 100.0;
    double total = computeWeightedTotal(quizAvg, asgn, midPct, finalPct);
    string grade = getLetterGrade(total);
    grade = applyAttendancePenalty(roll, code, grade);

    char buf[16]; snprintf(buf, sizeof(buf), "%.2f", total);
    vector<string> row;
    row.push_back(roll); row.push_back(code); row.push_back(semester);
    char qb[16]; snprintf(qb, sizeof(qb), "%.1f", quizAvg);
    char ab[16]; snprintf(ab, sizeof(ab), "%.1f", asgn);
    char mb[16]; snprintf(mb, sizeof(mb), "%.1f", mid);
    char fb[16]; snprintf(fb, sizeof(fb), "%.1f", finalM);
    row.push_back(qb); row.push_back(ab); row.push_back(mb); row.push_back(fb);
    row.push_back(buf); row.push_back(grade);
    appendTXT(GRADES_FILE, row);
    cout << "  [OK] Total " << buf << " -> grade " << grade << "\n";
}
