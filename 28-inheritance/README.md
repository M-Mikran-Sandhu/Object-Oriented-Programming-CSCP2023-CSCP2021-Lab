# Program 28: Inheritance

## Objective
Show how a derived class reuses a base class: `Student` and `Teacher` both inherit the common data and functions of `Person` and add their own.

## Concepts demonstrated
- Base class and derived classes (`class Student : public Person`)
- `protected` members that derived classes can use
- Calling the base constructor from a derived constructor (`: Person(name, age)`)
- Order of constructors and destructors in inheritance
- Redefining `display()` in a derived class and calling `Person::display()`
- Using inherited functions (`getName`, `getAge`) on derived objects

## Language and requirements
C++, compiled with `g++`. No extra libraries.

## How to run
```
g++ main.cpp -o main
./main
```

## Sample run
```
--- Student ---
Name: Ali Khan
Age: 20
Roll number: 12
Marks (0-100): 78.5

--- Teacher ---
Name: Mr Ahmed
Age: 40
Subject: Physics
Years of experience: 15

Creating objects:
[Person created ] Ali Khan
[Student created] Ali Khan
[Person created ] Mr Ahmed
[Teacher created] Mr Ahmed

Student details:
Name: Ali Khan | Age: 20
Roll No: 12 | Marks: 78.5 | Pass

Teacher details:
Name: Mr Ahmed | Age: 40
Subject: Physics | Experience: 15 years

Functions inherited from Person:
Ali Khan is 20 years old.
Mr Ahmed is 40 years old.

main ends
[Teacher destroyed] Mr Ahmed
[Person destroyed] Mr Ahmed
[Student destroyed] Ali Khan
[Person destroyed] Ali Khan
```

## Notes
- The base part is built first, then the derived part. Destruction happens in the reverse order.
- Invalid values (empty name, age outside 0 to 120, roll number 0 or below, marks outside 0 to 100, empty subject, experience outside 0 to 50) are replaced with safe values inside the constructors.
- Each class has its own `display()`. Calling it on a `Student` or `Teacher` object uses that class's version.
- If the input ends early, the program exits with code 1.

## What I learned
Inheritance lets a derived class reuse the data and functions of a base class. `class Student : public Person` means a Student is a Person with extra things.

`protected` members are hidden from outside code but can be used by derived classes. Private members of the base class cannot.

A derived constructor must call the base constructor, written as `: Person(name, age)`. The base part is always built first.

Destructors run in the opposite order: the derived part first, then the base part.

A derived class can write its own `display()` and still call the base one with `Person::display()`.
