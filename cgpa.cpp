#include <arpa/inet.h>
#include <cctype>
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

using namespace std;

const string RECORDS_FILE = "cgpa_records.txt";
const int SERVER_PORT = 8082;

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

string toLowerCopy(const string &value) {
    string result = value;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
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

void runConsoleMode() {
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
}

// --- Lightweight HTTP Server Mode for the HTML/JS Frontend ---

string escapeJson(const string &value) {
    string escaped;
    escaped.reserve(value.size());
    for (char ch : value) {
        if (ch == '"') escaped += "\\\"";
        else if (ch == '\\') escaped += "\\\\";
        else if (ch == '\n') escaped += "\\n";
        else if (ch == '\r') escaped += "\\r";
        else if (ch == '\t') escaped += "\\t";
        else escaped.push_back(ch);
    }
    return escaped;
}

// Find a JSON key outside quoted strings and return the index of the value after ':'
bool findJsonKeyValueStart(const string &json, const string &key, size_t &valueStart) {
    string target = "\"" + key + "\"";
    bool inString = false;
    bool escaped = false;

    for (size_t i = 0; i < json.size(); i++) {
        char ch = json[i];
        if (inString) {
            if (escaped) {
                escaped = false;
            } else if (ch == '\\') {
                escaped = true;
            } else if (ch == '"') {
                inString = false;
            }
            continue;
        }

        if (ch == '"') {
            if (json.compare(i, target.size(), target) == 0) {
                size_t pos = i + target.size();
                while (pos < json.size() && isspace(static_cast<unsigned char>(json[pos]))) {
                    pos++;
                }
                if (pos < json.size() && json[pos] == ':') {
                    pos++;
                    while (pos < json.size() && isspace(static_cast<unsigned char>(json[pos]))) {
                        pos++;
                    }
                    valueStart = pos;
                    return true;
                }
            }

            // Skip past this string literal
            inString = true;
        }
    }
    return false;
}

bool extractJsonStringField(const string &obj, const string &key, string &outValue) {
    size_t pos = 0;
    if (!findJsonKeyValueStart(obj, key, pos)) {
        return false;
    }
    if (pos >= obj.size() || obj[pos] != '"') {
        return false;
    }

    pos++;
    outValue.clear();
    while (pos < obj.size()) {
        char ch = obj[pos];
        if (ch == '\\' && pos + 1 < obj.size()) {
            char next = obj[pos + 1];
            if (next == '"' || next == '\\' || next == '/') outValue.push_back(next);
            else if (next == 'n') outValue.push_back('\n');
            else if (next == 'r') outValue.push_back('\r');
            else if (next == 't') outValue.push_back('\t');
            else outValue.push_back(next);
            pos += 2;
        } else if (ch == '"') {
            return true;
        } else {
            outValue.push_back(ch);
            pos++;
        }
    }
    return false;
}

bool extractJsonIntField(const string &obj, const string &key, int &outValue) {
    size_t pos = 0;
    if (!findJsonKeyValueStart(obj, key, pos) || pos >= obj.size()) {
        return false;
    }

    size_t end = pos;
    if (obj[end] == '-' || obj[end] == '+') {
        end++;
    }
    size_t digitStart = end;
    while (end < obj.size() && isdigit(static_cast<unsigned char>(obj[end]))) {
        end++;
    }

    if (end == digitStart) {
        return false;
    }

    // Reject floating-point numbers like 3.5 or trailing non-delimiter characters
    if (end < obj.size() && (obj[end] == '.' || obj[end] == 'e' || obj[end] == 'E')) {
        return false;
    }
    if (end < obj.size() && !isspace(static_cast<unsigned char>(obj[end])) && obj[end] != ',' && obj[end] != '}') {
        return false;
    }

    try {
        outValue = stoi(obj.substr(pos, end - pos));
        return true;
    } catch (...) {
        return false;
    }
}

// Parse {"courses": [{"name": "...", "grade": "A", "credits": 3}, ...]}
bool parseCoursesFromJson(const string &body, vector<Course> &courses, string &errorMessage) {
    courses.clear();
    size_t arrayStart = 0;
    if (!findJsonKeyValueStart(body, "courses", arrayStart) || arrayStart >= body.size() || body[arrayStart] != '[') {
        errorMessage = "Invalid request format: missing 'courses' array.";
        return false;
    }

    // Find matching closing ']' for the courses array
    size_t arrayEnd = string::npos;
    int depth = 0;
    bool inString = false;
    bool escaped = false;
    for (size_t i = arrayStart; i < body.size(); i++) {
        char ch = body[i];
        if (inString) {
            if (escaped) escaped = false;
            else if (ch == '\\') escaped = true;
            else if (ch == '"') inString = false;
            continue;
        }
        if (ch == '"') {
            inString = true;
        } else if (ch == '[') {
            depth++;
        } else if (ch == ']') {
            depth--;
            if (depth == 0) {
                arrayEnd = i;
                break;
            }
        }
    }

    if (arrayEnd == string::npos) {
        errorMessage = "Malformed JSON: unclosed 'courses' array.";
        return false;
    }

    // Extract each {...} object inside the array
    vector<string> courseObjects;
    size_t pos = arrayStart + 1;
    while (pos < arrayEnd) {
        while (pos < arrayEnd && (isspace(static_cast<unsigned char>(body[pos])) || body[pos] == ',')) {
            pos++;
        }
        if (pos >= arrayEnd) {
            break;
        }
        if (body[pos] != '{') {
            errorMessage = "Malformed JSON: each course must be an object.";
            return false;
        }

        size_t objStart = pos;
        int objDepth = 0;
        bool objFound = false;
        inString = false;
        escaped = false;
        for (; pos < arrayEnd; pos++) {
            char ch = body[pos];
            if (inString) {
                if (escaped) escaped = false;
                else if (ch == '\\') escaped = true;
                else if (ch == '"') inString = false;
                continue;
            }
            if (ch == '"') {
                inString = true;
            } else if (ch == '{') {
                objDepth++;
            } else if (ch == '}') {
                objDepth--;
                if (objDepth == 0) {
                    courseObjects.push_back(body.substr(objStart, pos - objStart + 1));
                    pos++;
                    objFound = true;
                    break;
                }
            }
        }

        if (!objFound) {
            errorMessage = "Malformed JSON: unclosed course object.";
            return false;
        }
    }

    if (courseObjects.empty()) {
        errorMessage = "Please add at least one course.";
        return false;
    }

    if (courseObjects.size() > 50) {
        errorMessage = "Too many courses in one request (maximum 50).";
        return false;
    }

    for (size_t i = 0; i < courseObjects.size(); i++) {
        const string &obj = courseObjects[i];
        int courseNum = static_cast<int>(i) + 1;

        string rawName;
        if (!extractJsonStringField(obj, "name", rawName)) {
            errorMessage = "Course " + to_string(courseNum) + " name is missing or invalid.";
            return false;
        }
        string cleanName = trim(rawName);
        if (cleanName.empty()) {
            errorMessage = "Course " + to_string(courseNum) + " name cannot be empty.";
            return false;
        }

        string rawGrade;
        if (!extractJsonStringField(obj, "grade", rawGrade)) {
            errorMessage = "Grade for '" + cleanName + "' is missing or invalid.";
            return false;
        }
        string cleanGrade = trim(rawGrade);
        if (cleanGrade.size() != 1 || !isValidGrade(cleanGrade[0])) {
            errorMessage = "Invalid grade '" + cleanGrade + "' for '" + cleanName + "'. Allowed grades: A, B, C, D, F.";
            return false;
        }

        int credits = 0;
        if (!extractJsonIntField(obj, "credits", credits)) {
            errorMessage = "Invalid credits for '" + cleanName + "'. Credits must be a whole number.";
            return false;
        }
        if (credits <= 0 || credits > 50) {
            errorMessage = "Invalid credits (" + to_string(credits) + ") for '" + cleanName + "'. Credits must be between 1 and 50.";
            return false;
        }

        Course c;
        c.name = cleanName;
        c.letterGrade = normalizeGrade(cleanGrade[0]);
        c.credits = credits;
        courses.push_back(c);
    }

    return true;
}

string coursesToJson(const vector<Course> &courses) {
    ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < courses.size(); i++) {
        if (i > 0) oss << ",";
        oss << "{"
            << "\"name\":\"" << escapeJson(courses[i].name) << "\","
            << "\"grade\":\"" << courses[i].letterGrade << "\","
            << "\"credits\":" << courses[i].credits << ","
            << "\"gradePoint\":" << courses[i].gradePoint << ","
            << "\"gradePoints\":" << courses[i].totalSubjectPoints
            << "}";
    }
    oss << "]";
    return oss.str();
}

