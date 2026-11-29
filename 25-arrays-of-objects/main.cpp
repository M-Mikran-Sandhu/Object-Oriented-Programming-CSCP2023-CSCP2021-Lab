#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX_STUDENTS = 5;

class Student {
private:
    string name;
    int rollNo;
    double marks;

public:

    Student() {
        name = "Unknown";
        rollNo = 0;
        marks = 0;
    }

    bool setData(string n, int r, double m) {
        if (n.empty() || r <= 0 || m < 0 || m > 100) {
            return false;
        }
        name = n;
        rollNo = r;
        marks = m;
        return true;
    }

    string getName() const {
        return name;
    }

    int getRollNo() const {
        return rollNo;
    }

    double getMarks() const {
        return marks;
    }

    bool hasPassed() const {
        return marks >= 50;
    }

    void display() const {
        cout << "Roll " << rollNo << " | " << name
             << " | Marks " << marks
             << " | " << (hasPassed() ? "Pass" : "Fail") << endl;
    }
};

bool rollExists(const Student list[], int count, int roll) {
    for (int i = 0; i < count; i++) {
        if (list[i].getRollNo() == roll) {
            return true;
        }
    }
    return false;
}

int findHighest(const Student list[], int count) {
    int best = 0;
    for (int i = 1; i < count; i++) {
        if (list[i].getMarks() > list[best].getMarks()) {
            best = i;
        }
    }
    return best;
}

double averageMarks(const Student list[], int count) {
    double total = 0;
    for (int i = 0; i < count; i++) {
        total += list[i].getMarks();
    }
    return total / count;
}

int countPassed(const Student list[], int count) {
    int passed = 0;
    for (int i = 0; i < count; i++) {
        if (list[i].hasPassed()) {
            passed++;
        }
    }
    return passed;
}

int findByRoll(const Student list[], int count, int roll) {
    for (int i = 0; i < count; i++) {
        if (list[i].getRollNo() == roll) {
            return i;
        }
    }
    return -1;
}

void stopIfInputEnded() {
    if (cin.eof()) {
        cout << "\nInput ended. Exiting." << endl;
        exit(1);
    }
}

string readText(string prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
    stopIfInputEnded();
    return text;
}

int readInt(string prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        stopIfInputEnded();
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "That is not a whole number. Try again: ";
    }
    cin.ignore(1000, '\n');
    return value;
}

double readDouble(string prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value)) {
        stopIfInputEnded();
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "That is not a number. Try again: ";
    }
    cin.ignore(1000, '\n');
    return value;
}

int main() {
    Student list[MAX_STUDENTS];

    int count = readInt("How many students (1-5)? ");
    while (count < 1 || count > MAX_STUDENTS) {
        count = readInt("Please enter a number from 1 to 5: ");
    }

    for (int i = 0; i < count; i++) {
        cout << "\n--- Student " << i + 1 << " ---" << endl;
        bool ok = false;
        while (!ok) {
            string name = readText("Enter name: ");
            int roll = readInt("Enter roll number: ");
            double marks = readDouble("Enter marks (0-100): ");

            if (rollExists(list, i, roll)) {
                cout << "Roll number already used. Enter this student again." << endl;
            } else if (!list[i].setData(name, roll, marks)) {
                cout << "Invalid data. Name must not be empty, roll number "
                     << "above 0, marks 0-100." << endl;
            } else {
                ok = true;
            }
        }
    }

    cout << "\n===== All students =====" << endl;
    for (int i = 0; i < count; i++) {
        list[i].display();
    }

    int top = findHighest(list, count);
    cout << "\nHighest marks: " << list[top].getName()
         << " (" << list[top].getMarks() << ")" << endl;
    cout << "Average marks: " << averageMarks(list, count) << endl;
    cout << "Passed: " << countPassed(list, count)
         << " of " << count << endl;

    int roll = readInt("\nSearch roll number: ");
    int found = findByRoll(list, count, roll);
    if (found == -1) {
        cout << "No student with roll number " << roll << "." << endl;
    } else {
        list[found].display();
    }

    return 0;
}
