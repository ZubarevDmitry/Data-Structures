#ifndef MIN_STACK_H
#define MIN_STACK_H

#include "stack.h"

template <typename T>
class MinStack {
private:
    Stack<T> data;  //все значения
    Stack<T> min_data;  //текущие минимумы
public:
    void push(T value) {
        bool is_min = min_data.empty() || value <= min_data.top(); 
        data.push(value);
        if (is_min) {
            try {
                min_data.push(value);
            }
            catch (...) {
                data.pop();
                throw;
            }
        }
    }
    void pop() {
        if (data.top() == min_data.top()) {
            min_data.pop();
        }
        data.pop();
    }
    const T& top() const {
        return data.top();
    }
    const T& min() const {
        return min_data.top();
    }
    bool empty() const {
        return data.empty();
    }
};

#endif
