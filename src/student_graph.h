//
// Created by frank on 11/26/2025.
//
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include<set>

using namespace std;
#ifndef STUDENT_GRAPH_H
#define STUDENT_GRAPH_H

struct roadInfo {
    int desId;
    int weight;
    bool closed;
    roadInfo(const int& id, const int& time) {
        desId = id;
        weight = time;
        closed = false;
    }

    void toggle() {
        this->closed = !closed;
    }

};


class Student_Schedule {
    private:
        string studentName;
        int studentID;
        map<int, vector<roadInfo>> studentMap;
        unordered_map<string, int> classes;
        unordered_map<set<int>, int> edges;
    public:
        void ParseCSV(const string &edges_filepath, const string &classes_filepath) {
            fstream fin;
            fin.open(edges_filepath, ios::in);
            vector<string> row;
            string line, word;
            while (getline(fin, line)) {
                stringstream ss(line);
                while (std::getline(ss, word, ',')) {
                    row.push_back(word);
                }
                set<int> key = {stoi(row[0]), stoi(row[1])};
                edges[key] = stoi(row.back());
            }

            row.clear();
            line = "";
            word = "";
            fin.close();
            fin.open(classes_filepath, ios::in);
            while (getline(fin, line)) {
                stringstream ss(line);
                while (std::getline(ss, word, ',')) {
                    row.push_back(word);
                }
                classes[row[0]] = stoi(row.back());
            }

            fin.close();
        }

        Student_Schedule(const string& studentName, const int& studentID, const string& edge_file_path, const string& classes_file_path) {
            ParseCSV(edge_file_path, classes_file_path);
            this->studentName = studentName;
            this->studentID = studentID;
        }

        Student_Schedule(const string& studentName, const int& studentID, int& residenceID, const vector<string>& classCodes, const string& edge_file_path, const string& classes_file_path) {
            ParseCSV(edge_file_path, classes_file_path);
            this->studentName = studentName;
            this->studentID = studentID;
            for (int i = 0; i < classCodes.size(); i++) {
                const int classId = classes[classCodes[i]];
                const int timeWeight = edges[{studentID, classId}];
                add_edge(studentID, classId, timeWeight);
            }
        }

        void add_edge(const int&  name1, const int& name2,int time) {
            studentMap[name1].emplace_back(name2, time);
            studentMap[name2].emplace_back(name1, time);
        }

        bool drop(const string& classCode) {
            int classId = classes[classCode];
            if (studentMap.find(classId) != studentMap.end()) {
                vector<roadInfo>& vecC = studentMap[classId];
                for (roadInfo& src : vecC) {
                    vector<roadInfo>& vec = studentMap[src.desId];
                    vector<roadInfo> vec2;
                    for (roadInfo& road : vec) {
                        if (road.desId != classId) {
                            vec2.push_back(road);
                        }
                    }
                    vec = vec2;
                }
                studentMap.erase(classId);
                return true;
            } else {
                return false;
            }
        }


};

#endif //STUDENT_GRAPH_H
