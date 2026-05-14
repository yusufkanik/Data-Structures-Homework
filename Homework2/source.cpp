#include <iostream>
#include "Quadtree.h"
#include <string>
#include <fstream>
#include <sstream>

using namespace std;


void operations(Quadtree& tree) {

    ifstream operations;

    operations.open("operations.txt");

    string line;

    while (getline(operations, line)) {

        istringstream info(line);

        string keyword;

        info >> keyword;

        if (keyword == "PRINT") {
            tree.print();
        }

        else if (keyword == "ADD") {

            string id;
            int x;
            int y;
            info >> id >> x >> y;

            tree.add(id, x, y);
        }

        else if (keyword == "REMOVE") {

            string id;
            info >> id;

            tree.remove(id);
        }

        else if (keyword == "REQUEST") {

            int x;
            int y;
            int radius;

            info >> x >> y >> radius;

            tree.request(x, y, radius);
        }
        else if (keyword == "NEAREST") {

            int x;
            int y;

            info >> x >> y;

            tree.nearest(x, y);
        }

    }
    operations.close();
}

int main() {

    ifstream driver;

    driver.open("drivers.txt");

    int maxX;
    int maxY;

    string garbage;
    driver >> maxX >> maxY;
    getline(driver, garbage);

    Quadtree tree(maxX, maxY);

    string line;
    
    while (getline(driver, line)) {

        string id;
        int x;
        int y;
        istringstream info(line);

        info >> id >> x >> y;
        
        tree.add(id, x, y);

    }
    driver.close();

    operations(tree);

    return 0;
}