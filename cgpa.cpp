#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string RECORDS_FILE = "cgpa_records.txt";

// Structure to hold details for a single course
struct Course {
    string name;
    char letterGrade;
    int gradePoint;
    int credits;
    int totalSubjectPoints; // gradePoint * credits
};

// Structure to hold all courses and totals for one semester
struct Semester {
    int semesterNumber;
    vector<Course> courses;
    int totalCredits;
    int totalGradePoints;
    double gpa;
};

// Remove leading and trailing whitespace from a string
string trim(const string &value) {
    size_t start = value.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

// Check whether the entered character is a valid grade (A, B, C, D, F)
bool isValidGrade(char grade) {
    char upper = static_cast<char>(toupper(static_cast<unsigned char>(grade)));
    return upper == 'A' || upper == 'B' || upper == 'C' || upper == 'D' || upper == 'F';
}

// Convert a valid letter grade to uppercase
char normalizeGrade(char grade) {
    return static_cast<char>(toupper(static_cast<unsigned char>(grade)));
}

// Convert a letter grade (A, B, C, D, F) into a grade point (10, 8, 6, 4, 0)
int getGradePoint(char grade) {
    char upper = normalizeGrade(grade);
    if (upper == 'A') return 10;
    if (upper == 'B') return 8;
    if (upper == 'C') return 6;
    if (upper == 'D') return 4;
    return 0;
}

// Safely read an integer within [minValue, maxValue]; returns false only on EOF
bool readIntInRange(const string &prompt, int minValue, int maxValue, int &result) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }

        string trimmed = trim(line);
        if (trimmed.empty()) {
            cout << "Input cannot be empty. Please enter a whole number.\n";
            continue;
        }

        bool validFormat = true;
        size_t startIndex = 0;
        if (trimmed[0] == '-' || trimmed[0] == '+') {
            if (trimmed.size() == 1) {
                validFormat = false;
            }
            startIndex = 1;
        }
        for (size_t i = startIndex; i < trimmed.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(trimmed[i]))) {
                validFormat = false;
                break;
            }
        }

        if (!validFormat) {
            cout << "Invalid numeric input. Please enter a whole number.\n";
            continue;
        }

        try {
            int parsed = stoi(trimmed);
            if (parsed < minValue || parsed > maxValue) {
                cout << "Please enter a value between " << minValue << " and " << maxValue << ".\n";
                continue;
            }
            result = parsed;
            return true;
        } catch (...) {
            cout << "Number is out of range. Please try again.\n";
        }
    }
}

// Safely read a non-empty text line; returns false only on EOF
bool readNonEmptyLine(const string &prompt, string &result) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        string trimmed = trim(line);
        if (trimmed.empty()) {
            cout << "Input cannot be empty. Please try again.\n";
            continue;
        }
        result = trimmed;
        return true;
    }
}

// Safely read a single valid letter grade (A/B/C/D/F); returns false only on EOF
bool readValidGrade(const string &prompt, char &gradeOut) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        string trimmed = trim(line);
        if (trimmed.size() == 1 && isValidGrade(trimmed[0])) {
            gradeOut = normalizeGrade(trimmed[0]);
            return true;
        }
        cout << "Invalid grade. Please enter A, B, C, D, or F.\n";
    }
}

// Calculate total credits, total grade points, and GPA for a single semester
void calculateSemesterStats(Semester &sem) {
    sem.totalCredits = 0;
    sem.totalGradePoints = 0;

    for (Course &course : sem.courses) {
        course.letterGrade = normalizeGrade(course.letterGrade);
        course.gradePoint = getGradePoint(course.letterGrade);
        course.totalSubjectPoints = course.gradePoint * course.credits;

        sem.totalCredits += course.credits;
        sem.totalGradePoints += course.totalSubjectPoints;
    }

    if (sem.totalCredits > 0) {
        sem.gpa = static_cast<double>(sem.totalGradePoints) / sem.totalCredits;
    } else {
        sem.gpa = 0.0;
    }
}

