#include <iostream>
#include "DoublyLinkedList.h"

int main() {
    DoublyLinkedList<int> list;
    std::cout << "=== Week 1: DoublyLinkedList Skeleton Test ===\n";

    list.insertHead(20);
    list.insertHead(10);
    list.insertTail(30);

    list.displayForward();
    list.displayBackward();

    return 0;
}