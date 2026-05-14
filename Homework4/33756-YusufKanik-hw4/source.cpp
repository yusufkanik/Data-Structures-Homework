#include "NetworkRepair.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_set>

using namespace std;

void repair_next(Heap& heap, DisjointSet& set, int& total_cost);

int main() {

    ifstream file;
    file.open("network.txt");
    
    string line;

    getline(file, line);
    istringstream info(line);

    int stationNum;
    int initialConn;

    info >> stationNum >> initialConn;

    DisjointSet set(stationNum + 1);
    Heap heap;
    unordered_set<string> history;
    int total_cost = 0;

    for (int i = 0; i < initialConn; i++) {
        
        getline(file, line);
        istringstream info(line);
        int station1;
        int station2;
        info >> station1 >> station2;

        set.unite(station1, station2);

    }

    file.close();

    file.open("operations.txt");

    while (getline(file, line)) {

        string command;
        istringstream info(line);
        info >> command;

        if (command == "ADD_REPAIR") {

            string id;
            int station1;
            int station2;
            int urgency;
            int cost;

            info >> id >> station1 >> station2 >> urgency >> cost;

            RepairRequest request(id, station1, station2, urgency, cost);

            if (history.count(request.repairID) == 0) {
                
                heap.insert(request);
                history.insert(request.repairID);
            }

        }
        else if (command == "UPDATE_REPAIR") {

            string id;
            int urgency;
            int cost;

            info >> id >> urgency >> cost;

            heap.updatePriority(id, urgency, cost);

        }
        else if (command == "PRINT_PENDING") {

            heap.print_pending();
        
        }
        else if (command == "REPAIR_NEXT") {

            repair_next(heap, set, total_cost);

        }
        else if (command == "CONNECTED") {

            int station1;
            int station2;
            
            info >> station1 >> station2;

            if (set.connected(station1, station2)) {
                cout << "Connected " << station1 << " " << station2 << ": YES" << endl;
            }
            else {
                cout << "Connected " << station1 << " " << station2 << ": NO" << endl;
            }

        }
        else if (command == "COMPONENT_SIZE") {

            int station;
            info >> station;

            cout << "Component size of " << station << ": " << set.componentSize(station) << endl; 
        }
        else if (command == "COMPONENT_COUNT") {

            cout << "Component count: " << set.componentCount() << endl;

        }
        else if (command == "TOTAL_COST") {

            cout << "Total cost: " << total_cost << endl;

        }

    }

    return 0;
}


void repair_next(Heap& heap, DisjointSet& set, int& total_cost) {
    RepairRequest request;

    if (!heap.isEmpty()) {

        heap.extractTop(request);

        int station1 = request.station1;
        int station2 = request.station2;

        if (!set.connected(station1, station2)) {

            set.unite(station1, station2);
            total_cost += request.cost;

            cout << "Repaired: " << request.repairID << endl;
            cout << "Stations: " << station1 << "-" << station2 << endl;
            cout << "Components: " << set.componentCount() << endl;

        }
        else {
            cout << "Skipped: " << request.repairID << endl;
            cout << "Stations: " << station1 << "-" << station2 << endl;
            cout << "Components: " << set.componentCount() << endl;
        }
        
    }
    else {
        cout << "No repairs pending." << endl;
    }

}
