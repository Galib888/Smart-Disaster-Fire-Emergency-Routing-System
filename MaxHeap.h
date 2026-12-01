
#pragma once
#include <iostream>
#include <utility>

using namespace std;

template <typename T>
class MaxHeap;

template <typename T>
class MaxHeapNode {

private:

    T value;
    MaxHeapNode<T>* left = nullptr;
    MaxHeapNode<T>* right = nullptr;
    MaxHeapNode<T>* parent = nullptr;

public:

     MaxHeapNode(T value) : value(value) {}

    friend class MaxHeap<T>;

};

template <typename T>
class MaxHeap {

private:

    MaxHeapNode<T>* root = nullptr;
    int length = 0;

    MaxHeapNode<T>* get_node(int index)  {

        if (index < 1 || root == nullptr) {
            return nullptr;
        }

        MaxHeapNode<T>* temp = root;

        int mask = 1;

        while (mask <= index / 2) {
            mask *= 2;
        }

        mask /= 2;

        while (mask > 0) {

            if (index & mask) {

                temp = temp->right;

            }
            else {

                temp = temp->left;

            }

            if (temp == nullptr) {
                return nullptr;
            }

            mask /= 2;

        }

        return temp;
    }

    void heapify_up(MaxHeapNode<T>* node) {

        while (node->parent != nullptr) {

            MaxHeapNode<T>* parent = node->parent;

            if (!(parent->value < node->value)) {
                break;
            }

            swap(parent->value, node->value);

            node = parent;

        }

    }

    void heapify_down(MaxHeapNode<T>* node) {

        while (node != nullptr) {

            MaxHeapNode<T>* largest = node;

            if (node->left != nullptr &&
                largest->value < node->left->value) {

                largest = node->left;
            }

            if (node->right != nullptr &&
                largest->value < node->right->value) {

                largest = node->right;
            }

            if (largest == node) {
                break;
            }

            swap(node->value, largest->value);

            node = largest;

        }

    }

    void destroy_tree(MaxHeapNode<T>* node) {

        if (node == nullptr) {
            return;
        }

        destroy_tree(node->left);
        destroy_tree(node->right);

        delete node;

    }

public:


    int heap_size() const {

        return length;
    }

    bool is_empty() const {

        return length == 0;
    }

    void insert(T value) {

        MaxHeapNode<T>* newNode = new MaxHeapNode<T>(value);

        length++;

        if (root == nullptr) {

            root = newNode;

            return;
        }

        MaxHeapNode<T>* parent = get_node(length / 2);

        newNode->parent = parent;

        if (length % 2 == 0) {

            parent->left = newNode;

        }
        else {

            parent->right = newNode;

        }

        heapify_up(newNode);

    }

    bool pop() {

        if (root == nullptr) {
            return false;
        }

        MaxHeapNode<T>* last = get_node(length);

        if (length == 1) {

            delete root;

            root = nullptr;
            length--;

            return true;
        }

        root->value = last->value;

        MaxHeapNode<T>* parent = last->parent;

        if (parent->left == last) {

            parent->left = nullptr;

        }
        else {

            parent->right = nullptr;

        }

        delete last;

        length--;

        heapify_down(root);

        return true;
    }

    bool peek(T& value) const {

        if (root == nullptr) {
            return false;
        }

        value = root->value;

        return true;
    }

    ~MaxHeap() {

        destroy_tree(root);

    }

};
