
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <limits>

using namespace std;

class Student {
public:
    int id;
    string name;
    double marks;

    Student(int id, string name, double marks)
        : id(id), name(name), marks(marks) {}

    string getGrade() const {
        if (marks >= 80) return "A+";
        if (marks >= 70) return "A";
        if (marks >= 60) return "A-";
        if (marks >= 50) return "B";
        if (marks >= 40) return "C";
        if (marks >= 33) return "D";
        return "F";
    }
};

class StudentManager {
private:
    vector<Student> students;
    const string filename = "students.txt";

    void save() {
        ofstream file(filename);

        for (const auto& s : students) {
            file << s.id << "|"
                 << s.name << "|"
                 << s.marks << "\n";
        }
    }

    void load() {
        ifstream file(filename);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string id, name, marks;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, marks, '|');

            try {
                students.emplace_back(
                    stoi(id),
                    name,
                    stod(marks)
                );
            } catch (...) {
                continue;
            }
        }
    }

public:
    StudentManager() {
        load();
    }

    void addStudent() {
        int id;
        string name;
        double marks;

        cout << "\nStudent ID: ";
        cin >> id;

        if (findStudent(id) != nullptr) {
            cout << "ID already exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Student Name: ";
        getline(cin, name);

        cout << "Marks (0-100): ";
        cin >> marks;

        if (name.empty() || marks < 0 || marks > 100) {
            cout << "Invalid information!\n";
            return;
        }

        students.emplace_back(id, name, marks);
        save();

        cout << "\nStudent added successfully!\n";
    }

    Student* findStudent(int id) {
        for (auto& s : students) {
            if (s.id == id)
                return &s;
        }
        return nullptr;
    }

    void searchStudent() {
        int id;

        cout << "\nEnter Student ID: ";
        cin >> id;

        Student* s = findStudent(id);

        if (s) {
            cout << "\nName: " << s->name;
            cout << "\nMarks: " << s->marks;
            cout << "\nGrade: " << s->getGrade() << "\n";
        } else {
            cout << "Student not found!\n";
        }
    }

    void displayStudents() {
        if (students.empty()) {
            cout << "\nNo students available.\n";
            return;
        }

        cout << "\n"
             << left << setw(10) << "ID"
             << setw(25) << "NAME"
             << setw(12) << "MARKS"
             << "GRADE\n";

        cout << string(55, '-') << "\n";

        for (const auto& s : students) {
            cout << left << setw(10) << s.id
                 << setw(25) << s.name
                 << setw(12) << s.marks
                 << s.getGrade() << "\n";
        }
    }

    void deleteStudent() {
        int id;

        cout << "\nEnter ID to delete: ";
        cin >> id;

        auto it = remove_if(
            students.begin(),
            students.end(),
            [id](const Student& s) {
                return s.id == id;
            }
        );

        if (it != students.end()) {
            students.erase(it, students.end());
            save();
            cout << "Student deleted!\n";
        } else {
            cout << "Student not found!\n";
        }
    }

    void sortStudents() {
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) {
                return a.marks > b.marks;
            });

        cout << "\nStudents sorted by marks!\n";
        displayStudents();
    }

    void statistics() {
        if (students.empty()) {
            cout << "No data available.\n";
            return;
        }

        double total = 0;
        double highest = -1;
        double lowest = 101;

        for (const auto& s : students) {
            total += s.marks;
            highest = max(highest, s.marks);
            lowest = min(lowest, s.marks);
        }

        cout << "\n===== STATISTICS =====\n";
        cout << "Total Students: " << students.size() << "\n";
        cout << "Average Marks: "
             << total / students.size() << "\n";
        cout << "Highest Marks: " << highest << "\n";
        cout << "Lowest Marks: " << lowest << "\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n========== STUDENT MANAGER ==========\n";
            cout << "1. Add Student\n";
            cout << "2. Display Students\n";
            cout << "3. Search Student\n";
            cout << "4. Delete Student\n";
            cout << "5. Sort by Marks\n";
            cout << "6. Statistics\n";
            cout << "0. Exit\n";
            cout << "=====================================\n";

            cout << "Choose: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input!\n";
                continue;
            }

            switch (choice) {
                case 1: addStudent(); break;
                case 2: displayStudents(); break;
                case 3: searchStudent(); break;
                case 4: deleteStudent(); break;
                case 5: sortStudents(); break;
                case 6: statistics(); break;
                case 0: cout << "Goodbye!\n"; break;
                default: cout << "Invalid choice!\n";
            }

        } while (choice != 0);
    }
};

int main() {
    StudentManager manager;
    manager.menu();

    return 0;
}
