#ifndef MIN_STACK_H
#define MIN_STACK_H

#include "stack.h"

template <typename T>
class MinStack {
private:
    Stack<T> data;  //все значения
    Stack<T> min_data;  //текущие минимумы
public:
    void push(const T& value) {
        data.push(value);
        if (min_data.empty()) {
            min_data.push(value);
        }
        else if (value <= min_data.top()) {
            min_data.push(value);
        }
    }
    void pop() {
        if (data.top() == min_data.top()) {
            min_data.pop();
        }
        data.pop();
    }
    T& top() {
        return data.top();
    }
    T& min() {
        return min_data.top();
    }
    bool empty() const {
        return data.empty();
    }
};

#endif