string buildSavedSemestersJson(const vector<Semester> &semesters) {
    int allCredits = 0;
    int allGradePoints = 0;
    double cgpa = calculateCumulativeCGPA(semesters, allCredits, allGradePoints);

    ostringstream oss;
    oss << fixed << setprecision(2);
    oss << "{"
        << "\"success\":true,"
        << "\"savedSemestersCount\":" << semesters.size() << ","
        << "\"totalCredits\":" << allCredits << ","
        << "\"totalGradePoints\":" << allGradePoints << ","
        << "\"cumulativeCGPA\":" << cgpa << ","
        << "\"semesters\":[";

    for (size_t i = 0; i < semesters.size(); i++) {
        if (i > 0) oss << ",";
        oss << "{"
            << "\"semesterNumber\":" << semesters[i].semesterNumber << ","
            << "\"totalCredits\":" << semesters[i].totalCredits << ","
            << "\"totalGradePoints\":" << semesters[i].totalGradePoints << ","
            << "\"gpa\":" << semesters[i].gpa << ","
            << "\"courses\":" << coursesToJson(semesters[i].courses)
            << "}";
    }

    oss << "]}";
    return oss.str();
}

string buildHttpResponse(int statusCode, const string &statusText, const string &body) {
    ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
    response << "Content-Type: application/json\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Access-Control-Allow-Origin: *\r\n";
    response << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
    response << "Access-Control-Allow-Headers: Content-Type\r\n";
    response << "Connection: close\r\n\r\n";
    response << body;
    return response.str();
}

