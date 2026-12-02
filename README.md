# CGPA Calculator (C++ Backend + Web UI)

A beginner-friendly CGPA Calculator built in C++ with:
1. **Interactive Console Mode** (`./cgpa`) supporting multi-semester GPA and cumulative CGPA with local text-file persistence (`cgpa_records.txt`).
2. **Connected Web UI Mode** (`./cgpa --server` + `index.html`), where the HTML/CSS/JavaScript frontend sends course data to the C++ HTTP server on port `8082` so all validation and GPA/CGPA calculations happen in C++.

---

## Project Structure
- `cgpa.cpp`: C++ application containing the grading logic, multi-semester file persistence, console menu, and lightweight POSIX HTTP server (`--server`).
- `cgpa_records.txt`: Local text file created automatically when saving semesters in console mode.
- `index.html`: Web interface (unchanged UI).
- `style.css`: Basic styling for the form and results table.
- `script.js`: Sends course entries to the C++ backend over `fetch()` and displays the calculated results or backend error messages.

---

## How to Compile

You need a C++17 compiler (`g++` or `clang++`) on macOS/Linux:

```bash
cd "/Users/rena/Desktop/CHARUSAT/INTERNSHIP/CGPA Calculator"
g++ -std=c++17 -Wall -Wextra cgpa.cpp -o cgpa
```

---

## How to Run

### 1. Web UI Mode (Connected to C++ Backend)
1. Start the C++ HTTP server on port `8082`:
   ```bash
   ./cgpa --server
   ```
   You will see:
   ```text
   CGPA Calculator C++ backend listening at http://127.0.0.1:8082
   Open index.html in your browser and submit the form.
   ```
2. Open `index.html` in your web browser (Chrome, Safari, Firefox, etc.).
3. Enter the number of courses, click **Generate Form**, fill in course names, grades, and credits, and click **Calculate CGPA**.

### 2. Original Console Mode (Multi-Semester CLI)
Run without arguments:
```bash
./cgpa
```
- Loads any saved semesters from `cgpa_records.txt` on startup.
- Lets you enter courses for different semesters, update existing semesters, view all saved semesters with overall cumulative CGPA, or clear saved records.
- Validates non-empty course names, grades (`A`, `B`, `C`, `D`, `F`), and positive integer credits.

---

## Frontend–Backend Communication & Endpoints

- **Server Address**: `http://127.0.0.1:8082`
- **Communication Flow**:
  1. `script.js` collects the course names, selected letter grades (`A–F`), and credits from the existing HTML form.
  2. It sends a JSON `POST` request to `http://127.0.0.1:8082/calculate` using the browser `fetch()` API.
  3. `cgpa.cpp` parses and validates every course, calculates grade points (`gradePoint * credits`), total credits, and GPA using `calculateSemesterStats()`, and returns JSON.
  4. `script.js` displays the returned table and GPA in the existing `#result-section`, or shows backend validation/connection errors using `alert()`.

### Available HTTP Endpoints
- `GET /` — Health check (`{"success": true, "message": "CGPA Calculator C++ backend is running."}`).
- `POST /calculate` — Validates `{"courses": [{"name": "...", "grade": "A", "credits": 3}, ...]}` and returns calculated course points, `totalCredits`, `gpa`, and `savedCumulativeCGPA` (without overwriting `cgpa_records.txt`).
- `GET /semesters` (or `GET /cgpa`) — Reads `cgpa_records.txt` via `loadSemestersFromFile()` and returns all saved semesters and `cumulativeCGPA`.

---

## Grading System Used
- **A** = 10 Grade Points
- **B** = 8 Grade Points
- **C** = 6 Grade Points
- **D** = 4 Grade Points
- **F** = 0 Grade Points

GPA / CGPA = `(Total Grade Points) / (Total Credits)`
(Where Grade Points for a course = `Grade Point × Credits`)
