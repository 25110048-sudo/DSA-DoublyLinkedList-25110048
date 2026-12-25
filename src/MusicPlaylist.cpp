#include "MusicPlaylist.h"
#include <iomanip>
#include <iostream>

MusicPlaylist::MusicPlaylist() : current(nullptr), nextId(1) {}

int MusicPlaylist::findCurrentIndex() const {
    if (current == nullptr) return -1;
    Node<Song>* curr = songs.getHead();
    int idx = 0;
    while (curr != nullptr) {
        if (curr == current) return idx;
        curr = curr->next;
        idx++;
    }
    return -1;
}

int MusicPlaylist::addSong(const std::string& title, const std::string& artist, int durationSec) {
    int id = nextId++;
    songs.insertTail(Song(id, title, artist, durationSec));
    if (current == nullptr) {
        current = songs.getHead();
    }
    return id;
}

int MusicPlaylist::addSongAtTop(const std::string& title, const std::string& artist, int durationSec) {
    int id = nextId++;
    songs.insertHead(Song(id, title, artist, durationSec));
    if (current == nullptr) {
        current = songs.getHead();
    }
    return id;
}

int MusicPlaylist::addSongUpNext(const std::string& title, const std::string& artist, int durationSec) {
    int id = nextId++;
    Song newSong(id, title, artist, durationSec);
    if (songs.isEmpty() || current == nullptr || current == songs.getTail()) {
        songs.insertTail(newSong);
        if (current == nullptr) {
            current = songs.getHead();
        }
    } else {
        int idx = findCurrentIndex();
        songs.insertAt(idx + 1, newSong);
    }
    return id;
}

bool MusicPlaylist::removeSongById(int id) {
    int idx = songs.search(Song(id, "", "", 0));
    if (idx == -1) return false;

    // Nếu xóa đúng bài đang phát, dịch chuyển con trỏ current sang bài kế hoặc bài trước
    if (current != nullptr && current->data.id == id) {
        if (current->next != nullptr) {
            current = current->next;
        } else if (current->prev != nullptr) {
            current = current->prev;
        } else {
            current = nullptr;
        }
    }

    songs.deleteAt(idx);
    return true;
}

int MusicPlaylist::findSongIndexById(int id) const {
    return songs.search(Song(id, "", "", 0));
}

bool MusicPlaylist::playNext() {
    if (current == nullptr || current->next == nullptr) {
        return false;
    }
    current = current->next;
    return true;
}

bool MusicPlaylist::playPrevious() {
    if (current == nullptr || current->prev == nullptr) {
        return false;
    }
    current = current->prev;
    return true;
}

void MusicPlaylist::reversePlaylist() {
    // Hoán đổi con trỏ tại chỗ nên biến current vẫn trỏ đúng bài hát đang phát
    songs.reverse();
}

void MusicPlaylist::clearPlaylist() {
    songs.clear();
    current = nullptr;
}

void MusicPlaylist::showCurrent() const {
    if (current == nullptr) {
        std::cout << "Now Playing: [Empty Playlist]\n";
    } else {
        std::cout << "Now Playing: " << current->data << "\n";
    }
}

void MusicPlaylist::displayPlaylistForward() const {
    std::cout << "--- Playlist (" << songs.size() << " songs) ---\n";
    if (songs.isEmpty()) {
        std::cout << "  (empty)\n";
        return;
    }
    Node<Song>* curr = songs.getHead();
    int totalDuration = 0;
    int pos = 0;
    while (curr != nullptr) {
        std::cout << (curr == current ? " >>> " : "     ")
                  << pos << ". " << curr->data << "\n";
        totalDuration += curr->data.durationSec;
        curr = curr->next;
        pos++;
    }
    int mins = totalDuration / 60;
    int secs = totalDuration % 60;
    std::cout << "Total Duration: " << mins << ":"
              << std::setw(2) << std::setfill('0') << secs
              << std::setfill(' ') << "\n";
}

void MusicPlaylist::displayPlaylistBackward() const {
    songs.displayBackward();
}

int MusicPlaylist::totalSongs() const {
    return songs.size();
}