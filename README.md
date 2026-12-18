# Forward List

A C++ template implementation of a singly linked list with manual memory management and forward iterators.

## Individual Task

Remove the middle element of a singly linked list in one traversal. If the number of nodes is even, remove both middle elements.

### Constraints

- Time complexity: O(n).
- Auxiliary space complexity: O(1).
- Only one traversal is allowed.
- Only a pointer to the first node is available.
- The number of nodes is unknown.
- The last node points to `nullptr`.

### Algorithm

The `remove_middle()` method uses the slow and fast pointer technique:

1. Initialize both pointers to the first node.
2. Move the slow pointer one node and the fast pointer two nodes per iteration.
3. Keep track of the two nodes preceding the slow pointer.
4. If the fast pointer reaches `nullptr`, the list contains an even number of nodes. Remove both middle nodes.
5. Otherwise, the fast pointer reaches the last node. Remove the node referenced by the slow pointer.

The empty list remains unchanged. Lists containing one or two nodes become empty.

### Examples

| Input | Output |
|---|---|
| `[]` | `[]` |
| `[1]` | `[]` |
| `[1, 2]` | `[]` |
| `[1, 2, 3]` | `[1, 3]` |
| `[1, 2, 3, 4]` | `[1, 4]` |
| `[1, 2, 3, 4, 5]` | `[1, 2, 4, 5]` |
| `[1, 2, 3, 4, 5, 6]` | `[1, 2, 5, 6]` |

### Complexity Analysis

The fast pointer advances by two nodes per iteration, so the loop performs exactly floor(n / 2) iterations. Removing one or two nodes requires constant time.

The algorithm uses four auxiliary pointers and does not allocate additional memory or calculate the list size.

- Time complexity: O(n).
- Auxiliary space complexity: O(1).

## Time Complexity of List Operations

| Operation | Complexity |
|---|---|
| `push_front()` | O(1) |
| `pop_front()` | O(1) |
| `front()` | O(1) |
| `empty()` | O(1) |
| `size()` | O(n) |
| `clear()` | O(n) |
| `insert_after()` | O(1) |
| `erase_after()` | O(1) |
| `begin()` | O(1) |
| `end()` | O(1) |
| `remove_middle()` | O(n) |

Insertion and removal require a valid iterator belonging to the list.

## Build and Test

Requirements: C++17 and CMake 3.16 or later.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Google Test is automatically downloaded by CMake.
