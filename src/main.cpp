#include "stack.h"
#include "queue.h"
#include "min_stack.h"
#include <iostream>
#include <stdexcept>
#include <cassert>
#include <string>

int main() {

    std::cout << "=== Testing stack ===\n";

    Stack<int> stack;

    stack.push(10);
    stack.push(20);
    stack.push(30);

    assert(stack.size() == 3);
    std::cout << "size() works correctly\n";

    assert(stack.top() == 30);
    std::cout << "top() works correctly\n";

    stack.pop();
    assert(stack.top() == 20);
    std::cout << "pop() works correctly\n";

    stack.pop();
    stack.pop();
    assert(stack.empty());
    std::cout << "empty() works correctly\n";

    bool exception_caught = false;
    try {
        stack.pop();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    exception_caught = false;
    try {
        stack.top();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    std::cout << "exceptions work correctly\n";

    Stack<std::string> stack2;

    stack2.push("Hello");
    stack2.push("World!");

    assert(stack2.top() == "World!");
    std::cout << "std::string stack works correctly\n";

    std::cout << "=== Testing queue ===\n";

    Queue<int> queue;

    queue.push(10);
    queue.push(20);
    queue.push(30);

    assert(queue.size() == 3);
    std::cout << "size() works correctly\n";

    assert(queue.front() == 10);
    std::cout << "front() works correctly\n";

    queue.pop();
    assert(queue.front() == 20);
    std::cout << "pop() works correctly\n";

    queue.push(40);
    queue.push(50);

    queue.pop();
    assert(queue.front() == 30);
    queue.pop();
    assert(queue.front() == 40);
    queue.pop();
    assert(queue.front() == 50);
    std::cout << "the algorithm preserves the order of elements\n";

    queue.pop();
    assert(queue.empty());
    std::cout << "empty() works correctly\n";

    Queue<int> queue2;

    queue2.push(10);
    queue2.push(20);
    queue2.push(30);
    queue2.push(40);

    queue2.pop();
    queue2.pop();

    queue2.push(50);
    queue2.push(60);

    assert(queue2.size() == 4);

    assert(queue2.front() == 30);
    queue2.pop();
    assert(queue2.front() == 40);
    queue2.pop();
    assert(queue2.front() == 50);
    queue2.pop();
    assert(queue2.front() == 60);
    queue2.pop();

    assert(queue2.empty());

    std::cout << "cycle buffer works correctly\n";

    Queue<int> queue3;

    queue3.push(10);
    queue3.push(20);
    queue3.push(30);
    queue3.push(40);
    queue3.pop();
    queue3.pop();
    queue3.push(50);
    queue3.push(60);
    queue3.push(70);

    assert(queue3.front() == 30);
    queue3.pop();
    assert(queue3.front() == 40);
    queue3.pop();
    assert(queue3.front() == 50);
    queue3.pop();
    assert(queue3.front() == 60);
    queue3.pop();
    assert(queue3.front() == 70);
    queue3.pop();

    assert(queue3.empty());

    std::cout << "resize() works correctly\n";

    exception_caught = false;
    try {
        queue2.pop();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    exception_caught = false;
    try {
        queue2.front();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    std::cout << "exceptions work correctly\n";

    std::cout << "=== Testing min_stack ===\n";

    MinStack<int> min_stack;

    min_stack.push(5);
    min_stack.push(3);
    min_stack.push(7);
    min_stack.push(2);
    min_stack.push(4);

    assert(min_stack.top() == 4);
    std::cout << "top() works correctly\n";

    assert(min_stack.min() == 2);
    std::cout << "min() works correctly\n";

    min_stack.pop();
    assert(min_stack.top() == 2);
    assert(min_stack.min() == 2);
    std::cout << "pop() works correctly\n";

    min_stack.pop();
    assert(min_stack.top() == 7);
    assert(min_stack.min() == 3);
    std::cout << "minimum updates correctly\n";

    min_stack.pop();
    min_stack.pop();

    assert(min_stack.top() == 5);
    assert(min_stack.min() == 5);
    std::cout << "minimum after several pops works correctly\n";

    min_stack.pop();
    assert(min_stack.empty());
    std::cout << "empty() works correctly\n";

    exception_caught = false;

    try {
        min_stack.top();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    exception_caught = false;

    try {
        min_stack.min();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    exception_caught = false;

    try {
        min_stack.pop();
    }
    catch (const std::out_of_range& e) {
        exception_caught = true;
    }
    assert(exception_caught);

    std::cout << "exceptions work correctly\n";

    MinStack<int> min_stack2;

    min_stack2.push(3);
    min_stack2.push(3);
    min_stack2.push(5);

    min_stack2.pop();
    assert(min_stack2.min() == 3);

    min_stack2.pop();
    assert(min_stack2.min() == 3);

    min_stack2.pop();
    assert(min_stack2.empty());

    std::cout << "duplicate minimums work correctly\n";

    return 0;
}