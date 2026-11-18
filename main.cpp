#include <iostream>
#include "DecisionTree.h"
int main() {

    DecisionTree tree("../Characters.txt");
    tree.playGame();
    DecisionNode *n = tree.find("1010");
    cout << n->name << endl;
    return 0;
}