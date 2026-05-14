#ifndef QUADTREE_H
#define QUADTREE_H
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>

using namespace std;

struct Node {
    string id;
    int x;
    int y;
    int minX;
    int minY;
    int maxX;
    int maxY;
    Node* NE;
    Node* NW;
    Node* SE;
    Node* SW;
    Node(string& dID, int center_x, int center_y, int minx, int miny, int maxx, int maxy) : id(dID), x(center_x), y(center_y), minX(minx), minY(miny), 
    maxX(maxx), maxY(maxy),NE(nullptr), NW(nullptr), SE(nullptr), SW(nullptr) {}
};

class Quadtree {

    private:
        Node* root;
        int root_maxX;
        int root_maxY;
        void pretty_print(Node* root);
        void addHelper(Node* newNode, Node*& root, Node const *& parent);
        void InRange (int x, int y, int radius, Node* root, vector<string>& visited, bool & exist, bool& isFirst);
        bool intersects(int minX, int maxX, int minY, int maxY, int circleX, int circleY, int radius);
        const string nearestHelper(int x, int y, Node* root, vector<string>& visited, double& minDistance);
        double distanceToSubspace(int x, int y, int minX, int maxX, int minY, int maxY);
        void findNodeAndParent(string& id, Node* curr, Node* parent, Node*& found, Node*& foundParent);
        void reinsertAndClean(Node* curr);

    public:
        Quadtree(int x, int y);
        void print();
        void add(string& id, int x, int y);
        void remove(string& id);
        bool isEmpty();
        void request(int x, int y, int radius);  // to be changed
        void nearest(int x, int y);  // to be changed

};

#endif