# Operations on a Doubly Linked List

- Course: Data Structures and Algorithms (DASA240179E_01FIE)
- Advisor: Huynh Xuan Phung
- Student ID: 25110048
- Language & Compiler: C++ (MinGW g++ on Windows / Visual Studio Code)
- Primary Reference: Donald E. Knuth, The Art of Computer Programming (TAOCP), Vol. 1, Section 2.1 - Linked Lists.

## Repository Structure
- docs/week1_research_and_design.md: Theoretical notes from TAOCP Sec 2.1 and design rationale.
- docs/architecture_diagram.md: ASCII memory layout and pointer manipulation diagrams.
- src/DoublyLinkedList.h: Template class declarations for Node<T> and DoublyLinkedList<T>.
- src/DoublyLinkedList.cpp: Core skeleton implementation (constructor, destructor, basic insertion & traversal).
- src/main.cpp: Week 1 smoke test verifying memory allocation and pointer links.

## Build & Run Instructions
g++ -Wall -Wextra src/main.cpp src/DoublyLinkedList.cpp -o dll_week1
./dll_week1