int extractContentLength(const string &headerSection) {
    istringstream stream(headerSection);
    string line;
    while (getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        size_t colon = line.find(':');
        if (colon != string::npos && toLowerCopy(trim(line.substr(0, colon))) == "content-length") {
            try {
                return stoi(trim(line.substr(colon + 1)));
            } catch (...) {
                return 0;
            }
        }
    }
    return 0;
}

string handleHttpRequest(const string &rawRequest) {
    size_t headerEnd = rawRequest.find("\r\n\r\n");
    string headerSection = rawRequest.substr(0, headerEnd == string::npos ? rawRequest.size() : headerEnd);
    string body = (headerEnd == string::npos) ? "" : rawRequest.substr(headerEnd + 4);

    istringstream headerStream(headerSection);
    string requestLine;
    getline(headerStream, requestLine);
    istringstream reqLineStream(requestLine);
    string method;
    string path;
    reqLineStream >> method >> path;

    cout << "Received request: " << method << " " << path << endl;

    if (method == "OPTIONS") {
        return buildHttpResponse(200, "OK", "{\"success\":true,\"message\":\"Preflight OK\"}");
    }

    if (method == "GET" && path == "/") {
        return buildHttpResponse(200, "OK", "{\"success\":true,\"message\":\"CGPA Calculator C++ backend is running.\"}");
    }

    if (method == "GET" && (path == "/semesters" || path == "/cgpa")) {
        vector<Semester> savedSemesters = loadSemestersFromFile(RECORDS_FILE);
        return buildHttpResponse(200, "OK", buildSavedSemestersJson(savedSemesters));
    }

    if (method == "POST" && path == "/calculate") {
        vector<Course> courses;
        string errorMessage;
        if (!parseCoursesFromJson(body, courses, errorMessage)) {
            return buildHttpResponse(400, "Bad Request",
                                     "{\"success\":false,\"message\":\"" + escapeJson(errorMessage) + "\"}");
        }

        Semester currentSem;
        currentSem.semesterNumber = 0;
        currentSem.courses = courses;
        calculateSemesterStats(currentSem);

        // Also read any existing saved semesters so cumulative CGPA can be reported without altering cgpa_records.txt
        vector<Semester> savedSemesters = loadSemestersFromFile(RECORDS_FILE);
        int savedCredits = 0;
        int savedPoints = 0;
        double savedCgpa = calculateCumulativeCGPA(savedSemesters, savedCredits, savedPoints);

        ostringstream okJson;
        okJson << fixed << setprecision(2);
        okJson << "{"
               << "\"success\":true,"
               << "\"courses\":" << coursesToJson(currentSem.courses) << ","
               << "\"totalCredits\":" << currentSem.totalCredits << ","
               << "\"totalGradePoints\":" << currentSem.totalGradePoints << ","
               << "\"gpa\":" << currentSem.gpa << ","
               << "\"savedSemestersCount\":" << savedSemesters.size() << ","
               << "\"savedCumulativeCGPA\":" << savedCgpa
               << "}";
        return buildHttpResponse(200, "OK", okJson.str());
    }

    if (method != "GET" && method != "POST") {
        return buildHttpResponse(405, "Method Not Allowed",
                                 "{\"success\":false,\"message\":\"Unsupported HTTP method.\"}");
    }

    return buildHttpResponse(404, "Not Found", "{\"success\":false,\"message\":\"Endpoint not found.\"}");
}

