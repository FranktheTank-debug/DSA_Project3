//
// Created by frank on 11/28/2025.
//
#include <catch2/catch_test_macros.hpp>
#include <Graph.h>
#include <iostream>

// change if you choose to use a different header name
//Fix minimum spanning tree
//Make
using namespace std;

TEST_CASE("Incorrect commands", "[IC]") {
    Graph graph("../data/edges.csv", "../data/classes.csv");

    //Inserts
    REQUIRE(graph.insert({ "\"A11y\"", "45679999", "1", "1", "COP3530"}) == false);
    REQUIRE(graph.insert({"\"Ally\"", "9", "1", "1", "COP3530"}) == false);
    REQUIRE(graph.insert({"\"Ally\"", "45679999", "1", "1", "COP3530", "PHY2049"}) == false);
    REQUIRE(graph.insert({"\"Ally\"", "45679999", "1", "2", "COP3530", "2049"}) == false);
    REQUIRE(graph.insert({"\"Ally\"", "45679999", "1", "3", "COP3530", "PHY2049"}) == false);

}

TEST_CASE("Edge Cases", "[EC]") {
    Graph graph("../data/edges.csv", "../data/classes.csv");
    REQUIRE(graph.removeStudent("45679999") == false);
    REQUIRE(graph.dropClass("45679999", "COP3530") == false);
    REQUIRE(graph.insert({"\"Ally\"", "45679999", "1", "1", "COP3530"}) == true);
    REQUIRE(graph.dropClass("45679999", "BRU2049") == false);
}

TEST_CASE("Class Commands", "[CC]") {
    Graph graph("../data/edges.csv", "../data/classes.csv");
    REQUIRE(graph.insert({"\"Frank Ascencio\"", "88889999", "1", "2", "COP3530", "CDA3101"}) == true);
    REQUIRE(graph.dropClass("88889999", "COP3530") == true);
    unordered_set<string> expectedClasses = {"CDA3101"};
    unordered_set<string> actualClasses = graph.getStudent(88889999)->getClasses();
    REQUIRE(actualClasses == expectedClasses);

    REQUIRE(graph.removeClass("CDA3101") == 1);
    REQUIRE(graph.getStudent(88889999) == nullptr);

    REQUIRE(graph.insert({"\"Frank Ascencio\"", "88889999", "1", "2", "COP3530", "CDA3101"}) == true);
    REQUIRE(graph.removeClass("CDA3101") == 1);
    expectedClasses = {"COP3530"};
    actualClasses = graph.getStudent(88889999)->getClasses();
    REQUIRE(actualClasses == expectedClasses);

    REQUIRE(graph.removeStudent("88889999") == true);
    REQUIRE(graph.getStudent(88889999) == nullptr);

    REQUIRE(graph.insert({"\"Frank Ascencio\"", "88889999", "1", "2", "COP3530", "CDA3101"}) == true);
    REQUIRE(graph.replaceClass("88889999", "CDA3101", "PHY2049") == true);
    expectedClasses = {"COP3530", "PHY2049"};
    actualClasses = graph.getStudent(88889999)->getClasses();
    REQUIRE(actualClasses == expectedClasses);
}

TEST_CASE("printShortestEdge") {
    Graph graph("../data/edges.csv", "../data/classes.csv");
    REQUIRE(graph.insert({"\"Frank Ascencio\"", "88889999", "3", "2", "COP3502", "PHY2049"}) == true);
    map<string , int> expected = {{"COP3502", 19}, {"PHY2049", 17}};
    map<string, int> actual = graph.shortestTime(88889999);
    REQUIRE(actual == expected);

    graph.toggle({56 , 49});
    expected["PHY2049"] = -1;
    actual = graph.shortestTime(88889999);
    REQUIRE(actual == expected);
}
