
#include<iostream>

using namespace std;

template <typename T>
class MaxHeap;

template <typename T>
class Node {

private:

    T value;

public:

    explicit Node(T value) : value(value) {}

    friend class MaxHeap<T>;

};

template <typename T>
class MaxHeap {

private:

    Node<T>** heap = nullptr;
    int length = 0;
    int capacity = 10;

    void heapify_up(int index) {

        while (index > 0) {

            int parent = (index - 1) / 2;

            if (heap[parent]->value >= heap[index]->value) {

                break;
            }

            swap(heap[parent], heap[index]);

            index = parent;

        }

    }

    void heapify_down(int index) {

        while (true) {

            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < length && heap[left]->value > heap[largest]->value) {

                largest = left;
            }

            if (right < length && heap[right]->value > heap[largest]->value) {

                largest = right;
            }

            if (largest == index) {

                break;
            }

            swap(heap[index], heap[largest]);

            index = largest;

        }

    }

    void resize() {

        capacity *= 2;

        Node<T>** newHeap = new Node<T>*[capacity];

        for (int i = 0; i < length; i++) {

            newHeap[i] = heap[i];

        }

        delete[] heap;

        heap = newHeap;

    }

public:

    MaxHeap() {

        heap = new Node<T>*[capacity];
    }

    MaxHeap(const MaxHeap&) = delete;

    int heap_size() const {

        return length;
    }

    bool is_empty() const {

        return length == 0;
    }

    void display() const {

        for (int i = 0; i < length; i++) {

            cout << heap[i]->value << " ";

        }

        cout << endl;
    }

    void insert(T value) {

        if (length == capacity) {

            resize();
        }

        heap[length] = new Node<T>(value);

        heapify_up(length);

        length++;

    }

    bool pop() {

        if (length == 0) {

            return false;
        }

        Node<T>* temp = heap[0];

        heap[0] = heap[length - 1];

        length--;

        delete temp;

        if (length > 0) {

            heapify_down(0);
        }

        return true;
    }

    bool peek(T& value) const {

        if (length == 0) {

            return false;
        }

        value = heap[0]->value;

        return true;
    }

    ~MaxHeap() {

        for (int i = 0; i < length; i++) {

            delete heap[i];

        }

        delete[] heap;
    }

};
