#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include "DoublyLinkedList.h"

typedef std::chrono::steady_clock Clock;

static double elapsedUs(Clock::time_point start, Clock::time_point end) {
    return std::chrono::duration<double, std::micro>(end - start).count();
}

static void populateList(DoublyLinkedList<int>& list, int n) {
    list.clear();
    for (int i = 0; i < n; ++i) {
        list.insertTail(i);
    }
}

static double benchInsertHeadPerOpUs(int n) {
    DoublyLinkedList<int> list;
    Clock::time_point start = Clock::now();
    for (int i = 0; i < n; ++i) {
        list.insertHead(i);
    }
    Clock::time_point end = Clock::now();
    return elapsedUs(start, end) / static_cast<double>(n);
}

static double benchInsertTailPerOpUs(int n) {
    DoublyLinkedList<int> list;
    Clock::time_point start = Clock::now();
    for (int i = 0; i < n; ++i) {
        list.insertTail(i);
    }
    Clock::time_point end = Clock::now();
    return elapsedUs(start, end) / static_cast<double>(n);
}

static double benchSearchMissUs(int n, int trials, volatile int& sink) {
    DoublyLinkedList<int> list;
    populateList(list, n);
    int target = n + 100;
    Clock::time_point start = Clock::now();
    for (int t = 0; t < trials; ++t) {
        sink += list.search(target);
    }
    Clock::time_point end = Clock::now();
    return elapsedUs(start, end) / static_cast<double>(trials);
}

static double benchInsertAtMidUs(int n, bool recursive, int batch) {
    DoublyLinkedList<int> list;
    populateList(list, n);
    int mid = n / 2;
    Clock::time_point start = Clock::now();
    for (int i = 0; i < batch; ++i) {
        if (recursive) {
            list.insertAtRecursive(mid, -1 - i);
        } else {
            list.insertAt(mid, -1 - i);
        }
    }
    Clock::time_point end = Clock::now();
    return elapsedUs(start, end) / static_cast<double>(batch);
}

static double benchDeleteAtMidUs(int n, bool recursive, int batch) {
    DoublyLinkedList<int> list;
    populateList(list, n);
    Clock::time_point start = Clock::now();
    for (int i = 0; i < batch; ++i) {
        int mid = (n - i) / 2;
        if (recursive) {
            list.deleteAtRecursive(mid);
        } else {
            list.deleteAt(mid);
        }
    }
    Clock::time_point end = Clock::now();
    return elapsedUs(start, end) / static_cast<double>(batch);
}

static double benchReverseUs(int n, bool recursive, int trials) {
    DoublyLinkedList<int> list;
    populateList(list, n);
    Clock::time_point start = Clock::now();
    for (int t = 0; t < trials; ++t) {
        if (recursive) {
            list.reverseRecursive();
        } else {
            list.reverse();
        }
    }
    Clock::time_point end = Clock::now();
    return elapsedUs(start, end) / static_cast<double>(trials);
}

int main() {
    volatile int sink = 0;
    std::cout << std::fixed << std::setprecision(3);

    std::cout << "=== DOUBLY LINKED LIST BENCHMARK (C++11 / steady_clock) ===\n";
    std::cout << "Units: microseconds per operation (us/op)\n\n";

    std::cout << "[1] ITERATIVE SCALABILITY\n";
    std::cout << std::left
              << std::setw(8) << "N"
              << std::setw(14) << "insHead(us)"
              << std::setw(14) << "insTail(us)"
              << std::setw(14) << "insMid(us)"
              << std::setw(14) << "search(us)"
              << std::setw(14) << "revIter(us)"
              << "\n";

    const int scaleSizes[] = {1000, 5000, 10000, 20000};
    const int scaleCount = static_cast<int>(sizeof(scaleSizes) / sizeof(scaleSizes[0]));

    for (int i = 0; i < scaleCount; ++i) {
        int n = scaleSizes[i];
        int trials = (n <= 5000) ? 20 : 10;
        double ih = benchInsertHeadPerOpUs(n);
        double it = benchInsertTailPerOpUs(n);
        double im = benchInsertAtMidUs(n, false, trials);
        double sr = benchSearchMissUs(n, trials, sink);
        double rv = benchReverseUs(n, false, trials);

        std::cout << std::left
                  << std::setw(8) << n
                  << std::setw(14) << ih
                  << std::setw(14) << it
                  << std::setw(14) << im
                  << std::setw(14) << sr
                  << std::setw(14) << rv
                  << "\n";
    }

    std::cout << "\n[2] ITERATIVE VS RECURSIVE (SAFE STACK RANGE)\n";
    std::cout << std::left
              << std::setw(7) << "N"
              << std::setw(12) << "insIt(us)"
              << std::setw(12) << "insRec(us)"
              << std::setw(12) << "delIt(us)"
              << std::setw(12) << "delRec(us)"
              << std::setw(12) << "revIt(us)"
              << std::setw(12) << "revRec(us)"
              << "\n";

    const int recSizes[] = {100, 500, 1000, 2000, 4000};
    const int recCount = static_cast<int>(sizeof(recSizes) / sizeof(recSizes[0]));

    std::cout << "\n";
    for (int i = 0; i < recCount; ++i) {
        int n = recSizes[i];
        int batch = (n < 500) ? 10 : 30;
        int revTrials = (n <= 1000) ? 20 : 10;

        double insIt = benchInsertAtMidUs(n, false, batch);
        double insRec = benchInsertAtMidUs(n, true, batch);
        double delIt = benchDeleteAtMidUs(n, false, batch);
        double delRec = benchDeleteAtMidUs(n, true, batch);
        double revIt = benchReverseUs(n, false, revTrials);
        double revRec = benchReverseUs(n, true, revTrials);

        std::cout << std::left
                  << std::setw(7) << n
                  << std::setw(12) << insIt
                  << std::setw(12) << insRec
                  << std::setw(12) << delIt
                  << std::setw(12) << delRec
                  << std::setw(12) << revIt
                  << std::setw(12) << revRec
                  << "\n";
    }

    std::cout << "\n[CSV] N,insIt_us,insRec_us,delIt_us,delRec_us,revIt_us,revRec_us\n";
    for (int i = 0; i < recCount; ++i) {
        int n = recSizes[i];
        int batch = (n < 500) ? 10 : 30;
        int revTrials = (n <= 1000) ? 20 : 10;
        std::cout << n << ","
                  << benchInsertAtMidUs(n, false, batch) << ","
                  << benchInsertAtMidUs(n, true, batch) << ","
                  << benchDeleteAtMidUs(n, false, batch) << ","
                  << benchDeleteAtMidUs(n, true, batch) << ","
                  << benchReverseUs(n, false, revTrials) << ","
                  << benchReverseUs(n, true, revTrials) << "\n";
    }

    std::cout << "\n[DONE] Benchmark completed (sink=" << sink << ").\n";
    return 0;
}