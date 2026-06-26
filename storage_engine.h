#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>
using namespace std;

// M1 - File Handler: all TXT read/write. Standalone module (no dependencies).

// Splits a single line into fields using a manual character loop.
// Honors quoted fields, e.g.  "Khan, Ali"  is ONE field.
vector<string> splitLine(const string& line);

// Joins a row back into a line; wraps any field containing a comma in quotes.
string joinRow(const vector<string>& row);

// Reads file, SKIPS the header row, returns each data line as vector<string>.
vector<vector<string>> readTXT(const string& filename);

// Reads ONLY the header (first) line as a vector<string>.
vector<string> readHeader(const string& filename);

// Overwrites file: writes the header row, then every data row.
void writeTXT(const string& filename, const vector<string>& header,
              const vector<vector<string>>& rows);

// Appends ONE row to the end of the file without loading the whole file.
void appendTXT(const string& filename, const vector<string>& row);

// Linear search: returns the first row whose field [colIndex] == key,
// or an EMPTY vector if no match is found.
vector<string> findRow(const string& filename, int colIndex, const string& key);

// Returns true if ANY data row has the given value at colIndex.
bool rowExists(const string& filename, int colIndex, const string& value);

#endif
