/*
 * ============================================================
 *  STUDENT MANAGEMENT SYSTEM
 *  OOP Lab Project — Entry/Intermediate Level
 *  Group M: Saleh Omar, Maryam Nadeem, Hamayal Fatima
 *
 *  Features:
 *  - Add / Remove / Update Students
 *  - Enroll in Courses
 *  - Assign & View Grades
 *  - Calculate GPA
 *  - Save & Load from File (Persistence) ← UNIQUE ADDITION
 *  - OOP Concepts: Inheritance, Encapsulation,
 *                  Polymorphism, Aggregation
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <stdexcept>

using namespace std;

// ─────────────────────────────────────────────
//  UTILITY: Grade → GPA point conversion
// ─────────────────────────────────────────────
float gradeToPoints(const string& grade) {
    if (grade == "A+" || grade == "A")  return 4.0f;
    if (grade == "A-")                  return 3.7f;
    if (grade == "B+")                  return 3.3f;
    if (grade == "B")                   return 3.0f;
    if (grade == "B-")                  return 2.7f;
    if (grade == "C+")                  return 2.3f;
    if (grade == "C")                   return 2.0f;
    if (grade == "C-")                  return 1.7f;
    if (grade == "D")                   return 1.0f;
    return 0.0f; // F or unrecognized
}

// ─────────────────────────────────────────────
//  CLASS: Course
//  Holds course name, code, credit hours, grade
// ─────────────────────────────────────────────
class Course {
private:
    string courseCode;
    string courseName;
    int    creditHours;
    string grade;  // e.g. "A", "B+", "F", or "" if not yet graded

public:
    // Constructor
    Course(const string& code, const string& name, int credits)
        : courseCode(code), courseName(name), creditHours(credits), grade("") {}

    // Getters
    string getCode()    const { return courseCode; }
    string getName()    const { return courseName; }
    int    getCredits() const { return creditHours; }
    string getGrade()   const { return grade; }

    // Setter
    void setGrade(const string& g) { grade = g; }

    // Display one row
    void display() const {
        cout << left
             << setw(10) << courseCode
             << setw(30) << courseName
             << setw(10) << creditHours
             << setw(8)  << (grade.empty() ? "N/A" : grade)
             << "\n";
    }

    // Serialise to a single CSV line
    string serialize() const {
        return courseCode + "," + courseName + "," +
               to_string(creditHours) + "," + grade;
    }

    // Deserialise from a CSV line
    static Course deserialize(const string& line) {
        stringstream ss(line);
        string code, name, cred, grd;
        getline(ss, code, ',');
        getline(ss, name, ',');
        getline(ss, cred, ',');
        getline(ss, grd,  ',');
        Course c(code, name, stoi(cred));
        c.setGrade(grd);
        return c;
    }
};

// ─────────────────────────────────────────────
//  BASE CLASS: Person
//  Demonstrates Inheritance base
// ─────────────────────────────────────────────
class Person {
protected:
    string name;
    string id;
    string contactInfo;

public:
    Person(const string& n, const string& i, const string& c)
        : name(n), id(i), contactInfo(c) {}

    virtual ~Person() {}

    // Pure virtual → forces subclass to implement
    virtual void displayInfo() const = 0;

    // Getters
    string getName()    const { return name; }
    string getID()      const { return id; }
    string getContact() const { return contactInfo; }

    // Setters
    void setName(const string& n)    { name = n; }
    void setContact(const string& c) { contactInfo = c; }
};

// ─────────────────────────────────────────────
//  DERIVED CLASS: Student (inherits Person)
//  Aggregation: contains a vector of Course
// ─────────────────────────────────────────────
class Student : public Person {
private:
    vector<Course> courses;   // Aggregation with Course

public:
    Student(const string& name, const string& id, const string& contact)
        : Person(name, id, contact) {}

    // ── Course management ──────────────────────
    void enrollCourse(const Course& c) {
        // Check for duplicate
        for (auto& existing : courses)
            if (existing.getCode() == c.getCode()) {
                cout << "  [!] Already enrolled in " << c.getCode() << "\n";
                return;
            }
        courses.push_back(c);
        cout << "  [+] Enrolled in " << c.getName() << "\n";
    }

    bool removeCourse(const string& code) {
        for (auto it = courses.begin(); it != courses.end(); ++it) {
            if (it->getCode() == code) {
                courses.erase(it);
                return true;
            }
        }
        return false;
    }

    bool markGrade(const string& code, const string& grade) {
        for (auto& c : courses)
            if (c.getCode() == code) { c.setGrade(grade); return true; }
        return false;
    }

    // ── GPA calculation ───────────────────────
    float calculateGPA() const {
        if (courses.empty()) return 0.0f;
        float totalPoints = 0.0f;
        int   totalCredits = 0;
        for (const auto& c : courses) {
            if (!c.getGrade().empty()) {
                totalPoints  += gradeToPoints(c.getGrade()) * c.getCredits();
                totalCredits += c.getCredits();
            }
        }
        return (totalCredits == 0) ? 0.0f : totalPoints / totalCredits;
    }

    // ── Polymorphic display (overrides Person) ─
    void displayInfo() const override {
        cout << "\n  ┌─────────────────────────────────────┐\n";
        cout << "  │  Name    : " << left << setw(26) << name    << "│\n";
        cout << "  │  ID      : " << setw(26) << id       << "│\n";
        cout << "  │  Contact : " << setw(26) << contactInfo << "│\n";
        cout << "  │  GPA     : " << setw(26) << fixed << setprecision(2) << calculateGPA() << "│\n";
        cout << "  └─────────────────────────────────────┘\n";

        if (!courses.empty()) {
            cout << "\n  Courses Enrolled:\n";
            cout << "  " << string(58, '-') << "\n";
            cout << "  " << left << setw(10) << "Code"
                              << setw(30) << "Name"
                              << setw(10) << "Credits"
                              << setw(8)  << "Grade" << "\n";
            cout << "  " << string(58, '-') << "\n";
            for (const auto& c : courses) {
                cout << "  "; c.display();
            }
        } else {
            cout << "  No courses enrolled.\n";
        }
    }

    // ── Getters for manager use ────────────────
    const vector<Course>& getCourses() const { return courses; }

    // ── File persistence helpers ───────────────
    string serialize() const {
        // Line 1: STUDENT,name,id,contact,courseCount
        // Lines 2..n: course CSV
        string out = "STUDENT," + name + "," + id + "," + contactInfo + ","
                     + to_string(courses.size()) + "\n";
        for (const auto& c : courses)
            out += "COURSE," + c.serialize() + "\n";
        return out;
    }
};

// ─────────────────────────────────────────────
//  CLASS: StudentManager
//  Manages a collection of Students (Aggregation)
//  Handles file I/O (UNIQUE FEATURE: Persistence)
// ─────────────────────────────────────────────
class StudentManager {
private:
    vector<Student> students;
    const string    filename = "students.dat";

    // Internal helper: find student by ID
    Student* findStudent(const string& id) {
        for (auto& s : students)
            if (s.getID() == id) return &s;
        return nullptr;
    }

public:
    StudentManager() {
        loadFromFile();  // Auto-load on startup
    }

    ~StudentManager() {
        saveToFile();    // Auto-save on exit
    }

    // ── CRUD ──────────────────────────────────
    void addStudent(const string& name, const string& id, const string& contact) {
        if (findStudent(id)) {
            cout << "  [!] Student with ID " << id << " already exists.\n";
            return;
        }
        students.emplace_back(name, id, contact);
        cout << "  [+] Student '" << name << "' added successfully.\n";
    }

    void removeStudent(const string& id) {
        for (auto it = students.begin(); it != students.end(); ++it) {
            if (it->getID() == id) {
                cout << "  [-] Removed student: " << it->getName() << "\n";
                students.erase(it);
                return;
            }
        }
        cout << "  [!] Student not found.\n";
    }

    void updateStudent(const string& id) {
        Student* s = findStudent(id);
        if (!s) { cout << "  [!] Student not found.\n"; return; }

        string newName, newContact;
        cout << "  New name (current: " << s->getName() << "): ";
        cin.ignore(); getline(cin, newName);
        cout << "  New contact (current: " << s->getContact() << "): ";
        getline(cin, newContact);

        if (!newName.empty())    s->setName(newName);
        if (!newContact.empty()) s->setContact(newContact);
        cout << "  [*] Student updated.\n";
    }

    void displayStudent(const string& id) {
        Student* s = findStudent(id);
        if (!s) { cout << "  [!] Student not found.\n"; return; }
        s->displayInfo();
    }

    void displayAll() {
        if (students.empty()) { cout << "  No students in the system.\n"; return; }
        cout << "\n  Total students: " << students.size() << "\n";
        for (auto& s : students) s.displayInfo();
    }

    // ── Course operations ─────────────────────
    void enrollCourse(const string& id, const string& code,
                      const string& name, int credits) {
        Student* s = findStudent(id);
        if (!s) { cout << "  [!] Student not found.\n"; return; }
        s->enrollCourse(Course(code, name, credits));
    }

    void removeCourse(const string& id, const string& code) {
        Student* s = findStudent(id);
        if (!s) { cout << "  [!] Student not found.\n"; return; }
        if (s->removeCourse(code))
            cout << "  [-] Course removed.\n";
        else
            cout << "  [!] Course not found.\n";
    }

    void assignGrade(const string& id, const string& code, const string& grade) {
        Student* s = findStudent(id);
        if (!s) { cout << "  [!] Student not found.\n"; return; }
        if (s->markGrade(code, grade))
            cout << "  [*] Grade assigned.\n";
        else
            cout << "  [!] Course not found for this student.\n";
    }

    void showGPA(const string& id) {
        Student* s = findStudent(id);
        if (!s) { cout << "  [!] Student not found.\n"; return; }
        cout << "  GPA for " << s->getName() << ": "
             << fixed << setprecision(2) << s->calculateGPA() << "\n";
    }

    // ── UNIQUE FEATURE: File Persistence ──────
    void saveToFile() {
        ofstream file(filename);
        if (!file) { cerr << "  [!] Could not save data.\n"; return; }
        for (const auto& s : students)
            file << s.serialize();
        cout << "  [disk] Data saved to '" << filename << "'.\n";
    }

    void loadFromFile() {
        ifstream file(filename);
        if (!file) return;  // First run — no file yet

        string line;
        Student* current = nullptr;

        while (getline(file, line)) {
            if (line.empty()) continue;
            if (line.substr(0, 7) == "STUDENT") {
                stringstream ss(line);
                string tag, name, id, contact, countStr;
                getline(ss, tag,     ',');
                getline(ss, name,    ',');
                getline(ss, id,      ',');
                getline(ss, contact, ',');
                getline(ss, countStr, ',');
                students.emplace_back(name, id, contact);
                current = &students.back();
            } else if (line.substr(0, 6) == "COURSE" && current) {
                string courseData = line.substr(7); // strip "COURSE,"
                current->enrollCourse(Course::deserialize(courseData));
            }
        }
        cout << "  [disk] Loaded " << students.size() << " student(s) from file.\n";
    }
};

// ─────────────────────────────────────────────
//  Helper: print the main menu
// ─────────────────────────────────────────────
void printMenu() {
    cout << "\n"
         << "  ╔══════════════════════════════════════╗\n"
         << "  ║    STUDENT MANAGEMENT SYSTEM  v1.0   ║\n"
         << "  ╠══════════════════════════════════════╣\n"
         << "  ║  1. Add Student                      ║\n"
         << "  ║  2. Remove Student                   ║\n"
         << "  ║  3. Update Student Info              ║\n"
         << "  ║  4. Display Student                  ║\n"
         << "  ║  5. Display All Students             ║\n"
         << "  ║──────────────────────────────────────║\n"
         << "  ║  6. Enroll in Course                 ║\n"
         << "  ║  7. Remove Course                    ║\n"
         << "  ║  8. Assign Grade                     ║\n"
         << "  ║  9. Show GPA                         ║\n"
         << "  ║──────────────────────────────────────║\n"
         << "  ║  10. Save to File                    ║\n"
         << "  ║  0.  Exit                            ║\n"
         << "  ╚══════════════════════════════════════╝\n"
         << "  Choice: ";
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {
    StudentManager manager;
    int choice;

    do {
        printMenu();
        cin >> choice;

        string id, name, contact, code, courseName, grade;
        int credits;

        switch (choice) {
            case 1:
                cout << "  Name: ";    cin.ignore(); getline(cin, name);
                cout << "  ID: ";      getline(cin, id);
                cout << "  Contact: "; getline(cin, contact);
                manager.addStudent(name, id, contact);
                break;

            case 2:
                cout << "  Student ID to remove: "; cin >> id;
                manager.removeStudent(id);
                break;

            case 3:
                cout << "  Student ID to update: "; cin >> id;
                manager.updateStudent(id);
                break;

            case 4:
                cout << "  Student ID: "; cin >> id;
                manager.displayStudent(id);
                break;

            case 5:
                manager.displayAll();
                break;

            case 6:
                cout << "  Student ID: ";    cin >> id;
                cout << "  Course Code: ";   cin >> code;
                cin.ignore(); cout << "  Course Name: ";   getline(cin, courseName);
                cout << "  Credit Hours: ";  cin >> credits;
                manager.enrollCourse(id, code, courseName, credits);
                break;

            case 7:
                cout << "  Student ID: ";  cin >> id;
                cout << "  Course Code: "; cin >> code;
                manager.removeCourse(id, code);
                break;

            case 8:
                cout << "  Student ID: ";  cin >> id;
                cout << "  Course Code: "; cin >> code;
                cout << "  Grade (e.g. A, B+, C): "; cin >> grade;
                manager.assignGrade(id, code, grade);
                break;

            case 9:
                cout << "  Student ID: "; cin >> id;
                manager.showGPA(id);
                break;

            case 10:
                manager.saveToFile();
                break;

            case 0:
                cout << "  Goodbye!\n";
                break;

            default:
                cout << "  [!] Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
