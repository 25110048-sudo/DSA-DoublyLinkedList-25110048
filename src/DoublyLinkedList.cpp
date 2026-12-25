#include "DoublyLinkedList.h"
#include "Song.h"


template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() {
    clear();
}

template <typename T>
void DoublyLinkedList<T>::clear() {
    Node<T>* curr = head;
    while (curr != nullptr) {
        Node<T>* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
bool DoublyLinkedList<T>::isEmpty() const {
    return count == 0;
}

template <typename T>
int DoublyLinkedList<T>::size() const {
    return count;
}

template <typename T>
Node<T>* DoublyLinkedList<T>::getHead() const {
    return head;
}

template <typename T>
Node<T>* DoublyLinkedList<T>::getTail() const {
    return tail;
}

// ==================== CÁC THAO TÁC LẶP (ITERATIVE) ====================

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
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count++;
}

template <typename T>
void DoublyLinkedList<T>::insertAt(int index, const T& value) {
    if (index < 0 || index > count) {
        throw std::out_of_range("insertAt: index out of range");
    }
    if (index == 0) {
        insertHead(value);
        return;
    }
    if (index == count) {
        insertTail(value);
        return;
    }

    Node<T>* curr = head;
    for (int i = 0; i < index - 1; ++i) {
        curr = curr->next;
    }

    Node<T>* newNode = new Node<T>(value);
    newNode->next = curr->next;
    newNode->prev = curr;
    curr->next->prev = newNode;
    curr->next = newNode;
    count++;
}

template <typename T>
void DoublyLinkedList<T>::deleteHead() {
    if (isEmpty()) {
        throw std::underflow_error("deleteHead: list is empty");
    }
    Node<T>* temp = head;
    if (head == tail) {
        head = tail = nullptr;
    } else {
        head = head->next;
        head->prev = nullptr;
    }
    delete temp;
    count--;
}

template <typename T>
void DoublyLinkedList<T>::deleteTail() {
    if (isEmpty()) {
        throw std::underflow_error("deleteTail: list is empty");
    }
    Node<T>* temp = tail;
    if (head == tail) {
        head = tail = nullptr;
    } else {
        tail = tail->prev;
        tail->next = nullptr;
    }
    delete temp;
    count--;
}

template <typename T>
void DoublyLinkedList<T>::deleteAt(int index) {
    if (index < 0 || index >= count) {
        throw std::out_of_range("deleteAt: index out of range");
    }
    if (index == 0) {
        deleteHead();
        return;
    }
    if (index == count - 1) {
        deleteTail();
        return;
    }

    Node<T>* curr = head;
    for (int i = 0; i < index; ++i) {
        curr = curr->next;
    }

    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;
    delete curr;
    count--;
}

template <typename T>
int DoublyLinkedList<T>::search(const T& value) const {
    Node<T>* curr = head;
    int idx = 0;
    while (curr != nullptr) {
        if (curr->data == value) {
            return idx;
        }
        curr = curr->next;
        idx++;
    }
    return -1;
}

template <typename T>
void DoublyLinkedList<T>::reverse() {
    if (count <= 1) return;

    Node<T>* curr = head;
    Node<T>* temp = nullptr;
    while (curr != nullptr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev; // Di chuyển sang node tiếp theo của danh sách ban đầu
    }

    // Hoán đổi con trỏ head và tail
    temp = head;
    head = tail;
    tail = temp;
}

template <typename T>
void DoublyLinkedList<T>::displayForward() const {
    Node<T>* curr = head;
    std::cout << "Forward [size=" << count << "]: NULL <-> ";
    while (curr != nullptr) {
        std::cout << curr->data << " <-> ";
        curr = curr->next;
    }
    std::cout << "NULL\n";
}

template <typename T>
void DoublyLinkedList<T>::displayBackward() const {
    Node<T>* curr = tail;
    std::cout << "Backward [size=" << count << "]: NULL <-> ";
    while (curr != nullptr) {
        std::cout << curr->data << " <-> ";
        curr = curr->prev;
    }
    std::cout << "NULL\n";
}

// ==================== CÁC THAO TÁC ĐỆ QUY (RECURSIVE) ====================

template <typename T>
Node<T>* DoublyLinkedList<T>::insertAtRecHelper(Node<T>* curr, int index, const T& value) {
    if (index == 0) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = curr;
        if (curr != nullptr) {
            curr->prev = newNode;
        } else {
            tail = newNode; // Chèn vào cuối danh sách
        }
        count++;
        return newNode;
    }
    Node<T>* nextNode = insertAtRecHelper(curr->next, index - 1, value);
    curr->next = nextNode;
    if (nextNode != nullptr) {
        nextNode->prev = curr;
    }
    return curr;
}

