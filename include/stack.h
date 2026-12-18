#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>
#include <cstddef>

template <typename T>
class Stack {
    private:

        std::vector<T> data;

    public:

        void push(const T& value) {  //добавляет элемент на вершину стека (в конец вектора)
            data.push_back(value);
        }

        void pop() {  //удаляет элемент с верхушки стека (конца вектора)
            if (data.empty()) {
                throw std::out_of_range("Cannot pop from an empty stack");
            }
            data.pop_back();
        }

        T& top() { //ссылка на элемент с верхушки стека
            if (data.empty()) {
                throw std::out_of_range("Cannot get top element from an empty stack");
            }
            return data.back();
        }

        const T& top() const { //константная перегрузка для предыдущего метода
            if (data.empty()) {
                throw std::out_of_range("Cannot get top element from an empty stack");
            }
            return data.back();
        }

        bool empty() const {  //проверяет пустой ли стек
            return data.empty();
        }

        std::size_t size() const {  //возвращает размер стека
            return data.size();
        }

};

#endif