// Calculate cumulative CGPA across all saved semesters
double calculateCumulativeCGPA(const vector<Semester> &semesters, int &allCredits, int &allGradePoints) {
    allCredits = 0;
    allGradePoints = 0;

    for (const Semester &sem : semesters) {
        allCredits += sem.totalCredits;
        allGradePoints += sem.totalGradePoints;
    }

    if (allCredits > 0) {
        return static_cast<double>(allGradePoints) / allCredits;
    }
    return 0.0;
}

// Save all semester records to a local text file
bool saveSemestersToFile(const string &filename, const vector<Semester> &semesters) {
    ofstream output(filename);
    if (!output.is_open()) {
        return false;
    }

    for (const Semester &sem : semesters) {
        output << "SEMESTER " << sem.semesterNumber << " " << sem.courses.size() << "\n";
        for (const Course &course : sem.courses) {
            output << course.name << "\n";
            output << course.letterGrade << " " << course.credits << "\n";
        }
    }
    return true;
}

// Load saved semester records from the local text file
vector<Semester> loadSemestersFromFile(const string &filename) {
    vector<Semester> semesters;
    ifstream input(filename);
    if (!input.is_open()) {
        return semesters;
    }

    string headerLine;
    while (getline(input, headerLine)) {
        headerLine = trim(headerLine);
        if (headerLine.empty()) {
            continue;
        }

        istringstream headerStream(headerLine);
        string tag;
        int semNumber = 0;
        int courseCount = 0;
        if (!(headerStream >> tag >> semNumber >> courseCount) || tag != "SEMESTER" || semNumber <= 0 || courseCount <= 0) {
            break;
        }

        Semester sem;
        sem.semesterNumber = semNumber;

        for (int i = 0; i < courseCount; i++) {
            string courseName;
            string metaLine;
            if (!getline(input, courseName) || !getline(input, metaLine)) {
                return semesters;
            }

            istringstream metaStream(metaLine);
            char gradeChar = 'F';
            int credits = 0;
            if (!(metaStream >> gradeChar >> credits) || !isValidGrade(gradeChar) || credits <= 0) {
                continue;
            }

            Course c;
            c.name = trim(courseName);
            c.letterGrade = normalizeGrade(gradeChar);
            c.credits = credits;
            sem.courses.push_back(c);
        }

        if (!sem.courses.empty()) {
            calculateSemesterStats(sem);
            semesters.push_back(sem);
        }
    }

    return semesters;
}

