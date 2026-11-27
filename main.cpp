#include <iostream>
#include <string>
using namespace std;

struct Node {
    string title;
    string artist;
    Node* next;
    Node* prev;
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    DoublyLinkedList();

    ~DoublyLinkedList();

    void addSong(string title, string artist);

    bool insertSong(int position, string title, string artist);

    bool removeSong(string title);

    bool searchSong(string title);

    Node* findSong(string title);

    Node* getHead();

    void displayForward();

    void displayBackward();

    void clear();
};

class MusicPlaylist {
private:
    DoublyLinkedList songs;
    Node* currentSong;

public:
    MusicPlaylist();

    void addSong(string title, string artist);

    bool insertSong(int position, string title, string artist);

    bool removeSong(string title);

    void playNext();

    void playPrevious();

    string getCurrentSong();

    void displayPlaylist();

    void displayPlaylistReverse();

    bool searchSong(string title);

    void clearPlaylist();
};

DoublyLinkedList::DoublyLinkedList() {
    head = nullptr;
    tail = nullptr;
    size = 0;
}

DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

void DoublyLinkedList::addSong(string title, string artist) {
    Node* n = new Node{title, artist, nullptr, tail};
    if (tail) tail->next = n;
    else head = n;
    tail = n;
    size++;
}

bool DoublyLinkedList::insertSong(int position, string title, string artist) {
    if (position < 1 || position > size + 1) return false;

    if (position == size + 1) {
        addSong(title, artist);
        return true;
    }

    Node* at = head;
    for (int i = 1; i < position; i++) at = at->next;

    Node* n = new Node{title, artist, at, at->prev};
    if (at->prev) at->prev->next = n;
    else head = n;
    at->prev = n;
    size++;
    return true;
}

bool DoublyLinkedList::removeSong(string title) {
    Node* n = findSong(title);
    if (!n) return false;

    if (n->prev) n->prev->next = n->next;
    else head = n->next;

    if (n->next) n->next->prev = n->prev;
    else tail = n->prev;

    delete n;
    size--;
    return true;
}

bool DoublyLinkedList::searchSong(string title) {
    return findSong(title) != nullptr;
}

Node* DoublyLinkedList::findSong(string title) {
    for (Node* cur = head; cur; cur = cur->next)
        if (cur->title == title) return cur;
    return nullptr;
}

Node* DoublyLinkedList::getHead() {
    return head;
}

void DoublyLinkedList::displayForward() {
    for (Node* cur = head; cur; cur = cur->next)
        cout << cur->title << " - " << cur->artist << endl;
}

void DoublyLinkedList::displayBackward() {
    for (Node* cur = tail; cur; cur = cur->prev)
        cout << cur->title << " - " << cur->artist << endl;
}

void DoublyLinkedList::clear() {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    size = 0;
}

MusicPlaylist::MusicPlaylist() {
    currentSong = nullptr;
}

void MusicPlaylist::addSong(string title, string artist) {
    songs.addSong(title, artist);
    if (!currentSong) currentSong = songs.getHead();
}

bool MusicPlaylist::insertSong(int position, string title, string artist) {
    if (!songs.insertSong(position, title, artist)) return false;
    if (!currentSong) currentSong = songs.getHead();
    return true;
}

bool MusicPlaylist::removeSong(string title) {
    Node* n = songs.findSong(title);
    if (!n) return false;
    if (n == currentSong) currentSong = n->next ? n->next : n->prev;
    return songs.removeSong(title);
}

void MusicPlaylist::playNext() {
    if (currentSong && currentSong->next) currentSong = currentSong->next;
}

void MusicPlaylist::playPrevious() {
    if (currentSong && currentSong->prev) currentSong = currentSong->prev;
}

string MusicPlaylist::getCurrentSong() {
    return currentSong ? currentSong->title : "";
}

void MusicPlaylist::displayPlaylist() {
    songs.displayForward();
}

void MusicPlaylist::displayPlaylistReverse() {
    songs.displayBackward();
}

bool MusicPlaylist::searchSong(string title) {
    return songs.searchSong(title);
}

void MusicPlaylist::clearPlaylist() {
    songs.clear();
    currentSong = nullptr;
}

#ifndef UNIT_TEST
int main() {
    return 0;
}
