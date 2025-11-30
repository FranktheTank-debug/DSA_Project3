//
// Created by frank on 11/28/2025.
//
#include <catch2/catch_test_macros.hpp>
#include <Graph.h>
#include <iostream>

// change if you choose to use a different header name

using namespace std;

TEST_CASE("toggleTest", "[graph]") {
    Graph graph("../data/edges.csv", "../data/classes.csv");
    REQUIRE(graph.edgeStat(50,50) == "DNE");
    REQUIRE(graph.edgeStat(13,14) == "Open");
    REQUIRE(graph.edgeStat(14,13) == "Open");
    graph.toggle({13, 14});
    REQUIRE(graph.edgeStat(13,14) == "Closed");
    REQUIRE(graph.edgeStat(14,13) == "Closed");
    REQUIRE(graph.isConnected(13, 14) == true);
    REQUIRE(graph.isConnected(14, 13) == true);
    graph.removeClass(13);
    REQUIRE(graph.edgeStat(13,14) == "DNE");
    REQUIRE(graph.edgeStat(14,13) == "DNE");
    REQUIRE(graph.isConnected(13, 14) == false);
    REQUIRE(graph.isConnected(14, 13) == false);
}

TEST_CASE("studentTests", "[student]") {
    //Small Graph test
    Graph smallGraph("../data/small_edges.csv", "../data/small_classes.csv");
    smallGraph.add_student(1, "first", 1, {"C4", "C5"});
    Student student(1, "first", 1, {"C4", "C5"});
    REQUIRE(smallGraph.studentExists(1) == true);

    unordered_map<string, int> expected({
        std::make_pair("C5", 4),
        std::make_pair("C4", 3)
    });
    unordered_map<string, int> actual = smallGraph.shortestTime(1);
    REQUIRE(actual== expected);
    int actualInt = smallGraph.studentZone(1);
    REQUIRE(actualInt == 4);

    actualInt = smallGraph.minimumSpanningTree();
    REQUIRE(actualInt == 7);
}

TEST_CASE("mainStudent", "[studentMain]") {
    //Main graph test
    Graph graph("../data/edges.csv", "../data/classes.csv");
    graph.add_student(1, "first", 3, {"COP3502", "COP3503", "COT3100"});
    REQUIRE(graph.studentExists(1) == true);

    unordered_map<string, int> expected({
    make_pair("COP3502", 19),
    make_pair("COP3503", 19),
        make_pair("COT3100", 19),
    });
    unordered_map<string, int> actual = graph.shortestTime(1);
    REQUIRE(actual== expected);
    int actualInt = graph.studentZone(1);
    REQUIRE(actualInt == 19);

    graph.add_student(2, "second", 3, {"COP3503", "PHY2049"});
    expected = {
        make_pair("COP3503", 19),
        make_pair("PHY2049", 17),
    };

    actual = graph.shortestTime(2);
    REQUIRE(actual== expected);
    actualInt = graph.studentZone(2);
    REQUIRE(actualInt == 29);

    graph.dropClass(1, "COT3100");
    graph.replaceClass(1,"COP3502", "PHY2049" );
    actual = graph.shortestTime(1);
    REQUIRE(actual== expected);
    actualInt = graph.studentZone(1);
    REQUIRE(actualInt == 29);
}

