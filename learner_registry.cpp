#include "learner_registry.h"
#include "storage_engine.h"
#include <iostream>
using namespace std;

bool isValidRoll(const string& roll) {
    // Expected exact form: BSAI-YY-XXX  -> length 11
    if (roll.length() != 11) return false;
    if (roll.substr(0, 4) != "BSAI") return false; // chars 0..3
    if (roll[4] != '-') return false;               // char 4
    if (roll[7] != '-') return false;               // char 7
    // chars 5,6 must be digits (year)
    for (int i = 5; i <= 6; i++)
        if (roll[i] < '0' || roll[i] > '9') return false;
    // chars 8,9,10 must be digits (serial)
    for (int i = 8; i <= 10; i++)
        if (roll[i] < '0' || roll[i] > '9') return false;
    return true;
}

bool nameHasNoDigits(const string& name) {
    for (int i = 0; i < (int)name.length(); i++)
        if (name[i] >= '0' && name[i] <= '9') return false;
    return true;
}

bool addStudent(const string& roll, const string& name,
                const string& dept, double cgpa) {
    if (!isValidRoll(roll)) {
        cout << "  [X] Invalid roll format. Expected BSAI-YY-XXX.\n";
        return false;
    }
    if (rowExists(STUDENTS_FILE, 0, roll)) {
        cout << "  [X] Duplicate roll. Student already exists.\n";
        return false;
    }
    if (!nameHasNoDigits(name)) {
        cout << "  [X] Name must not contain digits.\n";
        return false;
    }
    if (cgpa < 0.0 || cgpa > 4.0) {
        cout << "  [X] CGPA must be between 0.0 and 4.0.\n";
        return false;
    }
    // Convert cgpa to a clean string (2 decimals) manually-ish via stream.
    char buf[16];
    snprintf(buf, sizeof(buf), "%.2f", cgpa);

    vector<string> row;
    row.push_back(roll);
    row.push_back(name);
    row.push_back(dept);
    row.push_back(string(buf));
    row.push_back("active");
    appendTXT(STUDENTS_FILE, row);
    cout << "  [OK] Student added.\n";
    return true;
}

vector<string> searchByRoll(const string& roll) {
    return findRow(STUDENTS_FILE, 0, roll);
}

vector<vector<string>> searchByName(const string& sub) {
    vector<vector<string>> result;
    vector<vector<string>> all = readTXT(STUDENTS_FILE);
    for (int i = 0; i < (int)all.size(); i++) {
        string name = all[i][1];
        // substring search: try every start position
        bool found = false;
        for (int s = 0; s + (int)sub.length() <= (int)name.length(); s++) {
            if (name.substr(s, sub.length()) == sub) { found = true; break; }
        }
        if (found) result.push_back(all[i]);
    }
    return result;
}

bool updateStudent(const string& roll, int fieldIndex, const string& newValue) {
    if (fieldIndex == 0) {
        cout << "  [X] Roll number cannot be changed.\n";
        return false;
    }
    vector<string> header = readHeader(STUDENTS_FILE);
    vector<vector<string>> rows = readTXT(STUDENTS_FILE);
    bool done = false;
    for (int i = 0; i < (int)rows.size(); i++) {
        if (rows[i][0] == roll) {
            rows[i][fieldIndex] = newValue;
            done = true;
            break;
        }
    }
    if (done) writeTXT(STUDENTS_FILE, header, rows);
    else cout << "  [X] Student not found.\n";
    return done;
}

bool softDelete(const string& roll) {
    // status is column index 4
    return updateStudent(roll, 4, "inactive");
}

vector<vector<string>> listActiveStudents() {
    vector<vector<string>> active;
    vector<vector<string>> all = readTXT(STUDENTS_FILE);
    for (int i = 0; i < (int)all.size(); i++)
        if (all[i][4] == "active") active.push_back(all[i]);

    // SELECTION SORT by roll number (column 0), ascending.
    for (int i = 0; i < (int)active.size() - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < (int)active.size(); j++) {
            if (active[j][0] < active[minIdx][0]) minIdx = j;
        }
        if (minIdx != i) {
            vector<string> tmp = active[i];
            active[i] = active[minIdx];
            active[minIdx] = tmp;
        }
    }
    return active;
}
