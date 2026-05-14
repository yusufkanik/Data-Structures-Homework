#include <iostream>
#include <string>
#include "Quadtree.h"

using namespace std;

Quadtree::Quadtree(int x, int y): root(nullptr), root_maxX(x), root_maxY(y) {}

bool Quadtree::isEmpty() {
    return !root;
}

void Quadtree::print() {
    cout << "Tree:" << endl;
    if (isEmpty()) {
        cout << "<Empty>" << endl;
    }
    else {
        pretty_print(root);
    }
}

void Quadtree::add(string& id, int x, int y) {
    Node* newNode;

    if (isEmpty()) {
        root = new Node (id, x, y, 0, 0, root_maxX, root_maxY);
    }
    else {
        int dummy = 0;
        newNode = new Node (id, x, y, dummy, dummy, dummy, dummy);
        Node const* parent = nullptr;
        addHelper(newNode, root, parent);
    }
}

void Quadtree::remove(string& id) {

    Node* toRemove = nullptr;
    Node* parent = nullptr;
    

    findNodeAndParent(id, root, nullptr, toRemove, parent);
    if (toRemove == nullptr) return;
    
  
    if (parent == nullptr) root = nullptr;
    else if (parent->SE == toRemove) parent->SE = nullptr;
    else if (parent->SW == toRemove) parent->SW = nullptr;
    else if (parent->NE == toRemove) parent->NE = nullptr;
    else if (parent->NW == toRemove) parent->NW = nullptr;

    Node* se = toRemove->SE; 
    Node* sw = toRemove->SW; 
    Node* ne = toRemove->NE; 
    Node* nw = toRemove->NW;


    delete toRemove;

 
    reinsertAndClean(se);
    reinsertAndClean(sw);
    reinsertAndClean(ne);
    reinsertAndClean(nw);
}

void Quadtree::pretty_print(Node* root) {

    if (root != nullptr) {
        cout << root->id << endl;
        pretty_print(root->SE);
        pretty_print(root->SW);
        pretty_print(root->NE);
        pretty_print(root->NW);
    }
}

void Quadtree::addHelper(Node* newNode, Node*& root, Node const *& parent) {  // Looks good but check

    if (root == nullptr) {
        root = newNode;

        if (parent->SE == root) {
            root->minX = parent->x;
            root->minY = parent->minY;
            root->maxX = parent->maxX;
            root->maxY = parent->y;
        }
        else if (parent->SW == root) {
            root->minX = parent->minX;
            root->minY = parent->minY;
            root->maxX = parent->x;
            root->maxY = parent->y;
        }
        else if (parent->NE == root) {
            root->minX = parent->x;
            root->minY = parent->y;
            root->maxX = parent->maxX;
            root->maxY = parent->maxY;
        }
        else {
            root->minX = parent->minX;
            root->minY = parent->y;
            root->maxX = parent->x;
            root->maxY = parent->maxY;
        }
    }

    else if (root->id == newNode->id ) {
        return;
    }

    else if (root->x > newNode->x && root->y > newNode->y) {
        parent = root;
        addHelper(newNode, root->SW, parent);
    }

    else if (root->x > newNode->x && root->y <= newNode->y) {
        parent = root;
        addHelper(newNode, root->NW, parent);
    }

    else if (root->x <= newNode->x && root->y > newNode->y) {
        parent = root;
        addHelper(newNode, root->SE, parent);
    }

    else if (root->x <= newNode->x && root->y <= newNode->y) {
        parent = root;
        addHelper(newNode, root->NE, parent);
    }
}


void Quadtree::findNodeAndParent(string& id, Node* curr, Node* parent, Node*& found, Node*& foundParent) {
    if (found != nullptr || curr == nullptr) return;
    
    if (curr->id == id) {
        found = curr;
        foundParent = parent;
        return;
    }
    
    findNodeAndParent(id, curr->SE, curr, found, foundParent);
    if (found != nullptr) return;
    
    findNodeAndParent(id, curr->SW, curr, found, foundParent);
    if (found != nullptr) return;
    
    findNodeAndParent(id, curr->NE, curr, found, foundParent);
    if (found != nullptr) return;
    
    findNodeAndParent(id, curr->NW, curr, found, foundParent);
}

