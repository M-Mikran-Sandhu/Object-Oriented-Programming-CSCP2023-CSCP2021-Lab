# Program 29: Polymorphism, Virtual Functions and Abstract Classes

## Objective
Store different shapes (circle, rectangle, triangle) in one array of base-class pointers and call the right `area()` for each one automatically.

## Concepts demonstrated
- Abstract class (`Shape`) with pure virtual functions (`= 0`)
- Virtual functions and runtime (dynamic) binding
- Array of base-class pointers (`Shape *shapes[5]`)
- Creating objects with `new` and removing them with `delete`
- Virtual destructor
- A non-virtual function in the base class (`display`) that uses virtual ones
- Menu with `while` and `if / else if`

## Language and requirements
C++, compiled with `g++`. No extra libraries.

## How to run
```
g++ main.cpp -o main
./main
```

## Sample run
Showing the list after adding a circle (radius 5), a rectangle (4 by 3) and a triangle (base 6, height 4):
```
Choose: 4
1. Circle | Area: 78.54
2. Rectangle | Area: 12.00
3. Triangle | Area: 12.00
Total area: 102.54

1. Add circle
2. Add rectangle
3. Add triangle
4. Show all shapes
0. Exit
Choose: 0

Deleting shapes:
[Destroyed] Circle
[Destroyed] Rectangle
[Destroyed] Triangle
```
The menu is printed before every "Choose:".

## Notes
- `Shape` is abstract, so `Shape s;` does not compile. Only `Circle`, `Rectangle` and `Triangle` can be created.
- The list holds at most 5 shapes. A message appears when it is full.
- Sizes must be above 0 and up to 1000. Areas are printed with 2 decimals, so a very small shape can show `0.00`.
- Pi is the constant `3.14159`.
- If the input ends early, the program exits with code 1 without deleting the shapes.

## What I learned
An abstract class has at least one pure virtual function (`= 0`). I cannot create an object of it, but I can use a pointer to it.

A `virtual` function is chosen when the program runs, based on the real object, not on the pointer type. This is polymorphism.

One array of `Shape *` can hold circles, rectangles and triangles. A loop calls `shapes[i]->area()` and each shape calculates its own.

The base class needs a virtual destructor. Otherwise `delete` on a base pointer does not run the derived destructor.

Objects made with `new` must be removed with `delete`, so I delete every shape before the program ends.
