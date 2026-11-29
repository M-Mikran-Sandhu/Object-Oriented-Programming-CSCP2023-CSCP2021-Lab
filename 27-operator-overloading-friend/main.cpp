#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Money {
private:
    int rupees;
    int paisa;

    int toPaisa() const {
        return rupees * 100 + paisa;
    }

public:
    Money() {
        rupees = 0;
        paisa = 0;
    }

    Money(int rupees, int paisa) {
        if (rupees < 0) {
            rupees = 0;
        }
        if (paisa < 0 || paisa > 99) {
            paisa = 0;
        }
        this->rupees = rupees;
        this->paisa = paisa;
    }

    Money operator+(const Money &other) const {
        int total = toPaisa() + other.toPaisa();
        return Money(total / 100, total % 100);
    }

    Money operator-(const Money &other) const {
        int total = toPaisa() - other.toPaisa();
        if (total < 0) {
            return Money();
        }
        return Money(total / 100, total % 100);
    }

    Money operator*(int times) const {
        int total = toPaisa() * times;
        return Money(total / 100, total % 100);
    }

    bool operator==(const Money &other) const {
        return toPaisa() == other.toPaisa();
    }

    bool operator<(const Money &other) const {
        return toPaisa() < other.toPaisa();
    }

    friend ostream &operator<<(ostream &out, const Money &m);
};

ostream &operator<<(ostream &out, const Money &m) {
    out << "Rs " << m.rupees << ".";
    if (m.paisa < 10) {
        out << "0";
    }
    out << m.paisa;
    return out;
}

void stopIfInputEnded() {
    if (cin.eof()) {
        cout << "\nInput ended. Exiting." << endl;
        exit(1);
    }
}

int readIntInRange(string prompt, int low, int high) {
    int value;
    cout << prompt;
    while (true) {
        while (!(cin >> value)) {
            stopIfInputEnded();
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a whole number. Try again: ";
        }
        cin.ignore(1000, '\n');
        if (value >= low && value <= high) {
            return value;
        }
        cout << "Enter a number from " << low << " to " << high << ": ";
    }
}

Money readMoney(string label) {
    cout << "\n--- " << label << " ---" << endl;
    int rupees = readIntInRange("Rupees (0-10000): ", 0, 10000);
    int paisa = readIntInRange("Paisa (0-99): ", 0, 99);
    return Money(rupees, paisa);
}

int main() {
    Money a = readMoney("First amount");
    Money b = readMoney("Second amount");
    int times = readIntInRange("\nMultiply the first amount by (1-100): ", 1, 100);

    cout << "\nFirst  : " << a << endl;
    cout << "Second : " << b << endl;
    cout << "Sum    : " << a + b << endl;
    cout << "Diff   : " << a - b << endl;
    cout << "First x " << times << " : " << a * times << endl;

    if (a == b) {
        cout << "The amounts are equal." << endl;
    } else if (a < b) {
        cout << "The first amount is smaller." << endl;
    } else {
        cout << "The first amount is larger." << endl;
    }

    return 0;
}
