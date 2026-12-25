#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
#include "DoublyLinkedList.h"

// Hàm kiểm tra bất biến con trỏ (Pointer Invariants) và đối chiếu với std::vector
template <typename T>
void verifyInvariants(const DoublyLinkedList<T>& list, const std::vector<T>& expected) {
    assert(list.size() == static_cast<int>(expected.size()));
    assert(list.isEmpty() == expected.empty());

    if (expected.empty()) {
        assert(list.getHead() == nullptr);
        assert(list.getTail() == nullptr);
        return;
    }

    assert(list.getHead() != nullptr);
    assert(list.getTail() != nullptr);
    assert(list.getHead()->prev == nullptr);
    assert(list.getTail()->next == nullptr);

    // Duyệt xuôi và kiểm tra liên kết hai chiều prev/next
    Node<T>* curr = list.getHead();
    Node<T>* lastNode = nullptr;
    int forwardCount = 0;
    while (curr != nullptr) {
        assert(forwardCount < static_cast<int>(expected.size()));
        assert(curr->data == expected[forwardCount]);
        if (curr->prev != nullptr) {
            assert(curr->prev->next == curr);
        } else {
            assert(curr == list.getHead());
        }
        if (curr->next != nullptr) {
            assert(curr->next->prev == curr);
        } else {
            assert(curr == list.getTail());
        }
        lastNode = curr;
        curr = curr->next;
        forwardCount++;
    }
    assert(forwardCount == static_cast<int>(expected.size()));
    assert(lastNode == list.getTail());

    // Duyệt ngược để đảm bảo đối xứng hoàn toàn
    curr = list.getTail();
    int backwardIndex = static_cast<int>(expected.size()) - 1;
    while (curr != nullptr) {
        assert(backwardIndex >= 0);
        assert(curr->data == expected[backwardIndex]);
        curr = curr->prev;
        backwardIndex--;
    }
    assert(backwardIndex == -1);
}

void reportPass(const char* id, const char* desc) {
    std::cout << "[PASS] " << id << ": " << desc << "\n";
}

