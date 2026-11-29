#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX_SHAPES = 5;
const double PI = 3.14159;

class Shape {
public:
    virtual ~Shape() {
    }

    virtual double area() const = 0;
    virtual string getName() const = 0;

    void display() const {
        cout << getName() << " | Area: " << area() << endl;
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double radius) {
        if (radius <= 0) {
            radius = 1;
        }
        this->radius = radius;
    }

    ~Circle() {
        cout << "[Destroyed] Circle" << endl;
    }

    double area() const {
        return PI * radius * radius;
    }

    string getName() const {
        return "Circle";
    }
};

class Rectangle : public Shape {
private:
    double width;
    double height;

public:
    Rectangle(double width, double height) {
        if (width <= 0) {
            width = 1;
        }
        if (height <= 0) {
            height = 1;
        }
        this->width = width;
        this->height = height;
    }

    ~Rectangle() {
        cout << "[Destroyed] Rectangle" << endl;
    }

    double area() const {
        return width * height;
    }

    string getName() const {
        return "Rectangle";
    }
};

class Triangle : public Shape {
private:
    double base;
    double height;

public:
    Triangle(double base, double height) {
        if (base <= 0) {
            base = 1;
        }
        if (height <= 0) {
            height = 1;
        }
        this->base = base;
        this->height = height;
    }

    ~Triangle() {
        cout << "[Destroyed] Triangle" << endl;
    }

    double area() const {
        return 0.5 * base * height;
    }

    string getName() const {
        return "Triangle";
    }
};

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

double readSize(string prompt) {
    double value;
    cout << prompt;
    while (true) {
        while (!(cin >> value)) {
            stopIfInputEnded();
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a number. Try again: ";
        }
        cin.ignore(1000, '\n');
        if (value > 0 && value <= 1000) {
            return value;
        }
        cout << "Enter a number above 0 and up to 1000: ";
    }
}

void showAll(Shape *shapes[], int count) {
    if (count == 0) {
        cout << "No shapes yet." << endl;
        return;
    }
    double total = 0;
    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". ";
        shapes[i]->display();
        total += shapes[i]->area();
    }
    cout << "Total area: " << total << endl;
}

int main() {
    cout << fixed;
    cout.precision(2);

    Shape *shapes[MAX_SHAPES];
    int count = 0;
    int choice = -1;

    while (choice != 0) {
        cout << "\n1. Add circle" << endl;
        cout << "2. Add rectangle" << endl;
        cout << "3. Add triangle" << endl;
        cout << "4. Show all shapes" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Choose: ");

        if (choice >= 1 && choice <= 3 && count == MAX_SHAPES) {
            cout << "The list is full (" << MAX_SHAPES << " shapes)." << endl;
        } else if (choice == 1) {
            double r = readSize("Radius: ");
            shapes[count++] = new Circle(r);
        } else if (choice == 2) {
            double w = readSize("Width: ");
            double h = readSize("Height: ");
            shapes[count++] = new Rectangle(w, h);
        } else if (choice == 3) {
            double b = readSize("Base: ");
            double h = readSize("Height: ");
            shapes[count++] = new Triangle(b, h);
        } else if (choice == 4) {
            showAll(shapes, count);
        } else if (choice != 0) {
            cout << "Please choose 0 to 4." << endl;
        }
    }

    cout << "\nDeleting shapes:" << endl;
    for (int i = 0; i < count; i++) {
        delete shapes[i];
    }
    return 0;
}
