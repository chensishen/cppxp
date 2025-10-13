#include <iostream>
#include <algorithm>
#include<stdexcept>
using namespace std;

template<typename T, int size>
class Array {
private:
    T data[size];

public:
    void set(int index, T value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }
        data[index] = value;
    }

    T get(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of range");
        }
        return data[index];
    }

    void sort() {
        std::sort(data, data + size);
    }

    T max() const {
        T maxValue = data[0];
        for (int i = 1; i < size; i++) {
            if (data[i] > maxValue) {
                maxValue = data[i];
            }
        }
        return maxValue;
    }

    T sum() const {
        T total = 0;
        for (int i = 0; i < size; i++) {
            total += data[i];
        }
        return total;
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

template<typename T>
class Queue {
private:
    static const int capacity = 10;
    T data[capacity];
    int front, rear, count;

public:
    Queue() : front(0), rear(0), count(0) {
    }

    void enqueue(T value) {
        if (isFull()) {
            throw std::overflow_error("The queue is full");
        }
        data[rear] = value;
        rear = (rear + 1) % capacity;
        count++;
    }

    T dequeue() {
        if (isEmpty()) {
            throw std::underflow_error("The queue is empty");
        }
        T value = data[front];
        front = (front + 1) % capacity;
        count--;
        return value;
    }

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == capacity;
    }

    void print() const {
        if (isEmpty()) {
            std::cout << "Queue is empty." << std::endl;
            return;
        }

        std::cout << "Queue (front -> rear): ";
        int idx = front;
        for (int i = 0; i < count; i++) {
            std::cout << data[idx] << " ";
            idx = (idx + 1) % capacity;
        }
        std::cout << std::endl;
    }
};

int main() {
    Array<int, 5> arr;
    arr.set(0, 5);
    arr.set(1, 3);
    arr.set(2, 8);
    arr.set(3, 1);
    arr.set(4, 6);

    std::cout << "Original array: ";
    arr.print();

    arr.sort();
    std::cout << "After sorting: ";
    arr.print();

    std::cout << "max: " << arr.max() << "\n";
    std::cout << "sum: " << arr.sum() << "\n";

    Queue<int> q;
    try {
        for (int i = 1; i <= 10; ++i) {
            q.enqueue(i);
        }
        std::cout << "10 elements to join the team: ";
        q.print();
        q.enqueue(11);
    } catch (const std::exception &e) {
        cout << "error: " << e.what() << "\n";
    }
    try {
        for (int i = 0; i < 10; ++i) {
            std::cout << "dequeue: " << q.dequeue() << "\n";
        }
        q.dequeue();
    } catch (const std::exception &e) {
        cout << "error: " << e.what() << "\n";
    }
    return 0;
}
