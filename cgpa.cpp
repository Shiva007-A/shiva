#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

// ---------------- Base class: Course ----------------
class Course {
private:
    string courseName;
    int credits;
    double marks; // marks out of 100

public:
    Course(string name, int credit, double mark)
        : courseName(name), credits(credit), marks(mark) {}

    int getCredits() const { return credits; }
    double getMarks() const { return marks; }
    string getCourseName() const { return courseName; }

    // Grade points (marks/10 gives 0–10 scale)
    double getGradePoints() const {
        return (marks / 10.0);
    }
};

// ---------------- Derived class: Student ----------------
class EngineeringStudent {
private:
    string studentName, rollNo, branch;
    int semester;
    vector<Course> courses;

public:
    EngineeringStudent(string name, string roll, string br, int sem)
        : studentName(name), rollNo(roll), branch(br), semester(sem) {}

    void addCourse(string name, int credits, double marks) {
        courses.push_back(Course(name, credits, marks));
    }

    double calculateCGPA() const {
        double weightedSum = 0.0;
        int totalCredits = 0;

        for (const auto &c : courses) {
            weightedSum += c.getGradePoints() * c.getCredits();
            totalCredits += c.getCredits();
        }
        return (totalCredits == 0) ? 0.0 : (weightedSum / totalCredits);
    }

    void displayCourses() const {
        cout << "\nEngineering Student: " << studentName
             << " | Roll No: " << rollNo
             << " | Branch: " << branch
             << " | Semester: " << semester << endl;

        cout << "-------------------------------------------------\n";
        cout << left << setw(20) << "Course"
             << setw(10) << "Credits"
             << setw(10) << "Marks" << endl;
        cout << "-------------------------------------------------\n";

        for (const auto &c : courses) {
            cout << left << setw(20) << c.getCourseName()
                 << setw(10) << c.getCredits()
                 << setw(10) << fixed << setprecision(2) << c.getMarks()
                 << endl;
        }
        cout << "-------------------------------------------------\n";
    }

    void displayResult() const {
        double cgpa = calculateCGPA();
        cout << "Final CGPA: " << fixed << setprecision(2) << cgpa << endl;

        // If-else classification
        if (cgpa >= 9.0) {
            cout << "Performance: Outstanding 🎉 (Distinction)\n";
        } else if (cgpa >= 7.0) {
            cout << "Performance: Very Good 🙂 (First Class)\n";
        } else if (cgpa >= 5.0) {
            cout << "Performance: Average 😐 (Pass)\n";
        } else {
            cout << "Performance: Poor ❌ (Fail)\n";
        }
    }
};

// ---------------- Main function ----------------
int main() {
    string name, roll, branch;
    int semester;

    cout << "Enter Student Name: ";
    getline(cin, name);
    cout << "Enter Roll Number: ";
    getline(cin, roll);
    cout << "Enter Branch (e.g. CSE, ECE, MECH): ";
    getline(cin, branch);
    cout << "Enter Semester: ";
    cin >> semester;

    EngineeringStudent st(name, roll, branch, semester);

    int n;
    cout << "Enter number of courses: ";
    cin >> n;

    string cname;
    int credits;
    double marks;

    for (int i = 0; i < n; i++) {
        cin.ignore(); // clear buffer
        cout << "\nEnter course " << i + 1 << " name: ";
        getline(cin, cname);

        cout << "Enter credits for " << cname << ": ";
        cin >> credits;

        cout << "Enter marks (out of 100) for " << cname << ": ";
        cin >> marks;

        st.addCourse(cname, credits, marks);
    }

    st.displayCourses();
    st.displayResult();

    return 0;
}

