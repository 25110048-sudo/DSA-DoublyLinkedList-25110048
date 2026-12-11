#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;

    explicit Node(const T& value) : data(value), prev(NULL), next(NULL) {}
};

template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    // Prevent shallow copying
    DoublyLinkedList(const DoublyLinkedList&);
    DoublyLinkedList& operator=(const DoublyLinkedList&);

    // Recursive helper signatures (to be implemented in Week 2)
    Node<T>* insertAtRecHelper(Node<T>* curr, int pos, const T& value);
    Node<T>* deleteAtRecHelper(Node<T>* curr, int pos);
    Node<T>* reverseRecHelper(Node<T>* curr);
    void displayForwardRecHelper(Node<T>* curr) const;
    void displayBackwardRecHelper(Node<T>* curr) const;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    // Capacity & Inspection
    int size() const;
    bool isEmpty() const;
    void clear();

    // Iterative Operations (Production Variant)
    void insertHead(const T& value);
    void insertTail(const T& value);
    void insertAt(int pos, const T& value);

    void deleteHead();
    void deleteTail();
    void deleteAt(int pos);

    int search(const T& value) const;
    void reverse();
    void displayForward() const;
    void displayBackward() const;

    // Recursive Operations (Comparative Variant)
    void insertAtRecursive(int pos, const T& value);
    void deleteAtRecursive(int pos);
    void reverseRecursive();
    void displayForwardRecursive() const;
    void displayBackwardRecursive() const;
};

#endif // DOUBLY_LINKED_LIST_H