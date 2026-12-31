# Final Technical Report: Operations on a Doubly Linked List

- **Course:** Data Structures and Algorithms (`DASA240179E_01FIE`)
- **Student:** Tran Huy Nhat (`25110048`)
- **Advisor:** Huynh Xuan Phung
- **Repository:** `https://github.com/25110048-sudo/DSA-DoublyLinkedList-25110048`
- **Toolchain & Environment:** MinGW GCC 4.9.2 (`-std=c++11 -Wall -Wextra`, `-O2` for benchmarks), VS Code, OnlineGDB

---

## 1. Executive Summary & Project Scope
This project designs, implements, verifies, and benchmarks a generic C++11 `DoublyLinkedList<T>` template supporting both iterative and recursive operations, applied to a console-based **Music Playlist Manager** (`DoublyLinkedList<Song>`). Across Weeks 1–4, the deliverable progressed from theoretical study and initial scaffolding to full unit/stress testing (24 unit tests + 1,000-op randomized stress test with 0 invariant violations), an end-to-end application demo, and empirical scalability/recursion benchmarks.

## 2. Architecture, Pointer Invariants & Template Design
- **Core Structure (`src/DoublyLinkedList.h`, `src/DoublyLinkedList.cpp`):** Maintains bidirectional nodes containing `data`, `prev`, and `next` pointers, alongside list-level `head`, `tail`, and `size` metadata.
- **Bidirectional Pointer Invariants (checked via `verifyInvariants()`):**
  - If `size == 0`, then `head == nullptr` and `tail == nullptr`.
  - If `size == 1`, then `head == tail`, `head->prev == nullptr`, and `tail->next == nullptr`.
  - If `size > 1`, then `head->prev == nullptr`, `tail->next == nullptr`, every forward link matches its backward link (`curr->next->prev == curr`), traversing forward from `head` reaches `tail` in exactly `size` nodes, and traversing backward from `tail` reaches `head` in exactly `size` nodes.
- **Application Reuse (`src/Song.h`, `src/MusicPlaylist.h`, `src/MusicPlaylist.cpp`, `src/playlist_demo.cpp`):** Instantiates `DoublyLinkedList<Song>` via explicit template instantiation (`template class DoublyLinkedList<Song>;`) inside `src/DoublyLinkedList.cpp`, keeping `.h`/`.cpp` separation compatible with MinGW GCC 4.9.2 and compiling with `-Isrc`.

## 3. Asymptotic Complexity Analysis (Iterative vs. Recursive)

| Operation | Iterative Time | Iterative Aux. Space | Recursive Time | Recursive Aux. Space |
| --- | --- | --- | --- | --- |
| `insertHead` / `insertTail` | $O(1)$ | $O(1)$ | N/A | N/A |
| `insertAt(idx)` | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ call stack |
| `deleteAt(idx)` | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ call stack |
| `search(value)` | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ call stack |
| `reverse()` | $O(n)$ | $O(1)$ | $O(n)$ | $O(n)$ (or $O(1)$ if TCO applies) |

*(Note: Recursion introduces call-frame overhead and stack-overflow risk for very large $n$, whereas iterative loops use constant stack memory regardless of list length.)*

## 4. Theoretical Comparison (`TAOCP Vol. 1, Sec. 2.1`)
- Within Donald Knuth's *The Art of Computer Programming*, Vol. 1, Sec. 2.1 introduces foundational linear/linked allocation principles (developed further for doubly linked allocation in Sec. 2.2.5).
- **Doubly Linked List vs. Singly Linked List:** Storing an additional `prev` pointer per node increases per-element memory overhead by one pointer width, yet enables direct $O(1)$ backward traversal and $O(1)$ removal or predecessor lookup once a node pointer is known (e.g., removing the active song or playing previous/next tracks in `MusicPlaylist`).
- **Null-Terminated `head`/`tail` vs. Circular Sentinel Node:** This implementation uses explicit `head`/`tail` pointers terminated by `nullptr` rather than a dummy sentinel node. Null-terminated ends save one dummy allocation and keep `size == 0` checks intuitive, at the cost of handling empty, single-node, head, and tail boundary cases explicitly—which `tests/test_dll.cpp` guards against via `T01–T24`.

