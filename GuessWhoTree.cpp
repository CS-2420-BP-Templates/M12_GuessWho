
#include "GuessWhoTree.h"
#include <iostream>

using std::cout;
using std::string;
using std::endl;


void GuessWhoTree::processFile(string filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file" << endl;
        return;
    }
    int numQuestions = 0;
    // Read the number of questions
    file >> numQuestions;
    file.ignore();

    // Read questions into a temporary vector
    questions.clear();
    string question;

    for (int i = 0; i < numQuestions; i++) {
        getline(file, question);
        questions.push_back(question);
    }

    root = new Node();
    root->question = questions[0];

    // Read people and their answers
    string name, binaryTraits;

    while (getline(file, name, ',')) {
        getline(file, binaryTraits);

        insertPerson(name, binaryTraits);
    }
    file.close();
}


string GuessWhoTree::search(const string& binaryTraits) {
    //TODO Complete the search: This method searches the tree using a binary trait string and
    // returns the name of the person located at the end of that path.

}


// Insert a person into the appropriate leaf
void GuessWhoTree::insertPerson(string name, string binaryTraits) {
    //TODO: Complete the InsertPerson: This method inserts a person into the appropriate
    // location in the binary tree based on their binary traits.

}


// Play the guessing game
void GuessWhoTree::playGame() {
    // This method allows a user to play the Guess Who game using the decision tree.

}


// Destroy the tree recursively
void GuessWhoTree::destroyTree(Node* node) {
    if (node == nullptr) {
        return;
    }

    destroyTree(node->yes);
    destroyTree(node->no);

    delete node;
}
