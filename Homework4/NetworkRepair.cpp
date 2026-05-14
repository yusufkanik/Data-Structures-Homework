#include "NetworkRepair.h"
#include <iostream>

using namespace std;

bool operator>(const RepairRequest& lhs, const RepairRequest& rhs) {

    if (lhs.urgency > rhs.urgency) {
        return true;
    }
    else if (lhs.urgency < rhs.urgency) {
        return false;
    }
    else {
        if (lhs.cost < rhs.cost) {
            return true;
        }
        else if (lhs.cost > rhs.cost) {
            return false;
        }
        else {
            if (lhs.repairID < rhs.repairID) {
                return true;
            }
            else {
                return false;
            }
        }
    }

}

bool operator<(const RepairRequest& lhs, const RepairRequest& rhs) {

    if (lhs.urgency > rhs.urgency) {
        return false;
    }
    else if (lhs.urgency < rhs.urgency) {
        return true;
    }
    else {
        if (lhs.cost < rhs.cost) {
            return false;
        }
        else if (lhs.cost > rhs.cost) {
            return true;
        }
        else {
            if (lhs.repairID < rhs.repairID) {
                return false;
            }
            else {
                return true;
            }
        }
    }
}

DisjointSet::DisjointSet(int size): numberOfComponents(size - 1), components(size, -1) {}

int DisjointSet::find(int station) {

    if (components[station] < 0) {
        return station;
    }
    
    components[station] = find(components[station]);
    return components[station];

}

void DisjointSet::unite(int station1, int station2) {

    int root1 = find(station1);
    int root2 = find(station2);

    if (root1 != root2) { 
        if (components[root1] < components[root2]) {
            components[root1] += components[root2];
            components[root2] = root1;
        } else {
            components[root2] += components[root1];
            components[root1] = root2;
        }
        numberOfComponents--;
    }
}

bool DisjointSet::connected(int station1, int station2) {

    return (find(station1) == find(station2));

}

int DisjointSet::componentSize(int station) {

    return (components[find(station)] * -1);

}

int DisjointSet::componentCount() {

    return numberOfComponents;

}

Heap::Heap() {
    requests.push_back(RepairRequest());
}

void Heap::insert(RepairRequest& request) {

     if (indexMap.count(request.repairID) == 0) {

        requests.push_back(request);
        indexMap[request.repairID] = requests.size() - 1;

        if (requests.size() > 2) {
            percolateUp(requests.size() - 1);
        }
    }
}

void Heap::extractTop(RepairRequest& topRequest) {

    topRequest = requests[1];
    requests[1] = requests[requests.size() - 1];
    requests.resize(requests.size() - 1);
    indexMap.erase(topRequest.repairID);

    if (requests.size() > 1) {
        percolateDown(1);
    }

}

void Heap::updatePriority(const string& id, int new_urgency, int new_cost) {

    if (indexMap.count(id) == 1) {

        int index = indexMap[id];

        const RepairRequest old_request = requests[index];

        requests[index].cost = new_cost;
        requests[index].urgency = new_urgency;

        if (old_request < requests[index]) {
            percolateUp(index);
        }
        else if (old_request > requests[index]) {
            percolateDown(index);
        }

    }

}

bool Heap::isEmpty() {
    return requests.size() <= 1;
}

void Heap::percolateDown(int hole) {

    const RepairRequest tmp = requests[hole];

    for (; hole * 2 < requests.size(); hole *= 2) {

        int child = hole * 2;

        if ( child + 1 < requests.size() && requests[child] < requests[child + 1]) {
            child++;
        }
        if (tmp < requests[child]) {

            indexMap[requests[child].repairID] = hole;
            requests[hole] = requests[child];

        }
        else {
            break;

        }
    }
    indexMap[tmp.repairID] = hole;
    requests[hole] = tmp;

}

void Heap::percolateUp(int hole) {

    const RepairRequest tmp = requests[hole];

    for (; hole / 2 > 0 ; hole /= 2) {

        int parent = hole / 2;

        if (tmp > requests[parent]) {

            indexMap[requests[parent].repairID] = hole;
            requests[hole] = requests[parent];

        }
        else {
            break;
        }

    }
    indexMap[tmp.repairID] = hole;
    requests[hole] = tmp;

}

void Heap::print_pending() {

    if (isEmpty()) {
        cout << "Pending repairs:" << endl;
        cout << "<Empty>" << endl;
        return;   
    }

    int left = 1;
    int right = requests.size() - 1;
    vector<RepairRequest> sorted = requests;
    vector<RepairRequest> tmp(requests.size());

    mergeSort(left, right, sorted, tmp);

    cout << "Pending repairs:" << endl;

    for (int i = 1; i < sorted.size(); i++) {

        cout << sorted[i].repairID << " " << sorted[i].station1 << " " << sorted[i].station2 
        << " urgency=" << sorted[i].urgency << " cost=" << sorted[i].cost << endl;

    }

}

void Heap::mergeSort(int left, int right, vector<RepairRequest>& sorted, vector<RepairRequest>& tmp) {

    if (left < right) {

        int center = (left + right) / 2;
        mergeSort(left, center, sorted, tmp);
        mergeSort(center + 1, right, sorted, tmp);
        merge(left, center + 1, right, sorted, tmp);

    }
}

void Heap::merge(int leftStart, int rightStart, int rightEnd, vector<RepairRequest>& res, vector<RepairRequest>& tmp) {

    int leftEnd = rightStart - 1;
    int numElements = rightEnd - leftStart + 1;
    int tempPtr = leftStart;

    while (leftStart <= leftEnd && rightStart <= rightEnd) {

        if (res[leftStart] > res[rightStart]) {
            tmp[tempPtr] = res[leftStart];
            leftStart++;
            tempPtr++;
        }
        else {
            tmp[tempPtr] = res[rightStart];
            rightStart++;
            tempPtr++;
        }

    }

    while (leftStart <= leftEnd) {
        tmp[tempPtr] = res[leftStart];
        leftStart++;
        tempPtr++;
    }

    while (rightStart <= rightEnd) {
        tmp[tempPtr] = res[rightStart];
        tempPtr++;
        rightStart++;
    }

    for (int i = 0; i < numElements; i++) {
        res[rightEnd] = tmp[rightEnd];
        rightEnd--;
    }

}