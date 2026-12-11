# Doubly Linked List - Memory & Pointer Diagrams

## 1. Empty State vs. Multi-Node State
- Empty List:
  head ---> NULL
  tail ---> NULL
  count = 0

- 3-Node List:
         +-------+------+-------+     +-------+------+-------+     +-------+------+-------+
  NULL <-| prev  |  10  | next  |---->| prev  |  20  | next  |---->| prev  |  30  | next  |-> NULL
         +-------+------+-------+     +-------+------+-------+     +-------+------+-------+
            ^               |<-----------|               |<-----------|               ^
           head                                                                      tail
  count = 3

## 2. Pointer Rewiring During insertHead(val)
1. Allocate newNode(val)
2. newNode->next = head
3. head->prev = newNode
4. head = newNode