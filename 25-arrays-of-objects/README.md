# Program 25: Arrays of Objects

## Objective
Store several `Student` objects in a plain array and process them with loops: display all, find the highest marks, compute the average, count passes, and search by roll number.

## Concepts demonstrated
- Array of objects (`Student list[5]`)
- Default constructor needed for arrays of objects
- Passing an array of objects to functions (`const Student list[]`)
- `const` member functions
- Linear search, finding a maximum, and an average
- Rejecting duplicate roll numbers

## Language and requirements
C++, compiled with `g++`. No extra libraries.

## How to run
```
g++ main.cpp -o main
./main
```

## Sample run
```
How many students (1-5)? 3

--- Student 1 ---
Enter name: Ali Khan
Enter roll number: 12
Enter marks (0-100): 78.5

--- Student 2 ---
Enter name: Sara
Enter roll number: 7
Enter marks (0-100): 41

--- Student 3 ---
Enter name: Bilal
Enter roll number: 20
Enter marks (0-100): 90

===== All students =====
Roll 12 | Ali Khan | Marks 78.5 | Pass
Roll 7 | Sara | Marks 41 | Fail
Roll 20 | Bilal | Marks 90 | Pass

Highest marks: Bilal (90)
Average marks: 69.8333
Passed: 2 of 3

Search roll number: 7
Roll 7 | Sara | Marks 41 | Fail
```

## Notes
- The array holds at most 5 students (`MAX_STUDENTS`).
- If two students have the same marks, the first one entered counts as the highest.
- If the input ends early, the program exits with code 1.

## What I learned
An array of objects is a row of objects made from one class. I reach each one with `list[i]`.

To make an array of objects, the class needs a default constructor, because the objects are created without values.

I loop only up to `count`, the number of filled slots, so I never read empty slots.

A function that only reads the array takes `const Student list[]` and uses only const member functions.

Searching goes through the array one object at a time and returns the index, or -1 if nothing matches.
