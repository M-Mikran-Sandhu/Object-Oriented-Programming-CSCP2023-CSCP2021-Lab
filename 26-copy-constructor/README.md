# Program 26: Copy Constructor and Dynamic Objects

## Objective
Show why a class that owns memory created with `new` needs its own copy constructor and destructor, and how a deep copy keeps two objects separate.

## Concepts demonstrated
- Dynamic array inside a class (`new int[size]`, `delete[]`)
- Destructor that frees memory
- Copy constructor and deep copy
- Copy made when an object is passed by value
- Object created with `new` and removed with `delete`
- `const` reference parameter

## Language and requirements
C++, compiled with `g++`. No extra libraries.

## How to run
```
g++ main.cpp -o main
./main
```

## Sample run
```
How many scores (1-10)? 3
[Created  ] list of 3
Score 1 (0-100): 80
Score 2 (0-100): 60
Score 3 (0-100): 90

Original:
  Scores: 80 60 90 | Average: 76.6667

Making a copy...
[Copied   ] list of 3

Change the first score of the copy.
Score 1 (0-100): 100

Original:
  Scores: 80 60 90 | Average: 76.6667
Copy:
  Scores: 100 60 90 | Average: 83.3333

Calling a function that takes a list by value...
[Copied   ] list of 3
  Average inside function: 76.6667
[Destroyed] list of 3

A list created with new:
[Created  ] list of 2
  Scores: 50 70 | Average: 60
[Destroyed] list of 2

main ends
[Destroyed] list of 3
[Destroyed] list of 3
```

## Notes
- Without the copy constructor, copying shares one array and the program crashes with a double free when both objects are destroyed.
- Copying with `=` after both objects exist (`b = a;`) is not handled here, because that needs the assignment operator, which is a separate topic.
- If the input ends early, the program exits with code 1.

## What I learned
A class that holds a pointer to memory made with `new` must free it in the destructor with `delete[]`.

The default copy only copies the pointer, so both objects share the same memory and delete it twice.

A copy constructor makes new memory and copies the values. This is a deep copy.

The copy constructor also runs when I pass an object to a function by value.

An object made with `new` stays alive until I call `delete`, and `delete` runs its destructor.