## 5. Verification Summary (Weeks 2–3)
- **Week 2 Output (`evidence/week2_test_output.txt`):** Verified forward/backward traversal and `reverseRecursive()` on `[1, 2, 3]`, restored to 6 complete lines in commit `4e7acab`.
- **Week 3 Unit & Stress Test Suite (`tests/test_dll.cpp`, `evidence/week3_test_output.txt`):**
  - Passed **24/24 unit tests (`T01–T24`)** covering empty/single-node boundaries, insertion, deletion, search, and reversal with `verifyInvariants()`.
  - Completed a **1,000-iteration fixed-seed (`25110048`) randomized stress test** cross-checked against `std::vector<int>` with **0 invariant violations**: 408 inserts, 374 deletes (`408 - 374 = 34` final size), 90 searches, 111 reverses, 17 skipped deletes on empty list (`1000 - 983 = 17`), 261 recursive ops, and max size 45.
- **Music Playlist Manager Demo (`evidence/week3_playlist_demo.txt`):** Verified all 8 automated steps: empty-list guards, tail/top/up-next insertion, ID search (`#3` -> index `4`, `#999` -> `-1`), safe deletion of active track `#2` (shifting playback to `#5`), in-place reversal keeping `#5` anchored with symmetric backward traversal, duration tracking (`15:32 -> 21:03 -> 17:10 -> 9:48`), and playlist reset.

## 6. Benchmark Methodology & Results (Week 4)
Benchmarks (`tests/benchmark_dll.cpp`, output saved in `evidence/week4_benchmark_output.txt`) use `std::chrono::steady_clock` compiled with `g++ -std=c++11 -O2 -Wall -Wextra -Isrc`. A `volatile int sink` accumulates search results (`sink=-60`, matching `20 + 20 + 10 + 10 = 60` missed lookups returning `-1`) to prevent dead-code elimination.

### 6.1 Iterative Scalability ($\mu$s/op)

| N | `insertHead` | `insertTail` | `insertAt(mid)` | `search` (miss) | `reverse` (iter) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 1,000 | 0.106 | 0.034 | 0.595 | 1.435 | 1.445 |
| 5,000 | 0.048 | 0.031 | 5.500 | 12.460 | 10.325 |
| 10,000 | 0.040 | 0.031 | 21.960 | 37.370 | 26.070 |
| 20,000 | 0.059 | 0.063 | 37.790 | 57.290 | 46.660 |

- **`insertHead` / `insertTail` confirm $O(1)$:** Costs remain flat between `0.031–0.106` $\mu$s/op even as $N$ grows 20$\times$ from 1,000 to 20,000.
- **`insertAt(mid)`, `search`, and `reverse` confirm $O(n)$ with cache pressure:** From $N = 5,000$ to $20,000$ (4$\times$ increase), `search` rises `4.60x` (`12.460 -> 57.290`), `reverse` rises `4.52x` (`10.325 -> 46.660`), and `insertAt(mid)` rises `6.87x` (`5.500 -> 37.790`), reflecting non-contiguous heap pointer chasing as the working set exceeds CPU cache lines.

### 6.2 Iterative vs. Recursive Comparison ($\mu$s/op, safe stack range)

| N | `insIt` | `insRec` | `insRec/insIt` | `delIt` | `delRec` | `delRec/delIt` | `revIt` | `revRec` |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 100 | 0.130 | 0.600 | 4.62$\times$ | 0.090 | 0.460 | 5.11$\times$ | 0.185 | 0.185 |
| 500 | 0.547 | 3.873 | 7.08$\times$ | 0.337 | 2.400 | 7.12$\times$ | 0.860 | 0.850 |
| 1,000 | 0.897 | 5.270 | 5.88$\times$ | 0.640 | 4.493 | 7.02$\times$ | 1.700 | 1.430 |
| 2,000 | 2.657 | 13.930 | 5.24$\times$ | 1.477 | 11.090 | 7.51$\times$ | 4.050 | 4.080 |
| 4,000 | 5.370 | 19.220 | 3.58$\times$ | 4.417 | 16.277 | 3.69$\times$ | 7.740 | 7.750 |

