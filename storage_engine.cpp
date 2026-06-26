#include "storage_engine.h"
#include <fstream>
#include <iostream>
using namespace std;

// --- Manual splitter: walk the line one character at a time ---------------
vector<string> splitLine(const string& line) {
    vector<string> fields;
    string current = "";
    bool inQuotes = false;

    for (int i = 0; i < (int)line.length(); i++) {
        char c = line[i];
        if (c == '"') {
            // A quote toggles "are we inside a quoted field?"
            inQuotes = !inQuotes;
        } else if (c == ',' && !inQuotes) {
            // A comma OUTSIDE quotes ends the current field.
            fields.push_back(current);
            current = "";
        } else if (c == '\r') {
            // ignore stray carriage returns (Windows line endings)
        } else {
            current += c;
        }
    }
    fields.push_back(current); // push the last field
    return fields;
}

// --- Join a row, quoting any field that itself contains a comma -----------
string joinRow(const vector<string>& row) {
    string line = "";
    for (int i = 0; i < (int)row.size(); i++) {
        string field = row[i];
        bool hasComma = false;
        for (int j = 0; j < (int)field.length(); j++)
            if (field[j] == ',') hasComma = true;

        if (hasComma) line += "\"" + field + "\"";
        else          line += field;

        if (i < (int)row.size() - 1) line += ",";
    }
    return line;
}

vector<vector<string>> readTXT(const string& filename) {
    vector<vector<string>> rows;
    ifstream fin(filename.c_str());
    if (!fin.is_open()) return rows; // empty if file missing

    string line;
    bool first = true;
    while (getline(fin, line)) {     // getline reads a whole LINE (not split)
        if (first) { first = false; continue; } // skip header
        if (line.length() == 0) continue;        // skip blank lines
        rows.push_back(splitLine(line));         // manual char-loop split
    }
    fin.close();
    return rows;
}

vector<string> readHeader(const string& filename) {
    vector<string> header;
    ifstream fin(filename.c_str());
    if (!fin.is_open()) return header;
    string line;
    if (getline(fin, line)) header = splitLine(line);
    fin.close();
    return header;
}

void writeTXT(const string& filename, const vector<string>& header,
              const vector<vector<string>>& rows) {
    ofstream fout(filename.c_str()); // truncates/overwrites
    fout << joinRow(header) << "\n";
    for (int i = 0; i < (int)rows.size(); i++)
        fout << joinRow(rows[i]) << "\n";
    fout.close();
}

void appendTXT(const string& filename, const vector<string>& row) {
    ofstream fout(filename.c_str(), ios::app); // append mode
    fout << joinRow(row) << "\n";
    fout.close();
}

vector<string> findRow(const string& filename, int colIndex, const string& key) {
    vector<vector<string>> rows = readTXT(filename);
    for (int i = 0; i < (int)rows.size(); i++) {
        if (colIndex < (int)rows[i].size() && rows[i][colIndex] == key)
            return rows[i];           // first match
    }
    return vector<string>();          // empty = not found
}

bool rowExists(const string& filename, int colIndex, const string& value) {
    vector<vector<string>> rows = readTXT(filename);
    for (int i = 0; i < (int)rows.size(); i++)
        if (colIndex < (int)rows[i].size() && rows[i][colIndex] == value)
            return true;
    return false;
}
