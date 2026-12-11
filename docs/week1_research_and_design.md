# Week 1: Research & Architectural Design Notes

## 1. Theoretical Foundation (TAOCP Vol. 1, Section 2.1)
- In Donald Knuth's TAOCP Vol. 1, Section 2.1, a doubly linked node consists of an information field (INFO / data) and two link fields: LLINK (prev) and RLINK (next).
- Unlike singly linked lists, bidirectional links allow O(1) deletion of an arbitrary node when an auxiliary pointer (cursor) to that node is already known, without traversing from head.

## 2. Node Representation Choice
- Chosen Design: Null-terminated Doubly Linked List (head = NULL, tail = NULL) augmented with an integer count variable.
- Why Null-Terminated over Sentinel (Dummy) Nodes?
  - Requirement 2 mandates both Iterative and Recursive implementations for insert, delete, reverse, and display.
  - A null-terminated structure provides a clean, natural base case (curr == NULL) for recursive functions without extra sentinel-checking logic.
  - Maintaining count guarantees O(1) time complexity for size() and enables bidirectional search optimization (starting from head if pos < count / 2, or from tail otherwise).

## 3. Target Real-World Application (Requirement 6)
- Music Playlist Manager: Models a media queue where curr tracks the active song, supporting nextTrack() (curr = curr->next), prevTrack() (curr = curr->prev), dynamic song insertion, and playlist reversal.