- **`insertAt` and `deleteAt` recursion overhead:** Recursive traversal is **3.58$\times$–7.51$\times$ slower** than iterative loops due to function-call frame setup/teardown and stack traffic.
- **`reverse` parity (`revIt` $\approx$ `revRec`):** Across all five sizes, recursive reversal closely tracks iterative reversal (`0.185` vs `0.185` at $N=100$; `7.740` vs `7.750` at $N=4,000$). When compiled at `-O2`, a tail-recursive helper can be lowered into a loop via tail-call optimization (TCO); inspect `reverseRecursiveHelper` in `src/DoublyLinkedList.cpp` before the defense to confirm whether it is in tail position.
- **Measurement-noise note:** The secondary `[CSV]` block in `evidence/week4_benchmark_output.txt` runs a separate timing pass rather than reprinting table `[2]`, explaining minor Windows OS scheduling spikes (e.g., `insIt = 1.230` at $N=100$ and `revRec = 12.210` at $N=4,000$).

### 6.3 Practical Trade-off
For production code and large lists, **iterative implementations are strongly preferred** for predictable latency, lower constant factors, and $O(1)$ stack safety. Recursive helpers remain useful mainly for pedagogical clarity or small bounded depths.

## 7. Self-Explanation & Oral Defense Notes
*(Review and be ready to explain these four points in your own words during the defense.)*
1. **`verifyInvariants()`:** Walks from `head` to `tail` checking boundary nulls (`head->prev`, `tail->next`), symmetry (`curr->next->prev == curr`), backward walk count, and exact equality with `size`.
2. **`removeSongById()` active-track handling:** Removing the node pointed to by `current` must advance `current` to `next` (or fall back to `prev` / `nullptr` if deleting the tail or last node) *before* deallocating the removed node, avoiding dangling pointers.
3. **`reversePlaylist()` keeping track `#5` anchored:** Reversing swaps each node's `prev` and `next` pointers and swaps `head`/`tail` in place without reallocating nodes; because `current` holds the address of the node containing `#5`, it stays on `#5` while traversal directions invert symmetrically.
4. **`template class DoublyLinkedList<Song>;`:** Explicit instantiation forces the compiler to generate member definitions for `Song` in `DoublyLinkedList.cpp` so the linker resolves calls from `MusicPlaylist.cpp` without moving the entire implementation into the header.

## 8. Consolidated AI Usage Log (Weeks 1–4)
- **Tools Used:** `Gemini (Web)` (and `ChatGPT (GPT-6)` as logged by the course system during Week 3 for report structure, planning, and test scenarios — confirm and adjust strictly to actual sessions used).
- **AI Assistance Provided:**
  - Weeks 1–2: Study outline support, reference template design, and Git workflow guidance.
  - Week 3: Reference code drafts for `tests/test_dll.cpp`, `Song.h`, `MusicPlaylist.h/.cpp`, and `playlist_demo.cpp`; explicit template instantiation (`DoublyLinkedList<Song>`) and `-Isrc` flags; folder-path/Git troubleshooting; report wording and planning structure (ChatGPT/Gemini).
  - Week 4: Reference code for `tests/benchmark_dll.cpp`, `.gitignore` setup, structural draft for `docs/final_report.md`, `README.md` update, and benchmark interpretation checks.
- **Student Contributions & Verification:** Integrated and reviewed all files in VS Code; compiled and ran tests/demos/benchmarks locally under MinGW GCC 4.9.2 (`-std=c++11 -Wall -Wextra`, `-O2` for benchmarks) and verified outputs on OnlineGDB; captured authentic runtime outputs in `evidence/`; diagnosed and cleaned nested folder/empty-log issues; reviewed all metrics and managed repository commits on GitHub.