template <typename T>
void DoublyLinkedList<T>::insertAtRecursive(int index, const T& value) {
    if (index < 0 || index > count) {
        throw std::out_of_range("insertAtRecursive: index out of range");
    }
    head = insertAtRecHelper(head, index, value);
    if (head != nullptr) {
        head->prev = nullptr;
    }
}

template <typename T>
Node<T>* DoublyLinkedList<T>::deleteAtRecHelper(Node<T>* curr, int index) {
    if (index == 0) {
        Node<T>* nextNode = curr->next;
        if (nextNode != nullptr) {
            nextNode->prev = curr->prev;
        } else {
            tail = curr->prev; // Xóa node cuối (tail)
        }
        delete curr;
        count--;
        return nextNode;
    }
    Node<T>* updatedNext = deleteAtRecHelper(curr->next, index - 1);
    curr->next = updatedNext;
    if (updatedNext != nullptr) {
        updatedNext->prev = curr;
    }
    return curr;
}

template <typename T>
void DoublyLinkedList<T>::deleteAtRecursive(int index) {
    if (index < 0 || index >= count) {
        throw std::out_of_range("deleteAtRecursive: index out of range");
    }
    head = deleteAtRecHelper(head, index);
    if (head != nullptr) {
        head->prev = nullptr;
    }
}

template <typename T>
Node<T>* DoublyLinkedList<T>::reverseRecHelper(Node<T>* curr) {
    if (curr == nullptr) return nullptr;

    // Hoán đổi con trỏ prev và next của node hiện tại
    Node<T>* temp = curr->prev;
    curr->prev = curr->next;
    curr->next = temp;

    // Sau khi hoán đổi, curr->prev chính là node tiếp theo của danh sách ban đầu
    if (curr->prev == nullptr) {
        return curr; // Tìm thấy node head mới
    }
    return reverseRecHelper(curr->prev);
}

template <typename T>
void DoublyLinkedList<T>::reverseRecursive() {
    if (count <= 1) return;
    tail = head;
    head = reverseRecHelper(head);
}

template <typename T>
void DoublyLinkedList<T>::displayForwardRecHelper(Node<T>* curr) const {
    if (curr == nullptr) {
        std::cout << "NULL\n";
        return;
    }
    std::cout << curr->data << " <-> ";
    displayForwardRecHelper(curr->next);
}

template <typename T>
void DoublyLinkedList<T>::displayForwardRecursive() const {
    std::cout << "Forward (Rec) [size=" << count << "]: NULL <-> ";
    displayForwardRecHelper(head);
}

template <typename T>
void DoublyLinkedList<T>::displayBackwardRecHelper(Node<T>* curr) const {
    if (curr == nullptr) {
        std::cout << "NULL\n";
        return;
    }
    std::cout << curr->data << " <-> ";
    displayBackwardRecHelper(curr->prev);
}

template <typename T>
void DoublyLinkedList<T>::displayBackwardRecursive() const {
    std::cout << "Backward (Rec) [size=" << count << "]: NULL <-> ";
    displayBackwardRecHelper(tail);
}

// Khởi tạo tường minh template cho kiểu int
template class DoublyLinkedList<int>;
template class DoublyLinkedList<Song>;