void runUnitTests() {
    std::cout << "=== RUNNING 24 UNIT TEST CASES ===\n";

    // T01: Trạng thái khởi tạo danh sách rỗng
    {
        DoublyLinkedList<int> list;
        verifyInvariants(list, std::vector<int>());
        reportPass("T01", "Empty list initial invariants");
    }
    // T02: search trên danh sách rỗng trả về -1
    {
        DoublyLinkedList<int> list;
        assert(list.search(10) == -1);
        reportPass("T02", "Search on empty list returns -1");
    }
    // T03: deleteHead trên danh sách rỗng ném underflow_error
    {
        DoublyLinkedList<int> list;
        bool caught = false;
        try { list.deleteHead(); } catch (const std::underflow_error&) { caught = true; }
        assert(caught);
        verifyInvariants(list, std::vector<int>());
        reportPass("T03", "deleteHead on empty list throws underflow_error");
    }
    // T04: deleteTail trên danh sách rỗng ném underflow_error
    {
        DoublyLinkedList<int> list;
        bool caught = false;
        try { list.deleteTail(); } catch (const std::underflow_error&) { caught = true; }
        assert(caught);
        verifyInvariants(list, std::vector<int>());
        reportPass("T04", "deleteTail on empty list throws underflow_error");
    }
    // T05: deleteAt(0) trên danh sách rỗng ném out_of_range
    {
        DoublyLinkedList<int> list;
        bool caught = false;
        try { list.deleteAt(0); } catch (const std::out_of_range&) { caught = true; }
        assert(caught);
        reportPass("T05", "deleteAt on empty list throws out_of_range");
    }
    // T06: deleteAtRecursive(0) trên danh sách rỗng ném out_of_range
    {
        DoublyLinkedList<int> list;
        bool caught = false;
        try { list.deleteAtRecursive(0); } catch (const std::out_of_range&) { caught = true; }
        assert(caught);
        reportPass("T06", "deleteAtRecursive on empty list throws out_of_range");
    }
    // T07: reverse & reverseRecursive trên danh sách rỗng
    {
        DoublyLinkedList<int> list;
        list.reverse();
        verifyInvariants(list, std::vector<int>());
        list.reverseRecursive();
        verifyInvariants(list, std::vector<int>());
        reportPass("T07", "Reverse (iter/rec) on empty list");
    }
    // T08: insertHead vào danh sách rỗng (head == tail)
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        list.insertHead(42);
        exp.push_back(42);
        assert(list.getHead() == list.getTail());
        verifyInvariants(list, exp);
        reportPass("T08", "insertHead on empty list creates single node");
    }
    // T09: insertTail vào danh sách rỗng (head == tail)
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        list.insertTail(99);
        exp.push_back(99);
        assert(list.getHead() == list.getTail());
        verifyInvariants(list, exp);
        reportPass("T09", "insertTail on empty list creates single node");
    }
    // T10: deleteHead xóa phần tử duy nhất
    {
        DoublyLinkedList<int> list;
        list.insertHead(7);
        list.deleteHead();
        verifyInvariants(list, std::vector<int>());
        reportPass("T10", "deleteHead removes sole node");
    }
    // T11: deleteTail xóa phần tử duy nhất
    {
        DoublyLinkedList<int> list;
        list.insertTail(7);
        list.deleteTail();
        verifyInvariants(list, std::vector<int>());
        reportPass("T11", "deleteTail removes sole node");
    }
    // T12: reverse & reverseRecursive trên danh sách 1 phần tử
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp(1, 55);
        list.insertHead(55);
        list.reverse();
        verifyInvariants(list, exp);
        list.reverseRecursive();
        verifyInvariants(list, exp);
        reportPass("T12", "Reverse (iter/rec) on single-node list");
    }
    // T13: Nhiều lần insertHead liên tiếp
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        for (int v = 1; v <= 5; ++v) {
            list.insertHead(v);
            exp.insert(exp.begin(), v);
            verifyInvariants(list, exp);
        }
        reportPass("T13", "Multiple insertHead preserve reverse order");
    }
    // T14: Nhiều lần insertTail liên tiếp
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        for (int v = 1; v <= 5; ++v) {
            list.insertTail(v);
            exp.push_back(v);
            verifyInvariants(list, exp);
        }
        reportPass("T14", "Multiple insertTail preserve insertion order");
    }
    // T15: insertAt tại đầu (0), giữa và cuối (size)
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        list.insertAt(0, 20); exp.insert(exp.begin() + 0, 20);
        list.insertAt(0, 10); exp.insert(exp.begin() + 0, 10);
        list.insertAt(2, 40); exp.insert(exp.begin() + 2, 40);
        list.insertAt(2, 30); exp.insert(exp.begin() + 2, 30);
        verifyInvariants(list, exp);
        reportPass("T15", "insertAt at head, middle, and tail");
    }
    // T16: insertAt ngoài phạm vi (-1 và size+1)
    {
        DoublyLinkedList<int> list;
        list.insertTail(1);
        bool caughtNeg = false, caughtHigh = false;
        try { list.insertAt(-1, 5); } catch (const std::out_of_range&) { caughtNeg = true; }
        try { list.insertAt(2, 5); } catch (const std::out_of_range&) { caughtHigh = true; }
        assert(caughtNeg && caughtHigh);
        reportPass("T16", "insertAt out-of-range throws out_of_range");
    }
    // T17: deleteAt tại giữa, cuối và đầu
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        for (int v = 10; v <= 40; v += 10) { list.insertTail(v); exp.push_back(v); }
        list.deleteAt(1); exp.erase(exp.begin() + 1); // [10, 30, 40]
        verifyInvariants(list, exp);
        list.deleteAt(2); exp.erase(exp.begin() + 2); // [10, 30]
        verifyInvariants(list, exp);
        list.deleteAt(0); exp.erase(exp.begin() + 0); // [30]
        verifyInvariants(list, exp);
        reportPass("T17", "deleteAt at middle, tail, and head");
    }
    // T18: deleteAt ngoài phạm vi (-1 và size)
    {
        DoublyLinkedList<int> list;
        list.insertTail(1);
        bool caughtNeg = false, caughtHigh = false;
        try { list.deleteAt(-1); } catch (const std::out_of_range&) { caughtNeg = true; }
        try { list.deleteAt(1); } catch (const std::out_of_range&) { caughtHigh = true; }
        assert(caughtNeg && caughtHigh);
        reportPass("T18", "deleteAt out-of-range throws out_of_range");
    }
    // T19: search ở đầu, giữa, cuối, phần tử trùng và không tồn tại
    {
        DoublyLinkedList<int> list;
        list.insertTail(10);
        list.insertTail(20);
        list.insertTail(10);
        list.insertTail(30);
        assert(list.search(10) == 0);
        assert(list.search(20) == 1);
        assert(list.search(30) == 3);
        assert(list.search(99) == -1);
        reportPass("T19", "search head, middle, tail, duplicate, and missing");
    }
    // T20: reverse lặp và đảo ngược 2 lần quay về ban đầu
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        for (int v = 1; v <= 5; ++v) { list.insertTail(v); exp.push_back(v); }
        list.reverse();
        std::reverse(exp.begin(), exp.end());
        verifyInvariants(list, exp);
        list.reverse();
        std::reverse(exp.begin(), exp.end());
        verifyInvariants(list, exp);
        reportPass("T20", "Iterative reverse and double-reverse restore");
    }
    // T21: insertAtRecursive tại đầu, giữa, cuối và bắt ngoại lệ
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        list.insertAtRecursive(0, 20); exp.insert(exp.begin(), 20);
        list.insertAtRecursive(0, 10); exp.insert(exp.begin(), 10);
        list.insertAtRecursive(2, 40); exp.insert(exp.begin() + 2, 40);
        list.insertAtRecursive(2, 30); exp.insert(exp.begin() + 2, 30);
        verifyInvariants(list, exp);
        bool caught = false;
        try { list.insertAtRecursive(5, 99); } catch (const std::out_of_range&) { caught = true; }
        assert(caught);
        reportPass("T21", "insertAtRecursive positions and out-of-range check");
    }
    // T22: deleteAtRecursive xóa tới rỗng và bắt ngoại lệ
    {
        DoublyLinkedList<int> list;
        std::vector<int> exp;
        for (int v = 1; v <= 4; ++v) { list.insertTail(v); exp.push_back(v); }
        list.deleteAtRecursive(1); exp.erase(exp.begin() + 1); // [1, 3, 4]
        verifyInvariants(list, exp);
        list.deleteAtRecursive(2); exp.erase(exp.begin() + 2); // [1, 3]
        verifyInvariants(list, exp);
        list.deleteAtRecursive(0); exp.erase(exp.begin() + 0); // [3]
        verifyInvariants(list, exp);
        list.deleteAtRecursive(0); exp.erase(exp.begin() + 0); // []
        verifyInvariants(list, exp);
        bool caught = false;
        try { list.deleteAtRecursive(0); } catch (const std::out_of_range&) { caught = true; }
        assert(caught);
        reportPass("T22", "deleteAtRecursive to empty and out-of-range check");
    }
    // T23: reverseRecursive trên danh sách số lẻ & chẵn phần tử
    {
        DoublyLinkedList<int> oddList;
        std::vector<int> oddExp;
        for (int v = 1; v <= 3; ++v) { oddList.insertTail(v); oddExp.push_back(v); }
        oddList.reverseRecursive();
        std::reverse(oddExp.begin(), oddExp.end());
        verifyInvariants(oddList, oddExp);

        DoublyLinkedList<int> evenList;
        std::vector<int> evenExp;
        for (int v = 1; v <= 4; ++v) { evenList.insertTail(v); evenExp.push_back(v); }
        evenList.reverseRecursive();
        std::reverse(evenExp.begin(), evenExp.end());
        verifyInvariants(evenList, evenExp);
        reportPass("T23", "reverseRecursive on odd and even length lists");
    }
    // T24: clear giải phóng và cho phép tái sử dụng danh sách
    {
        DoublyLinkedList<int> list;
        for (int v = 1; v <= 5; ++v) list.insertTail(v);
        list.clear();
        verifyInvariants(list, std::vector<int>());
        list.insertTail(100);
        verifyInvariants(list, std::vector<int>(1, 100));
        reportPass("T24", "clear resets list cleanly and supports reuse");
    }

    std::cout << "=> 24/24 UNIT TESTS PASSED!\n\n";
}

