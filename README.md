# Operations on a Doubly Linked List (DASA240179E_01FIE)

- **Student:** Tran Huy Nhat (25110048)
- **Advisor:** Huynh Xuan Phung

## Repository Structure
- `docs/` - Theoretical research notes (TAOCP Vol. 1, Sec. 2.1) and pointer diagrams
- `src/` - Template `DoublyLinkedList<T>`, `Song` model, and `MusicPlaylist` console application (`playlist_demo.cpp`)
- `tests/` - 24 unit tests with pointer invariant checks and 1,000-op randomized stress test (`test_dll.cpp`)
- `evidence/` - Saved runtime test and demo outputs (`week2_test_output.txt`, `week3_test_output.txt`, `week3_playlist_demo.txt`)

## Build & Run (MinGW GCC 4.9.2 / C++11)
1. **Week 3 Unit & Stress Test Suite:**
```bash
g++ -std=c++11 -Wall -Wextra -Isrc tests/test_dll.cpp src/DoublyLinkedList.cpp -o dll_tests
./dll_tests
```
2. **Music Playlist Manager Demo** (add `--interactive` for console menu):
```bash
g++ -std=c++11 -Wall -Wextra -Isrc src/playlist_demo.cpp src/MusicPlaylist.cpp src/DoublyLinkedList.cpp -o playlist_demo
./playlist_demo
```