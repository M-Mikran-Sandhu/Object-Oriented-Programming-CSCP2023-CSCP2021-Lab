# Program 27: Operator Overloading and Friend Functions

## Objective
Make a `Money` class that works with the normal operators (`+`, `-`, `*`, `==`, `<`) and prints with `<<`, using operator overloading and a friend function.

## Concepts demonstrated
- Operator overloading as member functions (`+`, `-`, `*`, `==`, `<`)
- Friend function (`operator<<`) that can read private members
- Returning a new object from an operator
- `const` member functions and `const` reference parameters
- A private helper function (`toPaisa`)
- Input range checking

## Language and requirements
C++, compiled with `g++`. No extra libraries.

## How to run
```
g++ main.cpp -o main
./main
```

## Sample run
```
--- First amount ---
Rupees (0-10000): 12
Paisa (0-99): 50

--- Second amount ---
Rupees (0-10000): 3
Paisa (0-99): 7

Multiply the first amount by (1-100): 75

First  : Rs 12.50
Second : Rs 3.07
Sum    : Rs 15.57
Diff   : Rs 9.43
First x 75 : Rs 937.50
The first amount is larger.
```

## Notes
- Money is stored as rupees and paisa (100 paisa = 1 rupee). Calculations are done in paisa, so carrying is automatic.
- If the first amount is smaller, the difference is `Rs 0.00`, because this class does not allow negative money.
- Amounts are limited to Rs 10000.99 and the multiplier to 100, so the numbers never overflow an `int`.
- If the input ends early, the program exits with code 1.

## What I learned
Operator overloading lets my own class use operators like `+` and `==`. The operator is just a function named `operator+`.

`a + b` means `a.operator+(b)`. It returns a new object and does not change `a` or `b`.

A friend function is not a member, but it can read private data. I used it for `operator<<` so I can write `cout << money`.

`operator<<` must be a non-member, because the `cout` is on the left side. That is why it is a friend.

Calculating in paisa and then splitting back into rupees and paisa is simpler than carrying by hand.
