// Function to dynamically generate input fields for courses
function generateCourseInputs() {
    // Get the number of courses from the input
    const numCourses = document.getElementById("num-courses").value;
    const coursesSection = document.getElementById("courses-section");
    const courseInputs = document.getElementById("course-inputs");
    
    // Simple validation
    if (numCourses < 1) {
        alert("Please enter a valid number of courses.");
        return;
    }

    // Clear previous inputs if any
    courseInputs.innerHTML = "";

    // Loop to create input fields for each course
    for (let i = 1; i <= numCourses; i++) {
        // Create a div container for the row
        const row = document.createElement("div");
        row.className = "course-row";
        
        // Add HTML for Course Name, Grade, and Credits
        row.innerHTML = `
            <div>
                <label>Course ${i} Name</label>
                <input type="text" class="course-name" placeholder="E.g., Math" required>
            </div>
            <div>
                <label>Grade</label>
                <select class="course-grade">
                    <option value="10">A (10)</option>
                    <option value="8">B (8)</option>
                    <option value="6">C (6)</option>
                    <option value="4">D (4)</option>
                    <option value="0">F (0)</option>
                </select>
            </div>
            <div>
                <label>Credits</label>
                <input type="number" class="course-credit" min="1" max="6" value="3" required>
            </div>
        `;
        // Append the row to the main container
        courseInputs.appendChild(row);
    }

    // Show the courses section and hide the setup section
    document.getElementById("setup-section").classList.add("hidden");
    coursesSection.classList.remove("hidden");
}

// Function to calculate the CGPA
function calculateCGPA() {
    const names = document.querySelectorAll(".course-name");
    const grades = document.querySelectorAll(".course-grade");
    const credits = document.querySelectorAll(".course-credit");
    
    let totalCredits = 0;
    let totalGradePoints = 0;
    
    const resultBody = document.getElementById("result-body");
    resultBody.innerHTML = ""; // Clear old results

    // Loop through all entered courses
    for (let i = 0; i < names.length; i++) {
        const name = names[i].value || `Course ${i + 1}`;
        const gradeValue = parseInt(grades[i].value); // E.g., 10, 8, 6
        const creditValue = parseInt(credits[i].value); // E.g., 3, 4
        
        // Simple validation for empty credit
        if (isNaN(creditValue) || creditValue < 1) {
            alert("Please enter valid credits for all courses.");
            return;
        }

        // Calculate points for this specific course
        const subjectPoints = gradeValue * creditValue;
        
        // Add to the totals
        totalCredits += creditValue;
        totalGradePoints += subjectPoints;
        
        // Determine letter grade for display purposes
        let letterGrade = "";
        if (gradeValue === 10) letterGrade = "A";
        else if (gradeValue === 8) letterGrade = "B";
        else if (gradeValue === 6) letterGrade = "C";
        else if (gradeValue === 4) letterGrade = "D";
        else letterGrade = "F";

        // Create a new row in the result table
        const row = `
            <tr>
                <td>${name}</td>
                <td>${letterGrade}</td>
                <td>${creditValue}</td>
                <td>${subjectPoints}</td>
            </tr>
        `;
        resultBody.innerHTML += row;
    }

    // Calculate final CGPA/GPA
    let cgpa = 0;
    if (totalCredits > 0) {
        cgpa = totalGradePoints / totalCredits;
    }

    // Update the HTML with the final results
    document.getElementById("total-credits").innerText = totalCredits;
    // toFixed(2) ensures it shows exactly 2 decimal places
    document.getElementById("final-cgpa").innerText = cgpa.toFixed(2);

    // Show results section and hide input section
    document.getElementById("courses-section").classList.add("hidden");
    document.getElementById("result-section").classList.remove("hidden");
}

// Function to reset the application
function resetCalculator() {
    // Hide results and courses, show setup
    document.getElementById("result-section").classList.add("hidden");
    document.getElementById("courses-section").classList.add("hidden");
    document.getElementById("setup-section").classList.remove("hidden");
    
    // Reset the initial input
    document.getElementById("num-courses").value = 5;
}
