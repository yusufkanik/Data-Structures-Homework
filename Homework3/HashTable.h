#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <vector>

using namespace std;


enum EntryType {ACTIVE, EMPTY, DELETED};

struct HashEntry {
    vector <int> value;
    EntryType type;
    HashEntry(): type(EMPTY) {}
    HashEntry(vector<int> i, EntryType t = EMPTY): value(i), type(t) {}
};


class HashTable {
    private:
        const int SIZE = 25;
        int currentSize;
        vector <HashEntry> array;
        int Hash(const vector<int>& rows);
        int findPos(const vector<int>& rows, int& countProbes, int& hash);

    public:
        HashTable();
        int insert(const vector<int>& rows, int& countProbes, int& hash);
        int find(const vector<int>& rows, int& countProbe, int& hash, bool& isFound);
        int remove(const vector<int>& rows, int& countProbe, int& hash);
        
};


#endif