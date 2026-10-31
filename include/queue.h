#ifndef QUEUE_H
#define QUEUE_H

#include <vector>
#include <stdexcept>
#include <cstddef>

template <typename T>
class Queue {
    private:
        std::vector<T> data;
        std::size_t head = 0; //индекс первого элемента в очереди
        std::size_t tail = 0; //индекс следующей свободной позиции
        std::size_t count = 0; //кол-во элементов в очереди
        void resize() {
            std::vector<T> new_data(data.size() * 2);
            for (std::size_t i = 0; i < count; i++) {
                new_data[i] = data[(head + i) % data.size()];
            }
            data = new_data;
            head = 0;
            tail = count;
        } //увеличение массива при заполнении
    public:
        Queue() : data(4) {}

        void push(const T& value) {
            if (count == data.size()) {
                resize();
            }
            data[tail] = value;
            tail = (tail + 1) % data.size();
            count++;
        } //добавление элемента в конец очереди
        void pop() {
            if (count == 0) {
                throw std::out_of_range("The queue is empty. Cannot pop");
            }
            head = (head + 1) % data.size();
            count--;
        } //удалить первый элемент
        T& front() {
            if (count == 0) {
                throw std::out_of_range("The queue is empty. Cannot get the first element");
            }
            return data[head];
        } //получить ссылку на первый элемент
        const T& front() const {
            if (count == 0) {
                throw std::out_of_range("The queue is empty. Cannot get the first element");
            }
            return data[head];
        } //получить константную ссылку на первый элемент, метод константный
        bool empty() const {
            return (count == 0);
        } //проверка: пуста ли очередь?
        std::size_t size() const {
            return count;
        } //получить кол-во элементов в очереди
};

#endif 