
#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "../GuessWhoTree.h"

using namespace std;


TEST_CASE("DecisionTree loads people from file") {
    GuessWhoTree tree;

    tree.processFile("test_people.txt");

    SECTION("Harry can be found") {
        Node* result = tree.find("YYY");

        REQUIRE(result != nullptr);
        REQUIRE(result->name == "Harry");
    }

    SECTION("Hermione can be found") {
        Node* result = tree.find("YYN");

        REQUIRE(result != nullptr);
        REQUIRE(result->name == "Hermione");
    }

    SECTION("Ron can be found") {
        Node* result = tree.find("YNY");

        REQUIRE(result != nullptr);
        REQUIRE(result->name == "Ron");
    }

    SECTION("Draco can be found") {
        Node* result = tree.find("NNY");

        REQUIRE(result != nullptr);
        REQUIRE(result->name == "Draco");
    }
}

TEST_CASE("DecisionTree search handles missing combinations") {
    GuessWhoTree tree;

    tree.processFile("test_people.txt");

    SECTION("Returns nullptr when no person matches") {
        Node* result = tree.find("NNN");

        REQUIRE(result == nullptr);
    }

    SECTION("Returns nullptr for another missing combination") {
        Node* result = tree.find("NYN");

        REQUIRE(result == nullptr);
    }
}

TEST_CASE("DecisionTree search follows YES and NO branches") {
    GuessWhoTree tree;

    tree.processFile("test_people.txt");

    SECTION("First answer determines the first branch") {
        REQUIRE(tree.find("YYY")->name == "Harry");
        REQUIRE(tree.find("NNY")->name == "Draco");
    }

    SECTION("Second answer determines the second branch") {
        REQUIRE(tree.find("YYN")->name == "Hermione");
        REQUIRE(tree.find("YNY")->name == "Ron");
    }
}


TEST_CASE("Find locates the correct person") {
    GuessWhoTree tree;
    tree.processFile("test_people.txt");

    REQUIRE(tree.find("1110")->name == "Mina");
    REQUIRE(tree.find("0001")->name == "Quinn");
    REQUIRE(tree.find("0101")->name == "Casey");
    REQUIRE(tree.find("1111")->name == "Riley");
    REQUIRE(tree.find("1011")->name == "Cameron");
    REQUIRE(tree.find("0010")->name == "Avery");
    REQUIRE(tree.find("0111")->name == "Dakota");
    REQUIRE(tree.find("0000")->name == "Jamie");
    REQUIRE(tree.find("0110")->name == "Sam");
    REQUIRE(tree.find("1101")->name == "Jordan");
    REQUIRE(tree.find("1001")->name == "Reese");
    REQUIRE(tree.find("1100")->name == "Drew");
    REQUIRE(tree.find("1000")->name == "Morgan");
    REQUIRE(tree.find("0100")->name == "Skyler");
    REQUIRE(tree.find("1010")->name == "Alex");
    REQUIRE(tree.find("0011")->name == "Taylor");
}