#include "DoublyLinkedList.h"

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() : head(NULL), tail(NULL), count(0) {}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    clear();
}

template <typename T>
int DoublyLinkedList<T>::size() const {
    return count;
}

template <typename T>
bool DoublyLinkedList<T>::isEmpty() const {
    return count == 0;
}

template <typename T>
void DoublyLinkedList<T>::clear() {
    Node<T>* curr = head;
    while (curr != NULL) {
        Node<T>* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = NULL;
    tail = NULL;
    count = 0;
}

template <typename T>
void DoublyLinkedList<T>::insertHead(const T& value) {
    Node<T>* newNode = new Node<T>(value);
    if (isEmpty()) {
        head = tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    count++;
}

template <typename T>
void DoublyLinkedList<T>::insertTail(const T& value) {
    Node<T>* newNode = new Node<T>(value);
    if (isEmpty()) {
        head = tail = newNode;
    } else {
        newNode->prev = tail;
        tail->next = newNode;
        tail = newNode;
    }
    count++;
}

template <typename T>
void DoublyLinkedList<T>::displayForward() const {
    Node<T>* curr = head;
    std::cout << "Forward [size=" << count << "]: NULL <- ";
    while (curr != NULL) {
        std::cout << "[" << curr->data << "]";
        if (curr->next != NULL) std::cout << " <-> ";
        curr = curr->next;
    }
    std::cout << " -> NULL\n";
}

template <typename T>
void DoublyLinkedList<T>::displayBackward() const {
    Node<T>* curr = tail;
    std::cout << "Backward [size=" << count << "]: NULL <- ";
    while (curr != NULL) {
        std::cout << "[" << curr->data << "]";
        if (curr->prev != NULL) std::cout << " <-> ";
        curr = curr->prev;
    }
    std::cout << " -> NULL\n";
}

// Explicit template instantiations
template class DoublyLinkedList<int>;
template class DoublyLinkedList<std::string>;