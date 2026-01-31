# Arbitrary Precision Calculator (APC)

## Overview

**APC** is a command-line calculator capable of performing arithmetic operations on arbitrarily large integers that exceed standard data type limits.
It supports **addition, subtraction, multiplication, and division** of signed integers, using a **doubly linked list** to store each digit.

This project is implemented in **C** and demonstrates **custom handling of big integers** with correct sign management.

---

## Features

* Supports positive and negative integers of arbitrary length.
* Handles addition, subtraction, multiplication, and integer division.
* Maintains accurate results for very large numbers beyond `long long` limits.
* Clean memory management with dynamic allocation and proper freeing of lists.
* Pure magnitude arithmetic internally, with sign applied only at the output.

---

## Project Structure

```
APC/
│
├─ apc.h               # Header file with struct and function declarations
├─ main.c              # Main driver code
├─ addition.c          # Addition implementation
├─ subtraction.c       # Subtraction implementation
├─ multiplication.c    # Multiplication implementation
├─ division.c          # Division implementation
├─ dll.c               # Doubly linked list operations (insert, delete, remove zeros)
└─ README.md
```

---

## Data Structures

* **Doubly Linked List**: Each node stores a single digit of the number.

  * `prev` → points to the previous digit
  * `next` → points to the next digit
  * `data` → stores the numeric value of the digit

* **Sign Handling**: Only stored separately and applied after arithmetic operations.

---

## Usage

## Compile & Run

### Using `make` (Recommended)

1. Ensure you have a `Makefile` in the project folder.
2. Compile the project:

```bash
make
```

3. Run the calculator:

```bash
./apc <number1> <operator> <number2>
```

4. Clean build files:

```bash
make clean
```

---

### Using `gcc` Directly

```bash
gcc *.c -o apc
./apc <number1> <operator> <number2>
```

---

### Operators

* `+` → Addition
* `-` → Subtraction
* `*` or `x` → Multiplication
* `/` → Integer Division

### Examples

```bash
./apc 123 + 456      # 579
./apc -1000 + 999    # -1
./apc 1000 - -999    # 1999
./apc -1000 x -999   # 999000
./apc 1000 / -999    # -1
```

---

## Functions

* `digit_to_list()` – Converts string input into linked list of digits.
* `addition()` – Adds two linked lists of numbers.
* `subtraction()` – Subtracts two linked lists of numbers.
* `multiplication()` – Multiplies two linked lists.
* `division()` – Performs integer division using repeated subtraction.
* `print_list()` – Prints the number stored in a linked list.
* `free_lists()` – Frees dynamically allocated nodes.

---

## Notes

* **Memory-safe**: All dynamically allocated nodes are freed after use.
* **Sign correctness**: Signs are applied after calculation to ensure internal arithmetic remains simple.
* **Limitations**: Division is implemented via repeated subtraction; very large numbers may take longer.

---

## Author

**Gaddam Manisha**

* Trainee at Emertxe institute for Embedded Systems
* ECE Department, JCT College of Engineering and Technology
---

## License

This project is for educational purposes.
No external dependencies required.

---