# Simple CGPA Calculator

This is a very simple beginner-friendly CGPA calculator project. It is split into two independent parts:
1. **Frontend Web Version** (HTML, CSS, JS)
2. **Backend Console Version** (C++)

Both parts do the same thing: take course details as input, calculate the total credits and grade points, and output the final GPA/CGPA. 

Because this project uses "no frameworks, no database, no APIs", the frontend and backend are completely separate. Connecting them directly would require advanced concepts like a Node.js server, Python backend, or WebAssembly, which goes against the "beginner-friendly" goal.

---

## 1. Frontend Web Version

### Files:
- `index.html`: The structure of the webpage. It has a form to enter the number of courses, which then dynamically generates input fields.
- `style.css`: Basic plain styling to make the calculator look clean.
- `script.js`: The logic of the webpage. 

### How it works step-by-step:
1. When you open `index.html` in your browser, you see a simple box asking for the number of courses.
2. When you click **Generate Form**, JavaScript runs a loop in `script.js` to create HTML input boxes for Course Name, Grade, and Credits based on the number you entered.
3. You fill in the details. The dropdown menu for grades has the values A (10), B (8), C (6), D (4), and F (0).
4. When you click **Calculate CGPA**, JavaScript grabs all the inputs. 
5. It loops through them, multiplying the `Grade Value` by the `Credits` for each subject.
6. It adds up the `Total Credits` and `Total Grade Points`.
7. Finally, it divides Total Grade Points by Total Credits to get the CGPA.
8. JavaScript takes these final numbers and injects them into a table at the bottom of the page using `innerHTML`.

### How to run:
Just double-click the `index.html` file to open it in Chrome, Safari, Firefox, or any other web browser!

---

## 2. Backend Console Version (C++)

### Files:
- `cgpa.cpp`: C++ console program supporting multi-semester GPA and cumulative CGPA calculation.
- `cgpa_records.txt`: Created automatically in the folder to save semester and course records across restarts.

### How it works step-by-step:
1. On startup, `cgpa.cpp` loads any previously saved semesters from `cgpa_records.txt`.
2. A menu lets you add or update a semester, view all saved semesters and cumulative CGPA, or clear saved records.
3. For each course, `cgpa.cpp` validates non-empty course names, valid grades (`A`, `B`, `C`, `D`, `F`), and positive integer credit hours (re-prompting on invalid input).
4. `getGradePoint()` translates each letter grade (`A=10`, `B=8`, `C=6`, `D=4`, `F=0`) and `calculateSemesterStats()` computes the semester GPA.
5. `calculateCumulativeCGPA()` sums total grade points and total credits across all saved semesters (`Total Grade Points / Total Credits`).
6. Updated records are saved back to `cgpa_records.txt` so they remain available after restarting the program.

### How to run:
You need a C++ compiler (like g++ or clang++) installed on your system.
1. Open your terminal/command prompt.
2. Navigate to this folder.
3. Compile the code by typing: `g++ cgpa.cpp -o cgpa`
4. Run the code by typing: `./cgpa` (on Mac/Linux) or `cgpa.exe` (on Windows).

---

## Grading System Used
- **A** = 10 Grade Points
- **B** = 8 Grade Points
- **C** = 6 Grade Points
- **D** = 4 Grade Points
- **F** = 0 Grade Points

Final CGPA = `(Total Grade Points) / (Total Credits)`
(Where Total Grade Points for a subject = Grade Points × Credits)