void runServerMode() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        cerr << "Failed to create socket: " << strerror(errno) << endl;
        return;
    }

    int reuse = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(SERVER_PORT);

    if (::bind(serverSocket, reinterpret_cast<sockaddr *>(&address), static_cast<socklen_t>(sizeof(address))) < 0) {
        cerr << "Failed to bind server to port " << SERVER_PORT << ": " << strerror(errno) << endl;
        close(serverSocket);
        return;
    }

    if (listen(serverSocket, 10) < 0) {
        cerr << "Failed to listen on port " << SERVER_PORT << ": " << strerror(errno) << endl;
        close(serverSocket);
        return;
    }

    cout << "CGPA Calculator C++ backend listening at http://127.0.0.1:" << SERVER_PORT << endl;
    cout << "Open index.html in your browser and submit the form." << endl;

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket < 0) {
            continue;
        }

        string requestBuffer;
        while (true) {
            char buffer[4096];
            ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
            if (bytesRead <= 0) {
                break;
            }
            requestBuffer.append(buffer, bytesRead);

            size_t headerEnd = requestBuffer.find("\r\n\r\n");
            if (headerEnd == string::npos) {
                continue;
            }

            int contentLength = extractContentLength(requestBuffer.substr(0, headerEnd));
            size_t bodyLength = requestBuffer.size() - (headerEnd + 4);
            if (contentLength <= 0 || bodyLength >= static_cast<size_t>(contentLength)) {
                break;
            }
        }

        string response = handleHttpRequest(requestBuffer);
        send(clientSocket, response.c_str(), response.size(), 0);
        close(clientSocket);
    }
}

int main(int argc, char *argv[]) {
    if (argc > 1 && (string(argv[1]) == "--server" || string(argv[1]) == "server")) {
        runServerMode();
    } else {
        runConsoleMode();
    }
    return 0;
}
