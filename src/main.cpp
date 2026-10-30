#include "stack.h"
#include <iostream>
#include <stdexcept>
#include <cassert>
#include <string>

int main() {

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

    return 0;
}