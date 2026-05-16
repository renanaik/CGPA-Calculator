#include <iostream>
#include <string>
#include <vector>
#include <iomanip> // For formatting output (like setting decimal places)

using namespace std;

// A simple structure to hold details for a single course
// We are using a struct which is a very basic C++ concept to group related data
struct Course {
    string name;
    char letterGrade;
    int gradePoint;
    int credits;
    int totalSubjectPoints; // gradePoint * credits
};

// Function to convert a letter grade (A, B, C, D, F) into a numerical grade point (10, 8, 6, 4, 0)
int getGradePoint(char grade) {
    if (grade == 'A' || grade == 'a') return 10;
    if (grade == 'B' || grade == 'b') return 8;
    if (grade == 'C' || grade == 'c') return 6;
    if (grade == 'D' || grade == 'd') return 4;
    if (grade == 'F' || grade == 'f') return 0;
    
    // If user enters something wrong, default to 0
    return 0;
}

int main() {
    int numCourses;
    
    cout << "=====================================\n";
    cout << "       Simple CGPA Calculator        \n";
    cout << "=====================================\n\n";
    
    // 1. Take input for the number of courses
    cout << "Enter the number of courses: ";
    cin >> numCourses;
    
    // Simple validation
    if (numCourses <= 0) {
        cout << "Invalid number of courses. Exiting program.\n";
        return 1;
    }

    // We use a vector to store the details of all courses dynamically
    vector<Course> courses(numCourses);
    
    int totalCredits = 0;
    int totalGradePoints = 0;
    
    cout << "\n--- Enter Course Details ---\n";
    cout << "Grading System: A=10, B=8, C=6, D=4, F=0\n\n";

    // 2. Loop to get details for each course
    for (int i = 0; i < numCourses; i++) {
        cout << "Course " << (i + 1) << " Name: ";
        cin >> ws; // clear any leading whitespace before reading string
        getline(cin, courses[i].name); // allow spaces in course names
        
        cout << "Grade Obtained (A/B/C/D/F): ";
        cin >> courses[i].letterGrade;
        
        cout << "Credit Hours: ";
        cin >> courses[i].credits;
        
        // 3. Calculate points for this specific course
        courses[i].gradePoint = getGradePoint(courses[i].letterGrade);
        courses[i].totalSubjectPoints = courses[i].gradePoint * courses[i].credits;
        
        // 4. Add to the overall totals
        totalCredits += courses[i].credits;
        totalGradePoints += courses[i].totalSubjectPoints;
        
        cout << "----------------------------\n";
    }

    // 5. Calculate Final CGPA
    double finalCGPA = 0.0;
    if (totalCredits > 0) {
        // We cast to double so the division is accurate and not integer division
        finalCGPA = (double)totalGradePoints / totalCredits; 
    }

    // 6. Display the Results in a formatted table
    cout << "\n============================================================\n";
    cout << "                        RESULTS                             \n";
    cout << "============================================================\n";
    
    // Header row
    // setw() is used to align the columns neatly
    cout << left << setw(20) << "Course Name" 
         << setw(10) << "Grade" 
         << setw(10) << "Credits" 
         << setw(15) << "Grade Points" << endl;
    cout << "------------------------------------------------------------\n";
    
    // Data rows
    for (int i = 0; i < numCourses; i++) {
        cout << left << setw(20) << courses[i].name 
             << setw(10) << courses[i].letterGrade 
             << setw(10) << courses[i].credits 
             << setw(15) << courses[i].totalSubjectPoints << endl;
    }
    
    cout << "------------------------------------------------------------\n";
    
    // Summary
    cout << "Total Credits: " << totalCredits << endl;
    
    // fixed and setprecision(2) ensures we print exactly 2 decimal places like 8.50
    cout << "Final Semester GPA / CGPA: " << fixed << setprecision(2) << finalCGPA << endl;
    cout << "============================================================\n";

    return 0;
}
