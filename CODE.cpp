
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
using namespace std;

class Student {
public:
    int roll;
    string name;

    Student() {
        roll = 0;
        name = "";
    }

    Student(int r, string n) {
        roll = r;
        name = n;
    }
};

class Batch {
private:
    int batchNo;
    int capacity;
    int count;
    Student *list;

public:
    Batch() {
        batchNo = 0;
        capacity = 0;
        count = 0;
        list = NULL;
    }

    void setBatch(int no, int cap) {
        if (cap <= 0) {
            throw invalid_argument("Batch capacity must be greater than 0.");
        }
        if (list != NULL) {
            delete[] list;
        }
        batchNo = no;
        capacity = cap;
        count = 0;
        list = new Student[capacity];
    }

    bool isFull() {
        return count == capacity;
    }

    void addStudent(Student s) {
        list[count] = s;
        count++;
    }

    void display() {
        int startTime = 9 + (batchNo - 1) * 2;

        cout << "\n----------------------------------------------\n";
        cout << "Batch " << batchNo << "  |  Lab " << batchNo
             << "  |  Time: " << startTime << ":00 - " << startTime + 2 << ":00\n";
        cout << "Capacity: " << capacity << "  |  Allocated: " << count << "\n";
        cout << "----------------------------------------------\n";

        if (count == 0) {
            cout << "No students in this batch.\n";
            return;
        }

        cout << left << setw(6) << "Sr." << setw(12) << "Roll No" << "Name\n";
        for (int i = 0; i < count; i++) {
            cout << left << setw(6) << i + 1 << setw(12) << list[i].roll
                 << list[i].name << "\n";
        }
    }

    ~Batch() {
        delete[] list;
    }
};

class PracticalPlanner {
private:
    int totalStudents;
    int totalBatches;
    int allocatedCount;
    Student *students;
    Batch *batches;

public:
    PracticalPlanner(int ns, int nb) {
        if (ns <= 0) {
            throw invalid_argument("Number of students must be greater than 0.");
        }
        if (nb <= 0) {
            throw invalid_argument("Number of batches must be greater than 0.");
        }

        totalStudents = ns;
        totalBatches = nb;
        allocatedCount = 0;

        students = new Student[totalStudents];
        batches = new Batch[totalBatches];

        cout << "\nMemory allocated for " << totalStudents << " students and "
             << totalBatches << " batches.\n";
    }

    void inputStudents() {
        cout << "\nEnter student details (roll number and name):\n";
        for (int i = 0; i < totalStudents; i++) {
            int roll;
            string name;

            cout << "Student " << i + 1 << ": ";
            cin >> roll >> name;

            if (cin.fail() || roll <= 0) {
                throw invalid_argument("Invalid roll number.");
            }

            for (int j = 0; j < i; j++) {
                if (students[j].roll == roll) {
                    throw invalid_argument("Duplicate roll number found.");
                }
            }

            students[i] = Student(roll, name);
        }
    }

    void inputBatches() {
        cout << "\nEnter capacity of each batch:\n";
        for (int i = 0; i < totalBatches; i++) {
            int cap;
            cout << "Batch " << i + 1 << " capacity: ";
            cin >> cap;

            if (cin.fail()) {
                throw invalid_argument("Capacity must be a number.");
            }
            batches[i].setBatch(i + 1, cap);
        }
    }

    void sortStudents() {
        for (int i = 0; i < totalStudents - 1; i++) {
            for (int j = 0; j < totalStudents - i - 1; j++) {
                if (students[j].roll > students[j + 1].roll) {
                    Student temp = students[j];
                    students[j] = students[j + 1];
                    students[j + 1] = temp;
                }
            }
        }
    }

    void allocate() {
        sortStudents();

        int b = 0;
        for (int i = 0; i < totalStudents; i++) {
            while (b < totalBatches && batches[b].isFull()) {
                b++;
            }

            if (b == totalBatches) {
                break;
            }
            batches[b].addStudent(students[i]);
            allocatedCount++;
        }
    }

    void displaySchedule() {
        cout << "\n========== PRACTICAL EXAM LAB SCHEDULE ==========";
        for (int i = 0; i < totalBatches; i++) {
            batches[i].display();
        }
    }

    void displayUnallocated() {
        int left = totalStudents - allocatedCount;

        cout << "\n============== ALLOCATION SUMMARY ==============\n";
        cout << "Total students : " << totalStudents << "\n";
        cout << "Allocated      : " << allocatedCount << "\n";
        cout << "Unallocated    : " << left << "\n";

        if (left > 0) {
            cout << "\nUnallocated students:\n";
            for (int i = allocatedCount; i < totalStudents; i++) {
                cout << "Roll " << students[i].roll << " - " << students[i].name << "\n";
            }
        } else {
            cout << "All students are allocated.\n";
        }
    }

    ~PracticalPlanner() {
        delete[] batches;
        delete[] students;
        cout << "\nMemory freed successfully.\n";
    }
};

int main() {
    int ns, nb;

    cout << "====== Practical Exam Batch Allocation ======\n";

    try {
        cout << "Enter number of students: ";
        cin >> ns;
        cout << "Enter number of batches : ";
        cin >> nb;

        if (cin.fail()) {
            throw invalid_argument("Counts must be numbers.");
        }

        PracticalPlanner planner(ns, nb);

        planner.inputStudents();
        planner.inputBatches();
        planner.allocate();
        planner.displaySchedule();
        planner.displayUnallocated();
    }
    catch (invalid_argument &e) {
        cout << "\nError: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
