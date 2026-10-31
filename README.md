# Lab 3 - Stack and Queue

This project contains implementations of Stack, Queue and MinStack in C++.

## Stack
Stack is implemented using `std::vector`.

It supports:
- push
- pop
- top
- empty
- size

## Queue
Queue is implemented using a circular buffer.

It starts with a capacity of 4 and doubles its size when it becomes full.

It supports:
- push
- pop
- front
- empty
- size

## MinStack
MinStack uses two Stack objects to store elements and minimum values.

It supports:
- push
- pop
- top
- min
- empty

All main operations take O(1) time on average. Push operations may occasionally take more time because of resizing.

## Build

The project uses CMake and C++17.

```powershell
cmake -S . -B build
cmake --build build
```

Run the program on Windows:

```powershell
.\build\ads_lab3.exe
```

The `main.cpp` file contains tests for all three structures.