// Find index of a semester by number, or -1 if not found
int findSemesterIndex(const vector<Semester> &semesters, int semesterNumber) {
    for (size_t i = 0; i < semesters.size(); i++) {
        if (semesters[i].semesterNumber == semesterNumber) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Print formatted results table for a single semester
void displaySemesterDetails(const Semester &sem) {
    cout << "\n============================================================\n";
    cout << "                    SEMESTER " << sem.semesterNumber << " RESULTS\n";
    cout << "============================================================\n";
    cout << left << setw(22) << "Course Name"
         << setw(10) << "Grade"
         << setw(10) << "Credits"
         << setw(15) << "Grade Points" << "\n";
    cout << "------------------------------------------------------------\n";

    for (const Course &course : sem.courses) {
        cout << left << setw(22) << course.name
             << setw(10) << course.letterGrade
             << setw(10) << course.credits
             << setw(15) << course.totalSubjectPoints << "\n";
    }

    cout << "------------------------------------------------------------\n";
    cout << "Semester " << sem.semesterNumber << " Total Credits: " << sem.totalCredits << "\n";
    cout << "Semester " << sem.semesterNumber << " GPA: " << fixed << setprecision(2) << sem.gpa << "\n";
    cout << "============================================================\n";
}

// Print overall cumulative CGPA summary across all saved semesters
void displayCumulativeSummary(const vector<Semester> &semesters) {
    int allCredits = 0;
    int allGradePoints = 0;
    double cgpa = calculateCumulativeCGPA(semesters, allCredits, allGradePoints);

    cout << "\n============================================================\n";
    cout << "                 CUMULATIVE ACADEMIC SUMMARY                \n";
    cout << "============================================================\n";
    cout << "Saved Semesters      : " << semesters.size() << "\n";
    cout << "Total Credits Earned : " << allCredits << "\n";
    cout << "Total Grade Points   : " << allGradePoints << "\n";
    cout << "Cumulative CGPA      : " << fixed << setprecision(2) << cgpa << "\n";
    cout << "============================================================\n";
}

// Add a new semester (or replace an existing one) and save to file
bool addSemesterWorkflow(vector<Semester> &semesters) {
    int semNumber = 0;
    if (!readIntInRange("\nEnter Semester Number (1-12): ", 1, 12, semNumber)) {
        return false;
    }

    int existingIndex = findSemesterIndex(semesters, semNumber);
    if (existingIndex != -1) {
        cout << "Semester " << semNumber << " already exists. Replace it? (y/n): ";
        string answer;
        if (!getline(cin, answer)) {
            return false;
        }
        answer = trim(answer);
        if (answer.empty() || (answer[0] != 'y' && answer[0] != 'Y')) {
            cout << "Kept existing Semester " << semNumber << " record.\n";
            return true;
        }
    }

    int numCourses = 0;
    if (!readIntInRange("Enter the number of courses (1-20): ", 1, 20, numCourses)) {
        return false;
    }

    Semester sem;
    sem.semesterNumber = semNumber;
    sem.courses.resize(numCourses);

    cout << "\n--- Enter Course Details for Semester " << semNumber << " ---\n";
    cout << "Grading System: A=10, B=8, C=6, D=4, F=0\n\n";

    for (int i = 0; i < numCourses; i++) {
        cout << "Course " << (i + 1) << ":\n";
        if (!readNonEmptyLine("  Course Name: ", sem.courses[i].name)) {
            return false;
        }
        if (!readValidGrade("  Grade Obtained (A/B/C/D/F): ", sem.courses[i].letterGrade)) {
            return false;
        }
        if (!readIntInRange("  Credit Hours (positive integer): ", 1, 50, sem.courses[i].credits)) {
            return false;
        }
        cout << "----------------------------\n";
    }

    calculateSemesterStats(sem);

    if (existingIndex != -1) {
        semesters[existingIndex] = sem;
    } else {
        // Keep semesters sorted by semesterNumber
        size_t insertPos = 0;
        while (insertPos < semesters.size() && semesters[insertPos].semesterNumber < sem.semesterNumber) {
            insertPos++;
        }
        semesters.insert(semesters.begin() + static_cast<long>(insertPos), sem);
    }

    if (saveSemestersToFile(RECORDS_FILE, semesters)) {
        cout << "\n[Saved] Semester " << sem.semesterNumber << " stored in " << RECORDS_FILE << ".\n";
    } else {
        cout << "\n[Warning] Could not write records to " << RECORDS_FILE << ".\n";
    }

    displaySemesterDetails(sem);
    displayCumulativeSummary(semesters);
    return true;
}

int main() {
    vector<Semester> semesters = loadSemestersFromFile(RECORDS_FILE);

    cout << "=====================================\n";
    cout << "    Multi-Semester CGPA Calculator   \n";
    cout << "=====================================\n";

    if (!semesters.empty()) {
        cout << "Loaded " << semesters.size() << " saved semester(s) from " << RECORDS_FILE << ".\n";
    }

    while (true) {
        cout << "\n--- Menu ---\n";
        cout << "1. Enter courses for a semester\n";
        cout << "2. View saved semesters and cumulative CGPA\n";
        cout << "3. Clear all saved records\n";
        cout << "4. Exit\n";

        int choice = 0;
        if (!readIntInRange("Choose an option (1-4): ", 1, 4, choice)) {
            break;
        }

        if (choice == 1) {
            if (!addSemesterWorkflow(semesters)) {
                break;
            }
        } else if (choice == 2) {
            if (semesters.empty()) {
                cout << "\nNo saved semester records found yet.\n";
            } else {
                for (const Semester &sem : semesters) {
                    displaySemesterDetails(sem);
                }
                displayCumulativeSummary(semesters);
            }
        } else if (choice == 3) {
            semesters.clear();
            ofstream clearFile(RECORDS_FILE, ios::trunc);
            cout << "\nAll saved semester records cleared.\n";
        } else if (choice == 4) {
            cout << "Goodbye!\n";
            break;
        }
    }

    return 0;
}
