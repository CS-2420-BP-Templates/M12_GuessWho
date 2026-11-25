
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
    Node* current = root;

    for (char bit : binaryTraits) {
        if (current == nullptr) {
            return "";
        }

        if (bit == YES) {
            current = current->yes;
        }
        else if (bit == NO) {
            current = current->no;
        }
        else {
            return "";  // Invalid binary character
        }
    }

    if (current == nullptr) {
        return "";
    }

    return current->name;
}


// Insert a person into the appropriate leaf
void GuessWhoTree::insertPerson(
                                string name,
                                string binaryTraits) {
    Node* current = root;

    for (int i = 0; i < binaryTraits.length(); ++i) {
        char bit = binaryTraits[i];

        // Determine what the NEXT node should be (next question, or empty if leaf)
        std::string nextQuestion = (i + 1 < questions.size()) ? questions[i+1]: "";

        if (bit == YES) {
            if (current->yes == nullptr) {
                current->yes = new Node(nextQuestion);
            }
            current = current->yes;
        } else { // bit == NO
            if (current->no == nullptr) {
                current->no = new Node(nextQuestion);
            }
            current = current->no;
        }
    }

    // At the end of the binary path, we are at the leaf: store the person!
    current->name = name;
}


// Play the guessing game
void GuessWhoTree::playGame() {
    Node* current = root;
    char answer;

    while (current != nullptr && !current->question.empty()) {

        cout << "Does the person " << current->question << "?" << endl;
        cout << "1. Yes\n2. No" << endl;

        cin >> answer;
        answer--;
        if (answer == YES) {
            current = current->yes;
        }
        else if (answer == NO) {
            current = current->no;
        }
        else {
            cout << "Please enter 1 or 2." << endl;
        }
    }

    if (current != nullptr && !current->name.empty()) {
        cout << "Your person is: " << current->name << "!\n";
    }
    else {
        cout << "No person matches those traits!\n";
    }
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
