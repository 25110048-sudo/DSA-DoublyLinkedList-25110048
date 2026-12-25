#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <stdexcept>


template <typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;

    explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

    // Vô hiệu hóa copy constructor và toán tử gán để tránh lỗi shallow copy (trùng vùng nhớ)
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    // Các hàm hỗ trợ đệ quy (chỉ dùng nội bộ trong class)
    Node<T>* insertAtRecHelper(Node<T>* curr, int index, const T& value);
    Node<T>* deleteAtRecHelper(Node<T>* curr, int index);
    Node<T>* reverseRecHelper(Node<T>* curr);
    void displayForwardRecHelper(Node<T>* curr) const;
    void displayBackwardRecHelper(Node<T>* curr) const;

public:
    DoublyLinkedList();
    ~DoublyLinkedList();

    // Các hàm tiện ích
    void clear();
    bool isEmpty() const;
    int size() const;
    Node<T>* getHead() const;
    Node<T>* getTail() const;

    // Các thao tác bằng vòng lặp (Iterative)
    void insertHead(const T& value);
    void insertTail(const T& value);
    void insertAt(int index, const T& value);

    void deleteHead();
    void deleteTail();
    void deleteAt(int index);

    int search(const T& value) const; // Trả về vị trí (tính từ 0), hoặc -1 nếu không tìm thấy
    void reverse();

    void displayForward() const;
    void displayBackward() const;

    // Các thao tác bằng đệ quy (Recursive)
    void insertAtRecursive(int index, const T& value);
    void deleteAtRecursive(int index);
    void reverseRecursive();
    void displayForwardRecursive() const;
    void displayBackwardRecursive() const;
};

#endif