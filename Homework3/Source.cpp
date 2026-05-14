#include "HashTable.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;


vector <int> rowEncode(ifstream& file) {

    string line;
    vector <int> rows(8);

    for (int i = 0; i < 8; i++) {

        getline(file, line);
        istringstream info(line);

        int powerOf2 = 128;
        int row = 0;

        for (int k = 0; k < 8; k++) {
            
            char digit;
            info >> digit;

            if (digit == '1') {
                row += powerOf2;
            }
            powerOf2 /= 2;
        }
        rows[i] = row;
    }
    return rows;
    
}

void printRows(const vector<int>& rows, const int& countProbes, const int& hash, const int& pos) {

    cout << "[";

    for (int k = 0; k < 8; k++) {

        if (k == 7) {
                cout << rows[k] << "]";
        }
        else {
                cout << rows[k] << ", ";
        }
    }
    cout << " | hash=" << hash << " probes=" << countProbes << " pos=" << pos;
}

void operations(HashTable& table) {

    int selector;
    string fileName;

    cout << "Select operation:" << endl;
    cout << "1 -> Find QR" << endl;
    cout << "2 -> Remove QR" << endl;
    cout << "3 -> Terminate" << endl << endl;

    do {

        cout << "Enter selector: ";
        cin >> selector;
        if (selector == 3) {
            cout << "Terminating program.";
            break;
        }

        cout << "Enter QR filename: ";
        cin >> fileName;


        ifstream file;
        file.open(fileName);

        vector <int> encoded = rowEncode(file);

        cout << "Row Encoding: [";

        for (int k = 0; k < 8; k++) {

            if (k == 7) {
                cout << encoded[k] << "]";
            }
            else {
                cout << encoded[k] << ", ";
            }
        }
        cout << endl;

        int countProbes = 0;
        int hash = 0;

        if (selector == 1) {

            bool isFound = false;
            int pos = table.find(encoded, countProbes, hash, isFound);

            int displayPos = isFound ? pos : -1;

            cout << "Found -> ";
            printRows(encoded, countProbes, hash, displayPos);
            cout << " | ";

            if (isFound == true) {
                cout << "Authorization Granted";
            }
            else {
                cout << "Authorization Denied";
            }
            cout << endl << endl;

        }
        else if (selector == 2) {

            int pos = table.remove(encoded, countProbes, hash);

            cout << "REMOVE -> ";
            printRows(encoded, countProbes, hash, pos);
            cout << " | QR removed from the system." << endl << endl;

        }


    } while (selector != 3);
}

int main() {

    int numberOfFiles;

    cout << "Enter number of authorized QR files to load: ";
    cin >> numberOfFiles;
    cout << endl;

    HashTable table;

    for (int i = 1; i <= numberOfFiles; i++) {

        ifstream file;
        string fileName = "./QR/qr" + to_string(i) + ".txt";

        file.open(fileName);
        vector <int> rows = rowEncode(file);

        cout << "Processing "<< fileName << endl;

        int countProbes = 0;
        int hash = 0;

        int pos = table.insert(rows, countProbes, hash);

        cout << "INSERT -> ";
        
        printRows(rows, countProbes, hash, pos);
        cout << endl << endl;

    }
    
    operations(table);

    return 0;
}