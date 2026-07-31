#ifndef STAK_H
#define STAK_H

#include <iostream>

template <typename T>
struct list {
    T data;
    list* next;
};

template <typename T>
void push(list<T>*& head, T val) {
    list<T>* newNode = new list<T>;
    newNode->data = val;
    newNode->next = head;
    head = newNode;
}

template <typename T>
bool isEmpty(list<T>* head) {
    return head == nullptr;
}

template <typename T>
T top(list<T>* head) {
    if (isEmpty(head)) {
        std::cerr << "Стек пуст!" << std::endl;
        exit(1);
    }
    return head->data;
}

template <typename T>
T pop(list<T>*& head) {
    if (isEmpty(head)) {
        std::cerr << "Стек пуст!" << std::endl;
        exit(1);
    }
    list<T>* temp = head;
    T val = head->data;
    head = head->next;
    delete temp;
    return val;
}

#endif // STAK_H
