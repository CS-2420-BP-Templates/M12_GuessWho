
#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../GuessWhoTree.h"

using namespace std;


using namespace std;

TEST_CASE("Insert and search with one question") {
    vector<string> questions = {
        "Does the person wear glasses?"
    };

    GuessWhoTree tree(questions);

    tree.insertPerson("Alice", "1");
    tree.insertPerson("Bob", "0");

    SECTION("Find people on the Yes branch") {
        REQUIRE(tree.search("1") == "Alice");
    }

    SECTION("Find people on the No branch") {
        REQUIRE(tree.search("0") == "Bob");
    }
}

TEST_CASE("Insert and search with multiple questions") {
    vector<string> questions = {
        "Does the person wear glasses?",
        "Does the person have brown hair?",
        "Does the person have a beard?"
    };

    GuessWhoTree tree(questions);

    tree.insertPerson("Alice", "101");
    tree.insertPerson("Bob", "110");
    tree.insertPerson("Charlie", "001");
    tree.insertPerson("Diana", "111");

    SECTION("Find people using their binary traits") {
        REQUIRE(tree.search("101") == "Alice");
        REQUIRE(tree.search("110") == "Bob");
        REQUIRE(tree.search("001") == "Charlie");
        REQUIRE(tree.search("111") == "Diana");
    }
}

TEST_CASE("Insert people into different branches of the tree") {
    vector<string> questions = {
        "Does the person wear glasses?",
        "Does the person have brown hair?",
        "Does the person have a beard?"
    };

    GuessWhoTree tree(questions);

    tree.insertPerson("Alice", "000");
    tree.insertPerson("Bob", "001");
    tree.insertPerson("Charlie", "010");
    tree.insertPerson("Diana", "011");
    tree.insertPerson("Ethan", "100");
    tree.insertPerson("Frank", "101");
    tree.insertPerson("Grace", "110");
    tree.insertPerson("Henry", "111");

    SECTION("Search finds people in all eight paths") {
        REQUIRE(tree.search("000") == "Alice");
        REQUIRE(tree.search("001") == "Bob");
        REQUIRE(tree.search("010") == "Charlie");
        REQUIRE(tree.search("011") == "Diana");
        REQUIRE(tree.search("100") == "Ethan");
        REQUIRE(tree.search("101") == "Frank");
        REQUIRE(tree.search("110") == "Grace");
        REQUIRE(tree.search("111") == "Henry");
    }
}

TEST_CASE("Search for a person who was not inserted") {
    vector<string> questions = {
        "Does the person wear glasses?",
        "Does the person have brown hair?",
        "Does the person have a beard?"
    };

    GuessWhoTree tree(questions);

    tree.insertPerson("Alice", "101");
    tree.insertPerson("Bob", "110");
    tree.insertPerson("Charlie", "001");

    SECTION("Search returns empty string for an unused path") {
        REQUIRE(tree.search("000") == "");
        REQUIRE(tree.search("010") == "");
        REQUIRE(tree.search("011") == "");
        REQUIRE(tree.search("100") == "");
    }
}

TEST_CASE("Search handles invalid binary traits") {
    vector<string> questions = {
        "Does the person wear glasses?",
        "Does the person have brown hair?",
        "Does the person have a beard?"
    };

    GuessWhoTree tree(questions);

    tree.insertPerson("Alice", "101");

    SECTION("Search returns empty string for invalid characters") {
        REQUIRE(tree.search("10A") == "");
        REQUIRE(tree.search("ABC") == "");
        REQUIRE(tree.search("12") == "");
    }
}

TEST_CASE("Search handles incomplete or excessive paths") {
    vector<string> questions = {
        "Does the person wear glasses?",
        "Does the person have brown hair?",
        "Does the person have a beard?"
    };

    GuessWhoTree tree(questions);

    tree.insertPerson("Alice", "101");
    tree.insertPerson("Bob", "110");

    SECTION("An incomplete path does not return a person") {
        REQUIRE(tree.search("1") == "");
        REQUIRE(tree.search("10") == "");
    }

    SECTION("A path longer than the tree returns empty string") {
        REQUIRE(tree.search("1011") == "");
        REQUIRE(tree.search("1100") == "");
    }
}