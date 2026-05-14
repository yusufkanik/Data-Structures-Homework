#ifndef NETWORK_REPAIR_H
#define NETWORK_REPAIR_H

#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct RepairRequest {
  
    string repairID;
    int station1;
    int station2;
    int urgency;
    int cost;
    RepairRequest(const string& id = "", int s1 = 0, int s2 = 0, int u = 0, int c = 0): repairID(id), station1(s1), station2(s2), urgency(u), cost(c) {}

};

class DisjointSet {

    private:
        vector<int> components;
        int numberOfComponents;

    public:
        DisjointSet(int size);
        int find(int station);
        void unite(int station1, int station2);
        bool connected(int station1, int station2);
        int componentSize(int station);
        int componentCount();

};

class Heap {

    private:
        unordered_map<string, int> indexMap;
        vector<RepairRequest> requests;
        void percolateDown(int hole);
        void percolateUp(int hole);
        void mergeSort(int left, int right, vector<RepairRequest>& sorted, vector<RepairRequest>& tmp);
        void merge(int leftStart, int rightStart, int rightEnd, vector<RepairRequest>& sorted, vector<RepairRequest>& tmp);

    public:
        Heap();
        void insert(RepairRequest& request);
        void extractTop(RepairRequest& topRequest);
        void updatePriority(const string& id, int new_urgency, int new_cost);
        bool isEmpty();
        void print_pending();
};

#endif