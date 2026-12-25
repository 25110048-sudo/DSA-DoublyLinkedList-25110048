# Operations on a Doubly Linked List (DASA240179E_01FIE)

- Student: Tran Huy Nhat (25110048)
- Advisor: Huynh Xuan Phung

## Repository Structure
- `docs/` - Theoretical research notes (TAOCP Vol. 1, Sec. 2.1) and pointer diagrams
- `src/` - Template Doubly Linked List implementation (`DoublyLinkedList.h`, `DoublyLinkedList.cpp`) and unit test driver (`main.cpp`)
- `evidence/` - Saved runtime test outputs

## Current Features (Week 2)
- Iterative operations: `insertHead`, `insertTail`, `insertAt`, `deleteHead`, `deleteTail`, `deleteAt`, `search`, `reverse`, `displayForward`, `displayBackward`
- Recursive operations: `insertAtRecursive`, `deleteAtRecursive`, `reverseRecursive`, `displayForwardRecursive`, `displayBackwardRecursive`
- Exception handling (`std::out_of_range`, `std::underflow_error`) and 18 assertion-based edge-case tests

## Build & Run (MinGW GCC 4.9.2 / C++11)
```bash
g++ -std=c++11 -Wall -Wextra src/main.cpp src/DoublyLinkedList.cpp -o dll_week2
./dll_week2