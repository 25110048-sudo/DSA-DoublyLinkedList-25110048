#ifndef SONG_H
#define SONG_H

#include <iomanip>
#include <iostream>
#include <string>

struct Song {
    int id;
    std::string title;
    std::string artist;
    int durationSec;

    Song() : id(0), title(""), artist(""), durationSec(0) {}
    Song(int songId, const std::string& songTitle, const std::string& songArtist, int duration)
        : id(songId), title(songTitle), artist(songArtist), durationSec(duration) {}

    // So sánh hai bài hát dựa trên mã id (phục vụ hàm search)
    bool operator==(const Song& other) const {
        return id == other.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const Song& s) {
        int mins = s.durationSec / 60;
        int secs = s.durationSec % 60;
        os << "[#" << s.id << "] " << s.title << " - " << s.artist
           << " (" << mins << ":" << std::setw(2) << std::setfill('0') << secs
           << std::setfill(' ') << ")";
        return os;
    }
};

#endif