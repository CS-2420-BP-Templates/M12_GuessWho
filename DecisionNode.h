//
// Created by kmurphy on 11/10/2026.
//

#ifndef GUESSWHO_DECISIONNODE_H
#define GUESSWHO_DECISIONNODE_H
#include <string>
#include "Person.h"

using namespace std;

struct DecisionNode {
    DecisionNode () {

        name = "";
    }
    DecisionNode (string name) {

        this->name = name;
    }


    string name;

    DecisionNode * yes = nullptr;
    DecisionNode * no = nullptr;
};

#endif //GUESSWHO_DECISIONNODE_H
