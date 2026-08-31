# Course Registration System

A console-based **Course Registration System** written in C++. It lets you manage courses and students, enroll students into courses with automatic **schedule conflict detection**, and persist all data to a local file between runs.

## Features

- **Course Management** — add new courses with code, name, instructor, day, time slot, and credit hours.
- **Student Management** — add new students with a unique ID and name.
- **Enrollment with Conflict Detection** — enrolling a student into a course automatically checks their existing schedule and blocks the enrollment if the new course overlaps in time on the same day.
- **Duplicate Prevention** — prevents adding a course/student with an ID that already exists, and prevents enrolling a student in the same course twice.
- **Data Persistence** — all courses and student enrollments are saved to a text file (`registration_data.txt`) and automatically reloaded the next time the program starts.
- **Robust Input Handling** — validates numeric input and re-prompts on invalid entries.
- **Custom Exceptions** — dedicated `ConflictException` and `NotFoundException` types provide clear, specific error messages.

## How It Works

### Core Classes

| Class | Responsibility |
|---|---|
| `Course` | Stores course details (code, name, instructor, day, start/end time, credits) and formats/parses times (`HH:MM` ⇄ minutes). |
| `Student` | Stores student ID, name, and a list of registered course codes. |
| `RegistrationSystem` | Central manager that holds all courses and students, handles enrollment logic, conflict checking, and file I/O. |
| `ConflictException` | Thrown when a new course's time overlaps with a student's existing schedule on the same day. |
| `NotFoundException` | Thrown when a referenced student or course ID doesn't exist. |

### Conflict Detection Logic

Two time ranges are considered overlapping if:

```
start1 < end2  AND  start2 < end1
```

When enrolling a student, the system compares the new course's day and time against every course the student is already registered in. If any overlap is found on the same day, a `ConflictException` is raised and the enrollment is rejected.

### Data Storage Format

Data is stored in a simple pipe-delimited text file (`registration_data.txt`):

```
COURSE|CS101|Intro to Programming|Dr. Smith|Monday|540|660|3
STUDENT|S001|Jane Doe|CS101,CS102
```

- `COURSE` lines: code, name, instructor, day, start time (minutes), end time (minutes), credits.
- `STUDENT` lines: ID, name, comma-separated list of registered course codes.

This file is loaded automatically on startup and rewritten whenever data is saved (menu option 6, or automatically on exit).

## Getting Started

### Prerequisites

- A C++ compiler that supports C++11 or later (e.g., `g++`, `clang++`, MSVC).

### Build

```bash
g++ -std=c++11 -o course_registration_system course_registration_system.cpp
```

### Run

```bash
./course_registration_system
```

On Windows:

```bash
course_registration_system.exe
```

## Usage

When you run the program, you'll see a menu:

```
===== University Course Registration System =====
1. Add Course
2. Add Student
3. Enroll Student in Course
4. Display All Courses
5. Display All Students
6. Save Data to File
0. Exit
```

**Example workflow:**

1. **Add a course** — enter a code (e.g. `CS101`), name, instructor, day of week, start/end time in `HH:MM` (24-hour) format, and credit hours.
2. **Add a student** — enter a unique student ID and name.
3. **Enroll a student** — enter the student ID and course code. If the course's time conflicts with one the student is already enrolled in, the system will reject it with a clear error message.
4. **View data** — display all courses or all students at any time.
5. **Save / Exit** — data is saved on demand (option 6) and automatically when you exit (option 0).

## Error Handling

The program uses exceptions to report issues without crashing:

- Invalid or duplicate course/student entries → `invalid_argument`
- Enrollment referencing a missing student/course → `NotFoundException`
- Scheduling overlap on enrollment → `ConflictException`

All errors are caught in `main()` and printed with a descriptive prefix (`CONFLICT ERROR`, `NOT FOUND ERROR`, `ERROR`) so the program can continue running after a failed operation.

## Project Structure

```
.
├── course_registration_system.cpp   # Full source code (classes + main menu loop)
└── registration_data.txt            # Auto-generated data file (created on first save)
```

## Possible Future Improvements

- Support editing/removing existing courses or students.
- Enforce a maximum credit-hour limit per student.
- Add prerequisite checking before enrollment.
- Export reports (e.g., course rosters) to CSV.
- Replace the console menu with a GUI or web interface.