void Quadtree::request(int x, int y, int radius) {

    cout << "In Range: ";

    vector <string> visited;
    bool exist = false;
    bool isFirst = true;
    
    InRange(x, y, radius, root, visited, exist, isFirst);

    if (isEmpty() || !exist) {
        cout << "<None>";
    }

    cout << endl;

    cout << "Visited: ";

    for (int i = 0; i < visited.size(); i++) {

        cout << visited[i];
        if (i != visited.size() - 1) {
            cout << ",";
        }
    }
    cout << endl;
}

void Quadtree::InRange(int x, int y, int radius, Node* root, vector<string>& visited, bool& exist, bool& isFirst) {

    if (root == nullptr) {
        return;
    }

    if (intersects(root->minX, root->maxX, root->minY, root->maxY, x, y, radius)) {

        visited.push_back(root->id);

        double distance = sqrt(pow((root->x - x), 2) + pow((root->y - y), 2));
        
        if (distance <= double(radius)) { 

            
            if (!isFirst) {
                cout << ",";
            }
            
            cout << root->id;
            
            isFirst = false;
            exist = true;     
        }

        InRange(x, y, radius, root->SE, visited, exist, isFirst);
        InRange(x, y, radius, root->SW, visited, exist, isFirst);
        InRange(x, y, radius, root->NE, visited, exist, isFirst);
        InRange(x, y, radius, root->NW, visited, exist, isFirst);
    }
}



bool Quadtree::intersects(int minX, int maxX, int minY, int maxY, int circleX, int circleY, int radius) {
    
    int closestX = max(minX, min(circleX, maxX));
    
    
    int closestY = max(minY, min(circleY, maxY));

    
    int distanceX = circleX - closestX;
    int distanceY = circleY - closestY;

    
    int distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);

    
    return distanceSquared <= (radius * radius);
}


void Quadtree::nearest(int x, int y) {

    vector <string> visited;
    double dummy = INT_MAX;

    cout << "Nearest: ";

    if (isEmpty()) {
        cout << "<None>" << endl;
    }
    else {
        cout << nearestHelper(x, y, root, visited, dummy) << endl;
    }
    
    cout << "Visited: ";

    for (int i = 0; i < visited.size(); i++) {

        cout << visited[i];
        if (i != visited.size() - 1) {
            cout << ",";
        }
    }
    cout << endl;
    
}

const string Quadtree::nearestHelper(int x, int y, Node* root, vector<string>& visited, double& minDistance) {

    if (root == nullptr) {
        return "";
    }

    if (distanceToSubspace(x, y, root->minX, root->maxX, root->minY, root->maxY) <= minDistance) {
        
        visited.push_back(root->id);

        double distance = sqrt(pow((root->x - x), 2) + pow((root->y - y), 2));

        string parentBest;

        if (distance < minDistance) {
            minDistance = distance;
            parentBest = root->id;
        }

        string childBest;

        childBest = nearestHelper(x, y, root->SE, visited, minDistance);
        if (childBest != "") parentBest = childBest;

        childBest = nearestHelper(x, y, root->SW, visited, minDistance);
        if (childBest != "") parentBest = childBest;

        childBest = nearestHelper(x, y, root->NE, visited, minDistance);
        if (childBest != "") parentBest = childBest;

        childBest = nearestHelper(x, y, root->NW, visited, minDistance);
        if (childBest != "") parentBest = childBest;

        return parentBest;
    }
    return "";

}


double Quadtree::distanceToSubspace(int x, int y, int minX, int maxX, int minY, int maxY) {
    
    int closestX = max(minX, min(x, maxX));
    int closestY = max(minY, min(y, maxY));

    
    double distanceX = static_cast<double>(x - closestX);
    double distanceY = static_cast<double>(y - closestY);

    
    return sqrt((distanceX * distanceX) + (distanceY * distanceY));
}

void Quadtree::reinsertAndClean(Node* curr) {
    if (curr == nullptr) return;

    Node* se = curr->SE; 
    Node* sw = curr->SW; 
    Node* ne = curr->NE; 
    Node* nw = curr->NW;
    
    
    string c_id = curr->id; 
    int c_x = curr->x; 
    int c_y = curr->y;
    delete curr; 
    

    add(c_id, c_x, c_y);

  
    reinsertAndClean(se);
    reinsertAndClean(sw);
    reinsertAndClean(ne);
    reinsertAndClean(nw);
}