# DSA Assignment 3 — Emergency Ambulance Dispatch System

- **Student Name:** Abdul Basit
- **Roll Number:** F24-0939
- **Section:** A
- **University:** University of Haripur, Department of Information Technology
- **Course:** Data Structures and Algorithms
- **Assignment:** 3

## Project Description

A menu-driven C++ program that simulates an Emergency Ambulance Dispatch
System. Patient requests are stored as records (record ID, patient name,
pickup area, emergency type and priority level) and processed using data
structures implemented manually in C++. No STL containers
(`std::queue`, `std::deque`, `std::list`, `std::map`, `std::set`,
`std::priority_queue`, `std::unordered_map`) and no built-in sort/search
functions are used for the required operations.

Every time the program runs it displays an identification banner with the
student name, roll number, and the system date and time retrieved
automatically from the computer clock.

## Personalized Parameters

Roll number F24-0939 gives **RR = 39**, **T = 3**, **U = 9**.

- Assigned system (U = 9): Emergency Ambulance Dispatch System
- Number of records: N = 8 + (39 mod 5) = 8 + 4 = **12**
- Record IDs: 3901, 3902, ..., 3912
- Priority(k) = ((k × (U + 2) + T) mod 3) + 1, giving priorities for
  k = 1..12: 3, 2, 1, 3, 2, 1, 3, 2, 1, 3, 2, 1
- VIP record ID: 3999 (priority 1)
- Existing search ID: 3904, because (39 mod 12) + 1 = 4
- Missing search ID: 3900

## Implemented Data Structures and Operations

1. **Queue using a singly linked list** — `enqueue()`, `dequeue()`,
   `front()`, `isEmpty()`, `display()` (FIFO). All 12 records are inserted,
   displayed, the first three are dequeued one at a time showing front, rear
   and size after each, and dequeue on an empty queue is demonstrated.
2. **Priority Queue using a sorted singly linked list** — records are kept in
   ascending priority order (priority 1 first). Insertion is stable, so
   records with equal priority are served in arrival order. The queue is
   displayed after every insertion and all records are served one at a time.
3. **Deque using a doubly linked list** — `insertFront()`, `insertRear()`,
   `deleteFront()`, `deleteRear()`, `display()`. All 12 records are inserted
   at the rear, the VIP record 3999 is inserted at the front, the most recent
   original record is deleted from the rear, and insertion/deletion at both
   ends is demonstrated with the deque displayed after every operation.
4. **Searching** — Linear Search and Binary Search (both implemented
   manually) for the existing ID 3904 and the missing ID 3900, with
   comparison counts; binary search also shows low, mid and high at every
   iteration. Sorting is done with a manually implemented selection sort.

The menu also has an **AUTO-DEMO** option (option 5) that runs every
required practical sequence in order.

## How to Compile and Run

### Linux / macOS (g++)

```sh
g++ -std=c++17 -Wall -Wextra -o Assignment3 Source_Code/Assignment3.cpp
./Assignment3
```

### Windows (MinGW g++)

```bat
g++ -std=c++17 -Wall -Wextra -o Assignment3.exe Source_Code\Assignment3.cpp
Assignment3.exe
```

### Windows (Visual Studio)

Open `Source_Code\Assignment3.cpp` in Visual Studio, build the project
(Ctrl+Shift+B) and run it (Ctrl+F5).

After the program starts, choose menu option **5** for the auto-demo, or
options 1–4 to run each part separately. Choose **0** to exit.

## Repository Structure

```text
DSA-Assignment-3-F24-0939/
|-- README.md
|-- Source_Code/
|   |-- Assignment3.cpp
|-- Screenshots/
|   |-- Part1_Queue/
|   |-- Part2_PriorityQueue/
|   |-- Part3_Deque/
|   |-- Part4_Searching/
|-- Report/
    |-- Assignment3_Report.pdf
```
