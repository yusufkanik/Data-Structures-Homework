#include "HashTable.h"
#include <iostream>
#include <string>

using namespace std;

HashTable::HashTable(): currentSize(0), array(SIZE) {}

int HashTable::Hash(const vector<int>& rows) {

    int hashVal = 0;
    const int prime = 31;

    for (int i = 0; i < rows.size(); i++) {

        hashVal = (hashVal * prime + rows[i]) % SIZE;
    }

    return hashVal;
}

int HashTable::findPos(const vector<int>& rows, int& countProbes, int& hash) {

    int currentPos = Hash(rows);
    int firstPos = currentPos;
    hash = currentPos;

    do {
        if (array[currentPos].type == ACTIVE && array[currentPos].value == rows) {
            return currentPos;
        }
        if ((currentPos + 1) % SIZE != firstPos) {
            countProbes++;
        }
        currentPos = (currentPos + 1) % SIZE;

    } while (currentPos != firstPos && array[currentPos].type != EMPTY);

    if (array[currentPos].type == EMPTY) {
        return currentPos;
    }
    else {
        return -1;
    }
}


int HashTable::insert(const vector<int>& rows, int& countProbe, int& hash) {

    int currentPos = Hash(rows);
    hash = currentPos;

    while (array[currentPos].type == ACTIVE) {
        countProbe++;
        currentPos = (currentPos + 1) % SIZE;
    }

    array[currentPos] = HashEntry(rows, ACTIVE);
    currentSize++;

    return currentPos;
}

int HashTable::find(const vector<int>& rows, int& countProbe, int& hash, bool& isFound) {
    
    int position = findPos(rows, countProbe, hash);

    if (position != -1 && array[position].type == ACTIVE) {
        isFound = true;
    }
    else {
        isFound = false;
    }
    return position;

}

int HashTable::remove(const vector<int>& rows, int& countProbe, int& hash) {

    int pos = findPos(rows, countProbe, hash);

    if (pos != -1 && array[pos].type == ACTIVE) {
        
        array[pos].type = DELETED;
        currentSize--;
    }

    return pos;
}