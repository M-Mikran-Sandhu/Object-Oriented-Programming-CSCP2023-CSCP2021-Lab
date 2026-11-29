#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class ScoreList {
private:
    int *scores;
    int size;

public:
    ScoreList(int size) {
        if (size < 1) {
            size = 1;
        }
        this->size = size;
        scores = new int[size];
        for (int i = 0; i < size; i++) {
            scores[i] = 0;
        }
        cout << "[Created  ] list of " << size << endl;
    }

    ScoreList(const ScoreList &other) {
        size = other.size;
        scores = new int[size];
        for (int i = 0; i < size; i++) {
            scores[i] = other.scores[i];
        }
        cout << "[Copied   ] list of " << size << endl;
    }

    ~ScoreList() {
        delete[] scores;
        cout << "[Destroyed] list of " << size << endl;
    }

    bool setScore(int index, int value) {
        if (index < 0 || index >= size || value < 0 || value > 100) {
            return false;
        }
        scores[index] = value;
        return true;
    }

    int getSize() const {
        return size;
    }

    double average() const {
        int total = 0;
        for (int i = 0; i < size; i++) {
            total += scores[i];
        }
        return static_cast<double>(total) / size;
    }

    void display() const {
        cout << "  Scores:";
        for (int i = 0; i < size; i++) {
            cout << " " << scores[i];
        }
        cout << " | Average: " << average() << endl;
    }
};

void printAverage(ScoreList list) {
    cout << "  Average inside function: " << list.average() << endl;
}

void stopIfInputEnded() {
    if (cin.eof()) {
        cout << "\nInput ended. Exiting." << endl;
        exit(1);
    }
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

void readScore(ScoreList &list, int index) {
    int value = readInt("Score " + to_string(index + 1) + " (0-100): ");
    while (!list.setScore(index, value)) {
        value = readInt("Rejected. Score must be 0-100. Try again: ");
    }
}

int main() {
    int size = readInt("How many scores (1-10)? ");
    while (size < 1 || size > 10) {
        size = readInt("Please enter a number from 1 to 10: ");
    }

    ScoreList original(size);
    for (int i = 0; i < size; i++) {
        readScore(original, i);
    }
    cout << "\nOriginal:" << endl;
    original.display();

    cout << "\nMaking a copy..." << endl;
    ScoreList copy(original);

    cout << "\nChange the first score of the copy." << endl;
    readScore(copy, 0);

    cout << "\nOriginal:" << endl;
    original.display();
    cout << "Copy:" << endl;
    copy.display();

    cout << "\nCalling a function that takes a list by value..." << endl;
    printAverage(original);

    cout << "\nA list created with new:" << endl;
    ScoreList *p = new ScoreList(2);
    p->setScore(0, 50);
    p->setScore(1, 70);
    p->display();
    delete p;

    cout << "\nmain ends" << endl;
    return 0;
}
