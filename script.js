const API_BASE_URL = "http://127.0.0.1:8082";

// Map dropdown numeric point values to letter grades for the C++ backend
function getSelectedLetterGrade(selectValue) {
    const value = String(selectValue).trim();
    if (value === "10") return "A";
    if (value === "8") return "B";
    if (value === "6") return "C";
    if (value === "4") return "D";
    if (value === "0") return "F";
    return value;
}

// Function to dynamically generate input fields for courses
function generateCourseInputs() {
    // Get the number of courses from the input
    const numCourses = Number(document.getElementById("num-courses").value);
    const coursesSection = document.getElementById("courses-section");
    const courseInputs = document.getElementById("course-inputs");

    // Simple validation
    if (!Number.isInteger(numCourses) || numCourses < 1) {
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

// Function to send course data to the C++ backend and display the calculated results
async function calculateCGPA() {
    const names = document.querySelectorAll(".course-name");
    const grades = document.querySelectorAll(".course-grade");
    const credits = document.querySelectorAll(".course-credit");

    const courses = [];
    for (let i = 0; i < names.length; i++) {
        const name = String(names[i].value).trim();
        const grade = getSelectedLetterGrade(grades[i].value);
        const rawCredit = String(credits[i].value).trim();

        let creditValue = null;
        if (rawCredit !== "") {
            const parsed = Number(rawCredit);
            creditValue = Number.isInteger(parsed) ? parsed : rawCredit;
        }

        courses.push({
            name,
            grade,
            credits: creditValue
        });
    }

    try {
        const response = await fetch(`${API_BASE_URL}/calculate`, {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({ courses })
        });

        const data = await response.json();
        if (!data.success) {
            alert(data.message || "Invalid input.");
            return;
        }

        const resultBody = document.getElementById("result-body");
        resultBody.innerHTML = ""; // Clear old results

        for (const course of data.courses) {
            const row = document.createElement("tr");

            const nameCell = document.createElement("td");
            nameCell.textContent = course.name;
            row.appendChild(nameCell);

            const gradeCell = document.createElement("td");
            gradeCell.textContent = course.grade;
            row.appendChild(gradeCell);

            const creditsCell = document.createElement("td");
            creditsCell.textContent = course.credits;
            row.appendChild(creditsCell);

            const pointsCell = document.createElement("td");
            pointsCell.textContent = course.gradePoints;
            row.appendChild(pointsCell);

            resultBody.appendChild(row);
        }

        // Update the HTML with the C++ backend results
        document.getElementById("total-credits").innerText = data.totalCredits;
        document.getElementById("final-cgpa").innerText = Number(data.gpa).toFixed(2);

        // Show results section and hide input section
        document.getElementById("courses-section").classList.add("hidden");
        document.getElementById("result-section").classList.remove("hidden");
    } catch (error) {
        alert("Unable to reach the C++ backend. Start it with './cgpa --server'.");
    }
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
