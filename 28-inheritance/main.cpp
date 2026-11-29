#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Person {
protected:
    string name;
    int age;

public:
    Person(string name, int age) {
        if (name.empty()) {
            name = "Unknown";
        }
        if (age < 0 || age > 120) {
            age = 0;
        }
        this->name = name;
        this->age = age;
        cout << "[Person created ] " << this->name << endl;
    }

    ~Person() {
        cout << "[Person destroyed] " << name << endl;
    }

    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    void display() const {
        cout << "Name: " << name << " | Age: " << age << endl;
    }
};

class Student : public Person {
private:
    int rollNo;
    double marks;

public:
    Student(string name, int age, int rollNo, double marks) : Person(name, age) {
        if (rollNo <= 0) {
            rollNo = 1;
        }
        if (marks < 0 || marks > 100) {
            marks = 0;
        }
        this->rollNo = rollNo;
        this->marks = marks;
        cout << "[Student created] " << this->name << endl;
    }

    ~Student() {
        cout << "[Student destroyed] " << name << endl;
    }

    bool hasPassed() const {
        return marks >= 50;
    }

    void display() const {
        Person::display();
        cout << "Roll No: " << rollNo << " | Marks: " << marks
             << " | " << (hasPassed() ? "Pass" : "Fail") << endl;
    }
};

class Teacher : public Person {
private:
    string subject;
    int experience;

public:
    Teacher(string name, int age, string subject, int experience) : Person(name, age) {
        if (subject.empty()) {
            subject = "Unknown";
        }
        if (experience < 0 || experience > 50) {
            experience = 0;
        }
        this->subject = subject;
        this->experience = experience;
        cout << "[Teacher created] " << this->name << endl;
    }

    ~Teacher() {
        cout << "[Teacher destroyed] " << name << endl;
    }

    void display() const {
        Person::display();
        cout << "Subject: " << subject << " | Experience: "
             << experience << " years" << endl;
    }
};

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
    cout << "--- Student ---" << endl;
    string sName = readText("Name: ");
    int sAge = readInt("Age: ");
    int roll = readInt("Roll number: ");
    double marks = readDouble("Marks (0-100): ");

    cout << "\n--- Teacher ---" << endl;
    string tName = readText("Name: ");
    int tAge = readInt("Age: ");
    string subject = readText("Subject: ");
    int years = readInt("Years of experience: ");

    cout << "\nCreating objects:" << endl;
    Student s(sName, sAge, roll, marks);
    Teacher t(tName, tAge, subject, years);

    cout << "\nStudent details:" << endl;
    s.display();
    cout << "\nTeacher details:" << endl;
    t.display();

    cout << "\nFunctions inherited from Person:" << endl;
    cout << s.getName() << " is " << s.getAge() << " years old." << endl;
    cout << t.getName() << " is " << t.getAge() << " years old." << endl;

    cout << "\nmain ends" << endl;
    return 0;
}
