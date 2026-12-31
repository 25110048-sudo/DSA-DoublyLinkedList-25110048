# Operations on a Doubly Linked List (DASA240179E_01FIE)

- **Student:** Tran Huy Nhat (`25110048`)
- **Advisor:** Huynh Xuan Phung

## Repository Structure
- `docs/` - Theoretical notes (TAOCP Vol. 1, Sec. 2.1), pointer diagrams, and final technical report (`final_report.md`)
- `src/` - Template `DoublyLinkedList<T>`, `Song` model, and `MusicPlaylist` console application (`playlist_demo.cpp`)
- `tests/` - 24 unit tests & 1,000-op stress test (`test_dll.cpp`), plus iterative vs. recursive benchmark suite (`benchmark_dll.cpp`)
- `evidence/` - Saved runtime outputs (`week2_test_output.txt`, `week3_test_output.txt`, `week3_playlist_demo.txt`, `week4_benchmark_output.txt`)
- `.gitignore` - Excludes local `.vscode/` config and compiled `*.exe` binaries

## Build & Run (MinGW GCC 4.9.2 / C++11)

1. **Unit & Stress Test Suite (24 unit tests + 1,000-op randomized stress test):**
```bash
g++ -std=c++11 -Wall -Wextra -Isrc tests/test_dll.cpp src/DoublyLinkedList.cpp -o dll_tests
./dll_tests
```

2. **Music Playlist Manager Demo** (add `--interactive` for console menu):
```bash
g++ -std=c++11 -Wall -Wextra -Isrc src/playlist_demo.cpp src/MusicPlaylist.cpp src/DoublyLinkedList.cpp -o playlist_demo
./playlist_demo
```

3. **Scalability & Iterative vs. Recursive Benchmark:**
```bash
g++ -std=c++11 -O2 -Wall -Wextra -Isrc tests/benchmark_dll.cpp src/DoublyLinkedList.cpp -o dll_bench
./dll_bench
```

## Final Deliverables
- Technical Report: [`docs/final_report.md`](docs/final_report.md)
- Benchmark Log: [`evidence/week4_benchmark_output.txt`](evidence/week4_benchmark_output.txt)