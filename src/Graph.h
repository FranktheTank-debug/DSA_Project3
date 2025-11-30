//
// Created by frank on 11/26/2025.
//

#include <string>
#include <vector>
#include <map>
#include <iterator>
#include <unordered_map>
#include <fstream>
#include <queue>
#include <sstream>
#include<set>
#include <tuple>
#include <vector>
#include <unordered_set>
#include <cctype>
class Graph;
using namespace std;
#ifndef GRAPH_H
#define GRAPH_H
#pragma once

//TODO test replaceClass , removeClass, the student system, shortest path, student zone, well just check every function added

struct compareD {
    bool operator()(const pair<int, int> a, const pair<int, int> b) {
        if (a.second > b.second) {
            return true;
        } else if (a.second == b.second && a.first < b.first) {
            return true;
        }

        return false;
    }
};
struct Edge{
    set<int> vertices;
    int weight;
    bool closed;
    bool exists = true;

    Edge(const int x, const int y, const int w) {
        vertices = {x,y};
        weight = w;
        closed = false;
    }

    void toggleClosed() {
        closed = !closed;
    }
    void removeEdge() {
        exists = false;
    }

};

class Student {
    private:
        int studentId = 0;
        string studentName;
        int residenceId;
        unordered_set<string> classCodes;
    public:

        Student() = default;

        Student(const int& studentId, const string& studentName, const int& residenceId, const unordered_set<string>& classCodes) {
            this->studentId = studentId;
            this->studentName = studentName;
            this->residenceId = residenceId;
            this->classCodes = classCodes;
        }

        void dropClass(const string& classCode) {
            classCodes.erase(classCode);
        }

        unordered_set<string> getClasses() {
            return classCodes;
        }

        void eraseClass(const string& classCode) {
            classCodes.erase(classCode);
        }

        void insertClass(const string& classCode) {
            classCodes.insert(classCode);
        }

        string getName() {
            return studentName;
        }

        int getResidenceId() const {
            return residenceId;
        }

        int getStudentId() const{
            return studentId;
        }
};

class Graph {
    private:
        unordered_map<int, vector<tuple<int, int, bool>>> adjList;
        unordered_map<int, Student> students;
        unordered_map<string, int> classes;
        vector<Edge> edges;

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


                if (isdigit(row[0][0]) && isdigit(row[1][0]) && isdigit(row.back()[0])) {
                    Edge edge(stoi(row[0]), stoi(row[1]), stoi(row.back()));
                    adjList[stoi(row[0])].emplace_back(stoi(row[1]), stoi(row.back()), true);
                    adjList[stoi(row[1])].emplace_back(stoi(row[0]), stoi(row.back()), true);
                }
                row = {};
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
                if (isdigit(row[1][0])) {
                    classes[row[0]] = stoi(row[1]);
                }


