//
// Created by kmurphy on 11/10/2026.
//

#ifndef GUESSWHO_DECISIONTREE_H
#define GUESSWHO_DECISIONTREE_H
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;


enum Decision{NO = '0', YES = '1'};

struct Node {
    string question = "";
    string name = "";
    Node* yes = nullptr;
    Node* no = nullptr;
};


class GuessWhoTree {
    public:
        GuessWhoTree(){  }
        GuessWhoTree(string file){  processFile(file);}
        GuessWhoTree(const std::vector<std::string>& attrList) : questions(attrList) {
            root = new Node(questions[0]);
        }

        void processFile(string fileName);
        void insertPerson(string person, string options);
        string search(const string& binaryTraits) ;
        void destroyTree(Node * node);
        void playGame();
        ~GuessWhoTree(){ destroyTree(root);};
private:
    Node * root = nullptr;
    std::vector<std::string> questions;
};



#endif //GUESSWHO_DECISIONTREE_H
