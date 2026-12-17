#include <iostream>
#include <cassert>
#include "DoublyLinkedList.h"

void runUnitTests() {
    DoublyLinkedList<int> list;

    // 1. Kiểm thử trường hợp biên: danh sách rỗng
    assert(list.isEmpty() && list.size() == 0);
    assert(list.getHead() == nullptr && list.getTail() == nullptr);
    assert(list.search(10) == -1);

    bool caught = false;
    try { list.deleteHead(); } catch (const std::underflow_error&) { caught = true; }
    assert(caught);

    // 2. Kiểm thử trường hợp biên: danh sách chỉ có 1 phần tử và xóa phần tử duy nhất đó
    list.insertHead(42);
    assert(list.size() == 1 && list.getHead()->data == 42 && list.getTail()->data == 42);
    list.deleteTail();
    assert(list.isEmpty() && list.getHead() == nullptr && list.getTail() == nullptr);

    // 3. Kiểm thử các thao tác lặp: insertAt, deleteAt, search, reverse
    list.insertTail(10);      // [10]
    list.insertTail(30);      // [10, 30]
    list.insertAt(1, 20);     // [10, 20, 30]
    list.insertAt(0, 5);      // [5, 10, 20, 30]
    list.insertAt(4, 40);     // [5, 10, 20, 30, 40]
    assert(list.size() == 5);
    assert(list.search(20) == 2);
    assert(list.search(99) == -1);

    list.reverse();           // [40, 30, 20, 10, 5]
    assert(list.getHead()->data == 40 && list.getTail()->data == 5);

    list.deleteAt(2);         // [40, 30, 10, 5]
    assert(list.size() == 4 && list.search(20) == -1);

    // 4. Kiểm thử vị trí ngoài phạm vi (out of range)
    caught = false;
    try { list.insertAt(10, 100); } catch (const std::out_of_range&) { caught = true; }
    assert(caught);

    // 5. Kiểm thử các thao tác đệ quy
    list.clear();
    list.insertAtRecursive(0, 10); // [10]
    list.insertAtRecursive(1, 30); // [10, 30]
    list.insertAtRecursive(1, 20); // [10, 20, 30]
    assert(list.size() == 3);
    assert(list.getHead()->data == 10 && list.getTail()->data == 30);

    list.reverseRecursive();       // [30, 20, 10]
    assert(list.getHead()->data == 30 && list.getTail()->data == 10);

    list.deleteAtRecursive(1);     // [30, 10]
    assert(list.size() == 2 && list.getHead()->data == 30 && list.getTail()->data == 10);

    list.deleteAtRecursive(1);     // [30]
    assert(list.getHead() == list.getTail() && list.getTail()->data == 30);

    list.deleteAtRecursive(0);     // []
    assert(list.isEmpty() && list.getHead() == nullptr && list.getTail() == nullptr);

    std::cout << "[PASS] All Week 2 iterative & recursive unit tests passed!\n";
}

int main() {
    runUnitTests();

    DoublyLinkedList<int> demo;
    demo.insertTail(1);
    demo.insertTail(2);
    demo.insertTail(3);
    demo.displayForward();
    demo.displayBackward();

    demo.reverseRecursive();
    std::cout << "After reverseRecursive():\n";
    demo.displayForwardRecursive();
    demo.displayBackwardRecursive();

    return 0;
}