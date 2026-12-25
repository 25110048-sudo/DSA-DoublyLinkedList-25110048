#include <iostream>
#include <limits>
#include <string>
#include "MusicPlaylist.h"

void runAutomatedDemo() {
    MusicPlaylist playlist;

    std::cout << "=== MUSIC PLAYLIST MANAGER DEMO ===\n\n";

    // 1. Trường hợp biên: danh sách rỗng
    std::cout << "[Step 1] Empty playlist checks\n";
    playlist.showCurrent();
    std::cout << "playNext() on empty: " << (playlist.playNext() ? "OK" : "Blocked") << "\n";
    std::cout << "removeSongById(99) on empty: " << (playlist.removeSongById(99) ? "OK" : "Not Found") << "\n\n";

    // 2. Thêm 4 bài hát vào cuối
    std::cout << "[Step 2] Add 4 songs to playlist\n";
    int id1 = playlist.addSong("Blinding Lights", "The Weeknd", 200);
    int id2 = playlist.addSong("Shape of You", "Ed Sheeran", 233);
    int id3 = playlist.addSong("Counting Stars", "OneRepublic", 257);
    int id4 = playlist.addSong("Viva La Vida", "Coldplay", 242);
    playlist.displayPlaylistForward();
    playlist.showCurrent();
    std::cout << "\n";

    // 3. Chuyển bài tiến / lùi và kiểm tra biên đầu
    std::cout << "[Step 3] Navigation: prev at head -> next -> next -> prev\n";
    std::cout << "playPrevious() at head: " << (playlist.playPrevious() ? "Moved" : "Already at start") << "\n";
    playlist.playNext();
    playlist.showCurrent();
    playlist.playNext();
    playlist.showCurrent();
    playlist.playPrevious();
    playlist.showCurrent();
    std::cout << "\n";

    // 4. Chèn "Phát tiếp theo" (Up Next) và "Đầu danh sách"
    std::cout << "[Step 4] addSongUpNext() after current & addSongAtTop()\n";
    playlist.addSongUpNext("Believer", "Imagine Dragons", 204);
    playlist.addSongAtTop("Intro", "The xx", 127);
    playlist.displayPlaylistForward();
    std::cout << "\n";

    // 5. Tìm kiếm theo ID
    std::cout << "[Step 5] Search songs by ID\n";
    std::cout << "Index of song #" << id3 << ": " << playlist.findSongIndexById(id3) << "\n";
    std::cout << "Index of song #999: " << playlist.findSongIndexById(999) << "\n\n";

    // 6. Xóa bài hát ĐANG PHÁT -> kiểm tra con trỏ current chuyển sang bài tiếp theo
    std::cout << "[Step 6] Remove currently playing song (#" << id2 << ")\n";
    playlist.removeSongById(id2);
    playlist.showCurrent();
    playlist.displayPlaylistForward();
    std::cout << "\n";

    // 7. Đảo ngược danh sách (bài hát đang phát giữ nguyên)
    std::cout << "[Step 7] Reverse playlist (current song remains anchored)\n";
    playlist.reversePlaylist();
    playlist.showCurrent();
    playlist.displayPlaylistForward();
    playlist.displayPlaylistBackward();
    std::cout << "\n";

    // 8. Xóa các bài hát còn lại và dọn sạch playlist
    std::cout << "[Step 8] Remove #" << id1 << ", #" << id4 << ", then clearPlaylist()\n";
    playlist.removeSongById(id1);
    playlist.removeSongById(id4);
    playlist.displayPlaylistForward();
    playlist.clearPlaylist();
    playlist.showCurrent();
    std::cout << "Total songs after clear: " << playlist.totalSongs() << "\n";
    std::cout << "\n[DONE] Music Playlist Manager demo completed!\n";
}

void runInteractiveMenu() {
    MusicPlaylist playlist;
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n=== MUSIC PLAYLIST MENU ===\n"
                  << "1. Add song (tail)\n2. Add song (up next)\n3. Show playlist\n"
                  << "4. Play next\n5. Play previous\n6. Remove song by ID\n"
                  << "7. Reverse playlist\n8. Clear playlist\n0. Exit\nChoice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1 || choice == 2) {
            std::string title, artist;
            int duration = 0;
            std::cout << "Title: "; std::getline(std::cin, title);
            std::cout << "Artist: "; std::getline(std::cin, artist);
            std::cout << "Duration (sec): "; std::cin >> duration;
            int id = (choice == 1) ? playlist.addSong(title, artist, duration)
                                   : playlist.addSongUpNext(title, artist, duration);
            std::cout << "Added song #" << id << "\n";
        } else if (choice == 3) {
            playlist.displayPlaylistForward();
            playlist.showCurrent();
        } else if (choice == 4) {
            if (!playlist.playNext()) std::cout << "Already at end or empty.\n";
            playlist.showCurrent();
        } else if (choice == 5) {
            if (!playlist.playPrevious()) std::cout << "Already at start or empty.\n";
            playlist.showCurrent();
        } else if (choice == 6) {
            int id = 0;
            std::cout << "Song ID: "; std::cin >> id;
            std::cout << (playlist.removeSongById(id) ? "Removed.\n" : "Not found.\n");
            playlist.showCurrent();
        } else if (choice == 7) {
            playlist.reversePlaylist();
            std::cout << "Playlist reversed.\n";
            playlist.displayPlaylistForward();
        } else if (choice == 8) {
            playlist.clearPlaylist();
            std::cout << "Playlist cleared.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--interactive") {
        runInteractiveMenu();
    } else {
        runAutomatedDemo();
    }
    return 0;
}