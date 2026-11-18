//
// Created by kmurphy on 11/10/2026.
//

#ifndef GUESSWHO_DECISIONTREE_H
#define GUESSWHO_DECISIONTREE_H
#include <iostream>
#include <fstream>

using namespace std;

#include "DecisionNode.h"

enum Decision{NO = '0', YES = '1'};

class DecisionTree {
    public:
        DecisionTree(string file){  processFile(file);}
        void processFile(string fileName);
        void buildTree(DecisionNode * node, int level);
        void insertPerson(DecisionNode * node, string person, string options);
        DecisionNode * find(string options);
        void destroyTree(DecisionNode * node);
        void playGame();
        ~DecisionTree(){ destroyTree(root);};
private:
    DecisionNode * root = nullptr;
    int numQuestions = 0;
    vector<string> questions;
    DecisionNode * find(string options, DecisionNode * node);
};



void DecisionTree::processFile(string filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file" << endl;
        return;
    }

    numQuestions = 0;
    file >> numQuestions;
    file.ignore();
    string question;
    cout << "Pick a person, but don't say who it is"<< endl;
    cout << left << setw(16) << "Name";;
    for (int i = 0; i < numQuestions; i++) {
        getline(file, question);
        questions.push_back(question);
        cout << setw(16)<< question;
    }
    cout << endl;
    root = new DecisionNode();
    buildTree(root, 0);

    string name, options;
    while ( getline(file, name, ',')) {
        getline(file, options, '\n');
        insertPerson(root, name, options);
        cout << setw(16)<< name;
        for (auto ch: options) {
            cout << setw(16) << (options[0] == YES ? "YES" : "NO");
        }
            cout <<  endl;
    }
}


DecisionNode * DecisionTree::find(string options) {
    return find(options, root);
}



DecisionNode * DecisionTree::find(string options, DecisionNode * node) {
    if (options.empty()) {
        return node;
    }

    if (node == nullptr) {
        return nullptr;
    }

    if (options[0] == YES) {
        return find(options.substr(1), node->yes);
    }
    else {
        return find(options.substr(1), node->no);
    }
}

void DecisionTree::buildTree(DecisionNode * node, int level) {
    if (level >= numQuestions-1) {
        return;
    }

    node->yes = new DecisionNode();
    node->no = new DecisionNode();

    buildTree(node->yes, level + 1);
    buildTree(node->no, level + 1);
}


void DecisionTree::insertPerson(DecisionNode * node, string person, string options) {

    if (options[0] == YES) {
        if (node->yes == nullptr) {
            node->yes = new DecisionNode(person);
        }
        else {
            insertPerson(node->yes, person, options.substr(1));
        }
    }
    else {
        if (node->no == nullptr) {
            node->no = new DecisionNode(person);
        }
        else {
            insertPerson(node->no, person, options.substr(1));
        }
    }
}

void DecisionTree::playGame() {
    DecisionNode *current = root;
    char answer;

    for (auto q: questions) {
        cout << "Does the person " << q << "?" << endl;
        cout << "1. Yes\n2. No" << endl;
        cin >> answer;
        if (answer == YES) {
            current = current->yes;
        }
        else {
            current = current->no;
        }

    }
    if (current != nullptr) {
        std::cout << "Your person is: " << current->name << "!\n";
    } else {
        std::cout << "No person matches those traits!\n";
    }

}


void DecisionTree::destroyTree(DecisionNode * node) {
    if (node == nullptr) return;
    destroyTree(node->yes);
    destroyTree(node->no);
    delete node;
}


#endif //GUESSWHO_DECISIONTREE_H
