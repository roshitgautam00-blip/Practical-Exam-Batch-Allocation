# Practical Exam Batch Allocation

A C++ console application that organizes students into practical-exam batches according to batch capacities. Students are sorted by roll number and assigned to the available batches in that order.

## Project Overview

- **Project:** P317 - Practical Exam Batch Allocation
- **Domain:** Examination Management
- **Language:** C++
- **Program type:** Command-line application

## Features

- Accepts the total number of students and batches.
- Takes each student's roll number and name.
- Checks that roll numbers are positive and do not contain duplicates.
- Takes the capacity of each practical batch.
- Sorts students by roll number using **Bubble Sort**.
- Allocates students to batches in ascending roll-number order.
- Displays each batch's lab number, scheduled time, capacity, and student list.
- Reports students who could not be allocated because all batches were full.
- Uses dynamic memory allocation and releases allocated memory through destructors.
- Handles invalid input using C++ exceptions.

## Concepts Used

- Classes and objects (`Student`, `Batch`, and `PracticalPlanner`)
- Default and parameterized constructors
- Destructors
- Dynamic memory allocation (`new[]` and `delete[]`)
- Arrays of objects and pointers
- Bubble sort
- Exception handling (`try`, `throw`, and `catch`)

## Requirements

- A C++ compiler that supports standard C++ (for example, GCC/G++).
- A terminal or command prompt.

## How to Compile and Run

### Windows (MinGW / GCC)

```bash
g++ batch_allocation.cpp -o batch_allocation
batch_allocation.exe
```

### Linux / macOS

```bash
g++ batch_allocation.cpp -o batch_allocation
./batch_allocation
```

## Sample Input

```text
4
2
103 Aman
101 Riya
104 Karan
102 Neha
2
2
```

This example enters four students and creates two batches, each with a capacity of two.

## Sample Output

```text
====== Practical Exam Batch Allocation ======
Enter number of students: 4
Enter number of batches : 2

Memory allocated for 4 students and 2 batches.

Enter student details (roll number and name):
Student 1: 103 Aman
Student 2: 101 Riya
Student 3: 104 Karan
Student 4: 102 Neha

Enter capacity of each batch:
Batch 1 capacity: 2
Batch 2 capacity: 2

========== PRACTICAL EXAM LAB SCHEDULE ==========
----------------------------------------------
Batch 1  |  Lab 1  |  Time: 9:00 - 11:00
Capacity: 2  |  Allocated: 2
----------------------------------------------
Sr.   Roll No     Name
1     101         Riya
2     102         Neha

----------------------------------------------
Batch 2  |  Lab 2  |  Time: 11:00 - 13:00
Capacity: 2  |  Allocated: 2
----------------------------------------------
Sr.   Roll No     Name
1     103         Aman
2     104         Karan

============== ALLOCATION SUMMARY ==============
Total students : 4
Allocated      : 4
Unallocated    : 0
All students are allocated.

Memory freed successfully.
```

*The output above is a sample run; actual values depend on the input.*

## How to Use

1. Enter the total number of students.
2. Enter the total number of batches.
3. For each student, enter a roll number followed by a name.
4. Enter the capacity for each batch.
5. The program sorts students by roll number and allocates them batch by batch.
6. Review the batch-wise schedule and allocation summary.

**Input note:** The current program reads each name with `cin >> name`, so names should be entered as a single word (without spaces).

## Batch Timing

Each batch receives a two-hour slot:

```text
Start time = 9 + (Batch number - 1) * 2
End time   = Start time + 2
```

For example, Batch 1 is shown as 9:00–11:00 and Batch 2 as 11:00–13:00.

## Allocation Logic

1. Students are sorted in ascending order of roll number.
2. The program starts with the first batch.
3. Students are added until the current batch reaches its capacity.
4. Allocation then moves to the next batch.
5. If all batches are full, remaining students are reported as unallocated.

## Validation and Error Handling

The program reports an error for:
- A number of students less than or equal to zero.
- A number of batches less than or equal to zero.
- A batch capacity less than or equal to zero.
- A non-numeric count or batch capacity.
- A non-positive or non-numeric student roll number.
- Duplicate student roll numbers.

## Project Files

```text
.
├── batch_allocation.cpp
└── README.md
```

## Future Improvements

- Support full names containing spaces.
- Add file-based input and output to save student and batch records.
- Provide a menu for editing or viewing allocations.
- Improve input recovery after invalid entries.

## Author

**Roshit**
