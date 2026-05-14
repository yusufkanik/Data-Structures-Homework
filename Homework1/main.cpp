#include <iostream>
#include <string>
#include <sstream>

using namespace std;

struct Song {
    Song(int sId, const string& sName, const string& aName, int d, Song* n, Song* p): songId(sId), songName(sName), artistName(aName), 
    duration(d), playCount(0), next(n), prev(p) {}

    int songId;
    string songName;
    string artistName;
    int duration;
    int playCount;
    Song* next;
    Song* prev;
};

class Playlist {

    private:
        Song* head;
        Song* tail;
        Song* currentSong;
        int playlistSize;

    public:
        Playlist();
        bool isEmpty();
        Song* findSong(int id);
        void addSong(Song* songPtr);
        void removeSong(int id);
        void play(int id);
        void playNext();
        void playPrev();
        void moveAfter(int idA, int idB);
        void reverseSegment(int indexL, int indexR);
        void jump(int jumpCount);
        void print();

};

Playlist::Playlist(): head(nullptr), tail(nullptr), currentSong(nullptr), playlistSize(0) {}

bool Playlist::isEmpty() {
    return (head == nullptr) && (tail == nullptr);
}

Song* Playlist::findSong(int id) {
    Song* curr = head;

    if (isEmpty()) {return nullptr;}

    do {
        if (curr->songId == id) {
            return curr;
        }
        curr = curr->next;

    } while (curr != head);

    return nullptr;
}

void Playlist::addSong(Song* songPtr) {

    if (findSong(songPtr->songId)) {
        cout << "Song already exists." << endl;
    }
    else {

        if (isEmpty()) {
            head = tail = songPtr->next = songPtr->prev = songPtr;
        }
        else {
            tail->next = songPtr;
            songPtr->prev = tail;
            tail = songPtr;
            songPtr->next = head;
            head->prev = songPtr;
        }
        playlistSize++;
        cout << "Song added." << endl;
    }
}

void Playlist::removeSong(int id) {

    Song* songToBeDeleted = findSong(id);

    if (isEmpty()) {
        cout << "Playlist is empty." << endl;
    }

    else if (songToBeDeleted) {

        if (currentSong && (currentSong->songId == id)) {

            if (playlistSize == 1) {
                currentSong = nullptr;
            }
            else {
                currentSong = currentSong->next;
            }
        }

        Song* nextSong = songToBeDeleted->next;
        Song* prevSong = songToBeDeleted->prev;
        prevSong->next = nextSong;
        nextSong->prev = prevSong;

        if (playlistSize == 1) {
            head = tail = nullptr;
        }

        else if (songToBeDeleted == head) {
            head = nextSong;
        }
        else if (songToBeDeleted == tail) {
            tail = prevSong;
        }

        delete songToBeDeleted;
        playlistSize--;
        cout << "Song removed." << endl;
    }
    else {
        cout << "Not found." << endl;
    }
}

void Playlist::play(int id) {

    Song* songToBePlayed = findSong(id);

    if (isEmpty()) {
        cout << "Playlist is empty." << endl;
    }
    else if (songToBePlayed) {
        currentSong = songToBePlayed;
        cout << "Playing: " << currentSong->songName << endl;
    }
    else {
        cout << "Not found." << endl;
    }
}

void Playlist::playNext() {

    if (currentSong) {
        currentSong = currentSong->next;
        cout << "Playing: " << currentSong->songName << endl;
    }
    else {
        cout << "No song is currently playing." << endl;
    }
}

void Playlist::playPrev() {

    if (currentSong) {
        currentSong = currentSong->prev;
        cout << "Playing: " << currentSong->songName << endl;
    }
    else {
        cout << "No song is currently playing." << endl;
    }
}

