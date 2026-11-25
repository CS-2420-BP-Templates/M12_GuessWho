# Guess Who

## Project Overview

In this project, you will implement a binary decision tree that can identify a person based on a series of Yes/No questions. The program will read a list of questions and people from a file, build a binary tree, and allow a user to play a guessing game.

Each question represents a decision in the tree. Depending on the answer, the program follows either the Yes branch or the No branch. When the program reaches a leaf node, it will identify the person associated with that combination of answers.

You will implement the methods responsible for inserting people into the tree, searching the tree, and playing the game.

## How the Program Works

The program uses a list of questions and a list of people with their answers to build a decision tree.

Each person's answers are represented using a binary string:

- `1` represents Yes.
- `0` represents No.

For example, if the questions are:

1. Does the person wear glasses?
2. Does the person have brown hair?
3. Does the person have a beard?

The binary string `101` represents the answers:

- Yes, the person wears glasses.
- No, the person does not have brown hair.
- Yes, the person has a beard.

The tree follows the Yes/No branches for these answers until it reaches a leaf containing the person's name.

## File Format

The program reads its questions and people from a text file. The file contains the number of questions, followed by the questions, followed by the people and their binary answers.

Example:

```text
3
Does the person wear glasses?
Does the person have brown hair?
Does the person have a beard?
Alice,101
Bob,110
Charlie,001
Diana,111
```

The number at the beginning of the file indicates how many questions are in the file. Each person is listed on a separate line, followed by a comma and their binary answer string.

All people must have a binary answer for each question. The questions must be listed before the people in the file.

## Required Methods

You will implement the following three methods in `GuessWhoTree`.

### 1. `insertPerson()`

```cpp
void insertPerson(string name, string binaryTraits);
```

This method inserts a person into the appropriate location in the binary tree based on their binary traits.

Requirements:

- Begin at the root of the tree.
- Examine each character in the binary trait string.
- Follow the Yes branch when the trait is `1`.
- Follow the No branch when the trait is `0`.
- Create a new node when the required branch does not exist.
- Continue traversing until all traits have been processed.
- Store the person's name in the leaf node at the end of the path.

People with similar answers will share branches of the tree. Your method should reuse existing nodes whenever possible rather than creating duplicate paths.

### 2. `search()`

```cpp
string search(const string& binaryTraits);
```

This method searches the tree using a binary trait string and returns the name of the person located at the end of that path.

Requirements:

- Begin at the root.
- Follow the Yes branch for `1`.
- Follow the No branch for `0`.
- Continue until all binary traits have been processed.
- Return the person's name if a person is found at the end of the path.
- Return an empty string if the path does not lead to a person.

This method will be used to verify that people were inserted into the correct locations in the tree.

### 3. `playGame()`

```cpp
void playGame();
```

This method allows a user to play the Guess Who game using the decision tree.

Requirements:

- Begin at the root of the tree.
- Display the question stored in the current node.
- Ask the user to answer Yes or No.
- Follow the appropriate branch based on the user's answer.
- Continue asking questions until a leaf node is reached.
- Display the name of the person at the leaf.
- Display an appropriate message if no person matches the answers.

The game should use the tree to determine which questions to ask and should not simply display every question in order.

