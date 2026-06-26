# Academic Records Hub

Academic Records Hub is a modular, console-based data management and analytics application developed in **standard C++ (without object-oriented programming or STL algorithms)**. Designed for a fictional university environment, it manages student information, course registrations, attendance records, grades, and fee payments using plain-text storage. All data is loaded from and saved to `.txt` files, with reports displayed in a clean, formatted console interface.

## Features

* **Student Management (M2):** Register students with validated `BSAI-YY-XXX` roll numbers, search by roll number or name, edit existing records, perform soft deletion, and display active students using a manually implemented selection sort.
* **Course Management (M3):** Enroll students while validating seat availability, duplicate enrollments, the 21-credit limit, and prerequisite completion. Supports course withdrawal unless attendance has already been recorded, and calculates each student's total credit load.
* **Attendance (M4):** Record attendance using Present, Absent, or Late statuses, calculate attendance percentages (counting Late as 0.5), identify students below the 75% requirement, restore the previous session through an in-memory undo feature, and generate daily attendance reports.
* **Grading System (M5):** Computes the best three out of five quiz scores, applies weighted grading, assigns letter grades, calculates credit-weighted GPA, generates class statistics (highest, lowest, average, and median), and automatically awards an F grade to students with attendance below 75%.
* **Fee Management (M6):** Record student payments, perform manual `DD-MM-YYYY` date calculations without using `<ctime>`, apply a 2% weekly late penalty, generate formatted payment receipts, and list fee defaulters using a hand-written bubble sort.
* **Reporting (M7):** Produce merit lists, attendance and fee defaulter reports, semester result sheets, departmental summaries, and export any report to a text file through `cout` redirection.
* **Bonus Feature:** Includes a "search-as-you-type" prefix search implemented exclusively with `substr()` and `length()`.

## Project Structure

```text
main.cpp                     Program entry point with a three-level menu
storage_engine.h/.cpp        M1 - Text file storage and manual parsing
learner_registry.h/.cpp      M2 - Student management and validation
subject_manager.h/.cpp       M3 - Course enrollment and prerequisites
attendance.h/.cpp            M4 - Attendance tracking and undo
grades.h/.cpp                M5 - Grade calculation, GPA, and statistics
billing_center.h/.cpp        M6 - Payments, fines, and receipts
reports.h/.cpp               M7 - Report generation and export

students.txt
courses.txt
enrollments.txt
attendance_log.txt
fees.txt
grades.txt
```

> **Note:** Although the original project brief references five data files, both the Course Management (M3) and Grading (M5) modules require a dedicated grades file. Therefore, `grades.txt` has been included to support GPA calculations and prerequisite verification.

## Compilation

```bash
g++ -std=c++11 main.cpp storage_engine.cpp learner_registry.cpp subject_manager.cpp \
    attendance.cpp grades.cpp billing_center.cpp reports.cpp -o campus
```

## Running the Program

```bash
./campus        # Linux/macOS
campus.exe      # Windows (after compiling with -o campus.exe)
```

Navigate through the application using the numeric menu options. Selecting `0` returns to the previous menu or exits the application.

## Example

```text
1) Students 2) Courses 3) Attendance 4) Grades 5) Fees 6) Reports 0) Exit
> 6
> 1      # Displays the merit list ranked by CGPA (highest first)
```

## Project Constraints

The implementation follows all assignment restrictions:

* No use of `<algorithm>`, `<map>`, `<set>`, `<unordered_map>`, or `<ctime>`.
* No use of the `class` keyword or object-oriented programming.
* No hardcoded records; all persistent data is stored in plain `.txt` files.
* All sorting algorithms are manually implemented, including selection sort and bubble sort.