void Playlist::moveAfter(int idA, int idB) {
    
    Song* songA = findSong(idA);
    Song* songB = findSong(idB);

    if((songA == nullptr) || (songB == nullptr)) {
        cout << "Not found." << endl;
    }
    else if ((songA == songB) || playlistSize < 2 || songB->next == songA) {
        cout << "Move ignored." << endl;
    }
    else {

        if (songA == head) {
            head = head->next;
        }
        if (songA == tail) {
            tail = tail->prev;
        }
        if (songB == tail) {
            tail = songA;
        }

        songA->prev->next = songA->next;
        songA->next->prev = songA->prev;

        songA->next = songB->next;
        songB->next->prev = songA;
        songB->next = songA;
        songA->prev = songB;

    
        cout << "Song moved." << endl;
    }

}

void Playlist::reverseSegment(int indexL, int indexR) {

    if ((indexL < 1) || (indexR > playlistSize) || (indexL >= indexR)) {
        cout << "Invalid range." << endl;
    }
    else if ((indexL == 1) && (indexR == playlistSize)) {
        
        Song* iter = head;

        do {

            Song* temp;
            temp = iter->next;
            iter->next = iter->prev;
            iter->prev = temp;
            iter = iter->prev;

        } while (iter != head);

        Song* t;
        t = head;
        head = tail;
        tail = t;
        cout << "Segment reversed." << endl;

    }
    else {
        Song* left = head;
        Song* right = head;

        for (int i = 1; i < indexL; i++) {
            left = left->next;
        }
        for (int k = 1; k < indexR; k++) {
            right = right->next;
        }

        Song* carrying = right;

        if (left == head) {
            head = right;
        }
        else if (right == tail) {
            tail = left;
        }
        
        while (right != left) {

            right = right->prev;

            carrying->prev->next = carrying->next;
            carrying->next->prev = carrying->prev;

            carrying->prev = left->prev;
            left->prev->next = carrying;
            carrying->next = left;
            left->prev = carrying;

            carrying = right;
        }
        cout << "Segment reversed." << endl;
    } 
}

void Playlist::jump(int jumpCount) {

    if (jumpCount < 0) {
        cout << "Invalid jump." << endl;
    }
    else {

        for (int i = 0; i < jumpCount; i++) {
           currentSong = currentSong->next;
        }

        cout << "Playing: " << currentSong->songName << endl;
    }
    
}

void Playlist::print() {

    cout << "Playlist: ";

    if (!isEmpty()) {
        Song* iter = head;

        do {
            cout << iter->songName;
            iter = iter->next;
            if (iter != head) {
                cout << " ";
            }

        } while (iter != head);

    }

    cout << endl;
    cout << "Current: ";

    if (currentSong == nullptr) {
        cout << "None" << endl;
    }
    else {
        cout << currentSong->songName << endl;
    }
}



int main() {

    string input;
    getline(cin, input);

    Playlist playlist;

    while (input != "EXIT") {

        stringstream info(input);
        string command;
        info >> command;

        if (command == "ADD") {

            int id;
            string songName;
            string artistName;
            int duration;

            info >> id >> songName >> artistName >> duration;

            Song* song = new Song(id, songName, artistName, duration, nullptr, nullptr);

            playlist.addSong(song);
            
        }
        else if (command == "REMOVE") {

            int id;
            info >> id;

            playlist.removeSong(id);
        }
        else if (command == "PLAY") {

            int id;
            info >> id;

            playlist.play(id);
        }
        else if (command == "NEXT") {
            playlist.playNext();
        }
        else if (command == "PREV") {
            playlist.playPrev();
        }
        else if (command == "MOVE_AFTER") {

            int idA;
            int idB;
            info >> idA >> idB;

            playlist.moveAfter(idA, idB);
        }
        else if (command == "REVERSE_SEGMENT") {

            int left;
            int right;
            info >> left >> right;

            playlist.reverseSegment(left, right);
        }
        else if (command == "JUMP") {

            int index;
            info >> index;

            playlist.jump(index);
        }
        else if (command == "PRINT") {
            playlist.print();
        }
        else {
            cout << "Invalid command." << endl;
        }
        
        getline(cin, input);
    }
    cout << "Exiting. Goodbye!" << endl;

    return 0;
}