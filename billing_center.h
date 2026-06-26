#ifndef FEE_TRACKER_H
#define FEE_TRACKER_H

#include <string>
#include <vector>
using namespace std;

// M6 - Fee Tracker. Depends on: storage_engine, learner_registry.
// fees.txt: 0 roll,1 semester,2 amount_due,3 amount_paid,4 due_date,5 paid_date
const string FEES_FILE = "fees.txt";

// A fixed "today" so we can detect overdue fees WITHOUT <ctime>.
const string CURRENT_DATE = "01-07-2026"; // DD-MM-YYYY

bool isValidDate(const string& d);                 // DD-MM-YYYY string checks
int  daysBetween(const string& d1, const string& d2); // manual, no ctime

bool   recordPayment(const string& roll, const string& semester,
                     double amount, const string& paidDate);
double computeLateFine(const string& roll, const string& semester); // 2%/week
void   generateReceipt(const string& roll, const string& semester);

// Students with balance > 0 past the due date, sorted by outstanding (bubble).
// Each returned row: {roll, semester, outstanding, weeksOverdue}.
vector<vector<string>> getDefaulters();

#endif
