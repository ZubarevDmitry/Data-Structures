# Stack and Queue

C++ template implementations of Stack, Queue and MinStack.

## Implementations

- **Stack** — a LIFO data structure based on `std::vector`.
- **Queue** — a FIFO data structure implemented using a dynamically resizable circular buffer.
- **MinStack** — a stack supporting constant-time minimum retrieval using an auxiliary stack.

## Time Complexity

| Operation | Stack | Queue | MinStack |
|---|---|---|---|
| `push()` | O(1)* | O(1)* | O(1)* |
| `pop()` | O(1) | O(1) | O(1) |
| `top()` | O(1) | — | O(1) |
| `front()` | — | O(1) | — |
| `min()` | — | — | O(1) |
| `empty()` | O(1) | O(1) | O(1) |
| `size()` | O(1) | O(1) | — |

\* Amortized time complexity.

## Build and Test

Requirements: C++17 and CMake 3.16 or later.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Google Test is automatically downloaded by CMake.
