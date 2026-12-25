#ifndef MUSIC_PLAYLIST_H
#define MUSIC_PLAYLIST_H

#include <string>
#include "DoublyLinkedList.h"
#include "Song.h"

class MusicPlaylist {
private:
    DoublyLinkedList<Song> songs;
    Node<Song>* current; // Con trỏ theo dõi bài hát đang phát
    int nextId;

    int findCurrentIndex() const;

public:
    MusicPlaylist();

    int addSong(const std::string& title, const std::string& artist, int durationSec);
    int addSongAtTop(const std::string& title, const std::string& artist, int durationSec);
    int addSongUpNext(const std::string& title, const std::string& artist, int durationSec);

    bool removeSongById(int id);
    int findSongIndexById(int id) const;

    bool playNext();
    bool playPrevious();
    void reversePlaylist();
    void clearPlaylist();

    void showCurrent() const;
    void displayPlaylistForward() const;
    void displayPlaylistBackward() const;
    int totalSongs() const;
};

#endif