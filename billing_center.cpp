#include "billing_center.h"
#include "storage_engine.h"
#include "learner_registry.h"
#include <iostream>
#include <iomanip>
using namespace std;

static int toInt(const string& s) {
    int v = 0;
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] >= '0' && s[i] <= '9') v = v * 10 + (s[i] - '0');
    return v;
}
static double toDoubleF(const string& s) {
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

bool isValidDate(const string& d) {
    if (d.length() != 10) return false;
    if (d[2] != '-' || d[5] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (d[i] < '0' || d[i] > '9') return false;
    }
    int day = toInt(d.substr(0, 2));
    int mon = toInt(d.substr(3, 2));
    if (mon < 1 || mon > 12) return false;
    if (day < 1 || day > 31) return false;
    return true;
}

static bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// Convert a date to an absolute day-count from year 1.
static long toDayNumber(const string& d) {
    int day = toInt(d.substr(0, 2));
    int mon = toInt(d.substr(3, 2));
    int yr  = toInt(d.substr(6, 4));
    int mlen[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    long days = 0;
    for (int y = 1; y < yr; y++) days += isLeap(y) ? 366 : 365;
    for (int m = 1; m < mon; m++) {
        days += mlen[m - 1];
        if (m == 2 && isLeap(yr)) days += 1;
    }
    days += day;
    return days;
}

int daysBetween(const string& d1, const string& d2) {
    long a = toDayNumber(d1);
    long b = toDayNumber(d2);
    long diff = b - a;
    if (diff < 0) diff = -diff;
    return (int)diff;
}

bool recordPayment(const string& roll, const string& semester,
                   double amount, const string& paidDate) {
    if (!isValidDate(paidDate)) {
        cout << "  [X] Invalid paid date (use DD-MM-YYYY).\n";
        return false;
    }
    vector<string> header = readHeader(FEES_FILE);
    vector<vector<string>> rows = readTXT(FEES_FILE);
    bool done = false;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i][0] == roll && rows[i][1] == semester) {
            double paid = toDoubleF(rows[i][3]) + amount;
            char buf[24]; snprintf(buf, sizeof(buf), "%.0f", paid);
            rows[i][3] = buf;
            rows[i][5] = paidDate;
            done = true;
            break;
        }
    }
    if (done) { writeTXT(FEES_FILE, header, rows); cout << "  [OK] Payment recorded.\n"; }
    else cout << "  [X] Fee record not found.\n";
    return done;
}

double computeLateFine(const string& roll, const string& semester) {
    vector<vector<string>> rows = readTXT(FEES_FILE);
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i][0] == roll && rows[i][1] == semester) {
            string dueDate  = rows[i][4];
            string paidDate = rows[i][5];
            string compareTo = (paidDate == "NONE") ? CURRENT_DATE : paidDate;
            // late only if paid/now is AFTER due date
            if (toDayNumber(compareTo) <= toDayNumber(dueDate)) return 0.0;
            int late  = daysBetween(dueDate, compareTo);
            int weeks = late / 7;                 // complete weeks only
            double due = toDoubleF(rows[i][2]);
            return due * 0.02 * weeks;            // 2% per complete week
        }
    }
    return 0.0;
}

void generateReceipt(const string& roll, const string& semester) {
    vector<string> f = findRow(FEES_FILE, 0, roll);
    // findRow only matches roll; re-scan to also match semester
    vector<vector<string>> rows = readTXT(FEES_FILE);
    bool found = false; vector<string> rec;
    for (int i = 0; i < (int)rows.size(); i++)
        if (rows[i][0] == roll && rows[i][1] == semester) { rec = rows[i]; found = true; break; }
    if (!found) { cout << "  [X] No fee record.\n"; return; }

    double due  = toDoubleF(rec[2]);
    double paid = toDoubleF(rec[3]);
    double fine = computeLateFine(roll, semester);
    double balance = (due + fine) - paid;

    cout << "\n";
    cout << "  " << setfill('=') << setw(38) << "" << setfill(' ') << "\n";
    cout << "  " << left << setw(36) << "FEE RECEIPT" << "\n";
    cout << "  " << setfill('=') << setw(38) << "" << setfill(' ') << "\n";
    cout << "  Roll      : " << rec[0] << "\n";
    cout << "  Semester  : " << rec[1] << "\n";
    cout << "  " << setfill('-') << setw(38) << "" << setfill(' ') << "\n";
    cout << "  " << left << setw(20) << "Tuition due:"  << right << setw(14) << fixed << setprecision(2) << due  << "\n";
    cout << "  " << left << setw(20) << "Late fine:"    << right << setw(14) << fine << "\n";
    cout << "  " << left << setw(20) << "Amount paid:"  << right << setw(14) << paid << "\n";
    cout << "  " << setfill('-') << setw(38) << "" << setfill(' ') << "\n";
    cout << "  " << left << setw(20) << "BALANCE:"      << right << setw(14) << balance << "\n";
    cout << "  " << setfill('=') << setw(38) << "" << setfill(' ') << "\n";
}

vector<vector<string>> getDefaulters() {
    vector<vector<string>> result;
    vector<vector<string>> rows = readTXT(FEES_FILE);
    for (int i = 0; i < (int)rows.size(); i++) {
        double due  = toDoubleF(rows[i][2]);
        double paid = toDoubleF(rows[i][3]);
        double fine = computeLateFine(rows[i][0], rows[i][1]);
        double outstanding = (due + fine) - paid;
        // overdue only if there's a balance AND we're past the due date
        bool pastDue = toDayNumber(CURRENT_DATE) > toDayNumber(rows[i][4]);
        if (outstanding > 0.0 && pastDue) {
            int weeks = daysBetween(rows[i][4], CURRENT_DATE) / 7;
            char ob[24]; snprintf(ob, sizeof(ob), "%.2f", outstanding);
            char wb[16]; snprintf(wb, sizeof(wb), "%d", weeks);
            vector<string> r;
            r.push_back(rows[i][0]); r.push_back(rows[i][1]);
            r.push_back(ob); r.push_back(wb);
            result.push_back(r);
        }
    }
    // BUBBLE SORT by outstanding amount (descending) - column index 2.
    for (int i = 0; i < (int)result.size() - 1; i++)
        for (int j = 0; j < (int)result.size() - 1 - i; j++)
            if (toDoubleF(result[j][2]) < toDoubleF(result[j + 1][2])) {
                vector<string> t = result[j]; result[j] = result[j + 1]; result[j + 1] = t;
            }
    return result;
}