                row = {};
            }

            fin.close();
        }

        Graph(const string &edges_filepath, const string &classes_filepath){
                ParseCSV(edges_filepath, classes_filepath);
        }

        Graph() = default;

        void add_vertice(const int& x, const int& y, const int& w) {
            if (this->isConnected(x, y) == false) {
                adjList[x].emplace_back(y,w,true);
                adjList[y].emplace_back(x,w,true);
            }
        }

        bool toggle(const vector<int>& ids) {
            for (size_t i = 0; i < ids.size(); i+= 2) {
                const int x = ids[i];
                const int y = ids[i + 1];
                for (tuple<int,int,bool>& adj: adjList[x]) {
                    if (get<0>(adj) == y) {
                        get<2>(adj) = !get<2>(adj);
                        break;
                    }
                }
                for (tuple<int,int,bool>& adj: adjList[y]) {
                    if (get<0>(adj) == x) {
                        get<2>(adj) = !get<2>(adj);
                        break;
                    }
                }
            }
            return true;
        }

        string edgeStat(const int x,const int y) {
            if (adjList.find(x) == adjList.end()) {
                return "DNE";
            }else {
                for (tuple<int,int,bool> adj: adjList[x]) {
                    if (get<0>(adj) == y) {
                        if (get<2>(adj) == false) {
                            return "Closed";
                        }else {
                            return "Open";
                        }
                    }
                }
                return "DNE";
            }
        }

        bool isConnected(const int x, const int y) {
            if (adjList.find(x) == adjList.end() || adjList.find(y) == adjList.end()) {
                return false;
            }else {
                for (tuple<int,int,bool> adj: adjList[x]) {
                    if (get<0>(adj) == y) {
                        return true;
                    }
                }
                return false;
            }
        }

        bool replaceClass(const int& studentId, const string& classCode1, const string& classCode2) {
            if (students[studentId].getClasses().find(classCode1) == students[studentId].getClasses().end()) {
                return false;
            }else {
                students[studentId].eraseClass(classCode1);
                students[studentId].insertClass(classCode2);
                return true;
            }
        }

        bool removeClass(const string& classCode) {
            int classId = classes[classCode];
            if (adjList.find(classId) == adjList.end()) {
                return false;
            }else {
                for (tuple<int,int,bool> i: adjList[classId]) {
                    int otherId = get<0>(i);
                    for (auto it = adjList[otherId].begin(); it != adjList[otherId].end(); it++) {
                        if (get<0>(*it) == classId){
                            adjList[otherId].erase(it);
                        }
                    }
                }
                adjList.erase(classId);
                for (auto it = students.begin(); it != students.end(); ++it) {
                    dropClass(it->first, classCode);
                }
                return true;
            }


        }

        bool removeClass(int classId) {
            if (adjList.find(classId) == adjList.end()) {
                return false;
            }else {
                for (tuple<int,int,bool> i: adjList[classId]) {
                    int otherId = get<0>(i);
                    for (auto it = adjList[otherId].begin(); it != adjList[otherId].end(); it++) {
                        if (get<0>(*it) == classId){
                            adjList[otherId].erase(it);
                        }
                    }
                }
                adjList.erase(classId);
                return true;
            }
        }

        void removeStudent(const int& studentId) {
            students.erase(studentId);
        }

        void add_student(const int& studentId, const string& studentName, const int& residenceId, const unordered_set<string>& classCodes) {
            const Student student(studentId, studentName, residenceId, classCodes);
            students[studentId] = student;
        }

        void add_student(const Student& student) {
            students[student.getStudentId()] = student;
        }

        void dropClass(const int& studentId, const string& classCode) {
            students[studentId].dropClass(classCode);
            if (students[studentId].getClasses().empty()) {
                students.erase(studentId);
            }
        }

        //IMPORTANT TEST THESE FUNCTIONS
        unordered_map<string, int> shortestTime(const int& studentId) {
             unordered_map<string, int> shortestTime;
            Student student = students[studentId];
            const unordered_set<string> classVec = student.getClasses();
            vector<pair<int,int>> sp = shortestPath(student);
            for (const string& clas : classVec) {
                const int classId = classes[clas];
                shortestTime[clas] = sp[classId].first;
            }

            return shortestTime;
        }

        vector<pair<int,int>> shortestPath(const Student& student) {
            const int s = student.getResidenceId();

            priority_queue<pair<int,int>, vector<pair<int,int>>, compareD> p;
            vector<int> d(adjList.size() + 1);
            vector<pair<int,int>> pd(adjList.size() + 1);
            vector<tuple<int,int,bool>> adjS = adjList[s];
            for (int i = 0; i <= (int)adjList.size(); ++i) {
                if (i != student.getResidenceId()) {
                    d[i] = INT_MAX;
                }else {
                    d[i] = 0;
                }
                p.emplace(i, d[i]);
                pd[i] = make_pair(d[i], -1);
            }

            while (!p.empty()) {
                int u = p.top().first;
                int du = p.top().second;
                p.pop();
                if (du <= d[u]) {
                    for (auto adjV : adjList[u]) {
                        int x =0;
                        if (d[u] == INT_MAX) {
                            x = get<1>(adjV);
                        }else {
                            x = d[u] + get<1>(adjV);
                        }

                        int y = d[get<0>(adjV)];
                        int v = get<0>(adjV);
                        if (x < y && get<2>(adjV) == true) {
                            d[v] = x;
                            p.emplace(v, d[v]);
                            pd[v] = make_pair(d[v], u);
                        }
                    }
                }
            }
            return pd;
        }

        int minimumSpanningTree() {
            set<int> V;
            set<int> vS;
            for (const auto&[first, second] : adjList) {
                vS.insert(first);
            }

            V.insert(*vS.begin());
            vS.erase(*vS.begin());
            int total = 0;
            while (!vS.empty()) {
                int min = INT_MAX;
                int next = 0;
                for (int v : V) {
                    for (auto it : adjList[v]) {
                        if (get<1>(it) < min && V.find(get<0>(it)) == V.end()) {
                            min = get<1>(it);
                            next = get<0>(it);
                        }

                    }

                }
                V.insert(next);
                vS.erase(next);
                total += min;
            }
            return total;
        }

        int studentZone(const int& studentId) {
            Student student = students[studentId];
            vector<pair<int,int>> sp = shortestPath(student);
            const unordered_set<string> classVec = student.getClasses();
            Graph sub_graph;
            bool end = false;
            for (const string& clas : classVec) {
                end = false;
                const int classId = classes[clas];
                int v = classId;
                while (end != true) {
                    int u = sp[v].second;
                    int duW = sp[v].first;
                    int du = sp[u].first;
                    int w = duW - du;
                    sub_graph.add_vertice(v,u, w);
                    v = u;
                    if (v == student.getResidenceId()) {
                        end = true;
                    }
                }
            }

            return sub_graph.minimumSpanningTree();

        }

        bool studentExists(const int& studentId) {
            if(students.find(studentId) != students.end()) {
                return true;
            }
            return false;
        }


};


#endif //GRAPH_H
