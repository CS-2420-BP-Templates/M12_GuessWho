#include <iostream>
#include "GuessWhoTree.h"
int main() {

    GuessWhoTree tree("../test_people.txt");
    tree.playGame();

    return 0;
}