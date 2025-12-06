#include <iostream>
#include <Graph.h>

using namespace std;

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

int main() {
    Graph graph("../data/edges.csv", "../data/classes.csv");
    int commandAmount;
    cin >> commandAmount;
    cin.ignore();  // clear leftover newline after reading commandAmount
    for (int i = 0; i < commandAmount; i++) {

        // Read full command line
        string line;
        getline(cin, line);

        // Split command by spaces
        stringstream ss(line);
        vector<string> commandP;
        string param;

        while (ss >> param) {
            commandP.push_back(param);
        }

        if (commandP.empty()) continue;

        string command = commandP[0];
        bool success = false;

        if (command == "insert") {
            commandP.erase(commandP.begin());
            success = graph.insert(commandP);
            cout << (success ? "successful" : "unsuccessful") << endl;
        }

        else if (command == "remove") {
            success = graph.removeStudent(commandP[1]);
            cout << (success ? "successful" : "unsuccessful") << endl;
        }

        else if (command == "dropClass") {
            success = graph.dropClass(commandP[1], commandP[2]);
            cout << (success ? "successful" : "unsuccessful") << endl;
        }

        else if (command == "replaceClass") {
            success = graph.replaceClass(
                commandP[1], commandP[2], commandP[3]
            );
            cout << (success ? "successful" : "unsuccessful") << endl;
        }

        else if (command == "removeClass") {
            cout <<graph.removeClass(commandP[1]) << endl;
        }

        else if (command == "toggleEdgesClosure") {
            int n = stoi(commandP[1]);
            vector<int> ids;
            for (int j = 0; j < n; j++)
                ids.push_back(stoi(commandP[j + 2]));

            graph.toggle(ids);
            cout << "successful" << endl;
        }

        else if (command == "checkEdgeStatus") {
            cout << graph.edgeStat(stoi(commandP[1]), stoi(commandP[2])) << endl;
        }


        else if (command == "isConnected") {
            bool con = graph.isConnected(stoi(commandP[1]), stoi(commandP[2]));
            cout << (con ? "successful" : "unsuccessful") << endl;
        }



        else if (command == "printShortestEdges") {
            auto result = graph.shortestEdgeInfo(stoi(commandP[1]));
            string name = result.first;
            auto classMap = result.second;

            cout << "Name: " << name << endl;

            for (auto &entry : classMap) {
                cout << entry.first << " Total Time: " << entry.second << endl;
            }
        }

        else if (command == "printStudentZone") {
            auto result = graph.studentZoneInfo(stoi(commandP[1]));
            cout << "Student Zone Cost For: " << result.first << ": " << result.second << endl;
        }

        else {
            cout << "unsuccessful" << endl;
        }

    }
}