void runStressTest() {
    const unsigned int SEED = 25110048;
    const int TOTAL_OPS = 1000;
    const int MAX_RECURSIVE_SIZE = 300; // Giới hạn độ sâu đệ quy an toàn trên mọi môi trường

    std::mt19937 rng(SEED);
    std::uniform_int_distribution<int> opDist(0, 9);
    std::uniform_int_distribution<int> valDist(-1000, 1000);

    DoublyLinkedList<int> list;
    std::vector<int> expected;
    int maxSizeReached = 0;
    int insertOps = 0, deleteOps = 0, searchOps = 0, reverseOps = 0, recOps = 0;

    std::cout << "=== RUNNING RANDOMIZED STRESS TEST ===\n";
    std::cout << "Fixed seed: " << SEED << " | Total operations: " << TOTAL_OPS << "\n";

    for (int step = 0; step < TOTAL_OPS; ++step) {
        int op = opDist(rng);
        int val = valDist(rng);

        switch (op) {
            case 0: // insertHead
                list.insertHead(val);
                expected.insert(expected.begin(), val);
                insertOps++;
                break;
            case 1: // insertTail
                list.insertTail(val);
                expected.push_back(val);
                insertOps++;
                break;
            case 2: { // insertAt
                std::uniform_int_distribution<int> idxDist(0, static_cast<int>(expected.size()));
                int idx = idxDist(rng);
                list.insertAt(idx, val);
                expected.insert(expected.begin() + idx, val);
                insertOps++;
                break;
            }
            case 3: { // insertAtRecursive
                std::uniform_int_distribution<int> idxDist(0, static_cast<int>(expected.size()));
                int idx = idxDist(rng);
                if (list.size() <= MAX_RECURSIVE_SIZE) {
                    list.insertAtRecursive(idx, val);
                    recOps++;
                } else {
                    list.insertAt(idx, val);
                }
                expected.insert(expected.begin() + idx, val);
                insertOps++;
                break;
            }
            case 4: // deleteHead
                if (!expected.empty()) {
                    list.deleteHead();
                    expected.erase(expected.begin());
                    deleteOps++;
                }
                break;
            case 5: // deleteTail
                if (!expected.empty()) {
                    list.deleteTail();
                    expected.pop_back();
                    deleteOps++;
                }
                break;
            case 6: // deleteAt
                if (!expected.empty()) {
                    std::uniform_int_distribution<int> idxDist(0, static_cast<int>(expected.size()) - 1);
                    int idx = idxDist(rng);
                    list.deleteAt(idx);
                    expected.erase(expected.begin() + idx);
                    deleteOps++;
                }
                break;
            case 7: // deleteAtRecursive
                if (!expected.empty()) {
                    std::uniform_int_distribution<int> idxDist(0, static_cast<int>(expected.size()) - 1);
                    int idx = idxDist(rng);
                    if (list.size() <= MAX_RECURSIVE_SIZE) {
                        list.deleteAtRecursive(idx);
                        recOps++;
                    } else {
                        list.deleteAt(idx);
                    }
                    expected.erase(expected.begin() + idx);
                    deleteOps++;
                }
                break;
            case 8: { // search
                int target = val;
                if (!expected.empty() && (step % 2 == 0)) {
                    std::uniform_int_distribution<int> idxDist(0, static_cast<int>(expected.size()) - 1);
                    target = expected[idxDist(rng)];
                }
                int expectedIdx = -1;
                for (size_t k = 0; k < expected.size(); ++k) {
                    if (expected[k] == target) {
                        expectedIdx = static_cast<int>(k);
                        break;
                    }
                }
                assert(list.search(target) == expectedIdx);
                searchOps++;
                break;
            }
            case 9: // reverse / reverseRecursive
                if (list.size() <= MAX_RECURSIVE_SIZE && (step % 2 == 0)) {
                    list.reverseRecursive();
                    recOps++;
                } else {
                    list.reverse();
                }
                std::reverse(expected.begin(), expected.end());
                reverseOps++;
                break;
        }

        if (list.size() > maxSizeReached) {
            maxSizeReached = list.size();
        }
        verifyInvariants(list, expected);
    }

    std::cout << "[PASS] Stress test completed with 0 invariant violations!\n";
    std::cout << "  Insert ops: " << insertOps << " | Delete ops: " << deleteOps
              << " | Search ops: " << searchOps << " | Reverse ops: " << reverseOps << "\n";
    std::cout << "  Recursive ops executed: " << recOps
              << " | Final size: " << list.size()
              << " | Max size reached: " << maxSizeReached << "\n";
}

int main() {
    runUnitTests();
    runStressTest();
    return 0;
}