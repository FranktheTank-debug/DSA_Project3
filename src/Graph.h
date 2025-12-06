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


bool isClassCode(const string& classCode) {
    //Checks classcode using the structure of 7 character, 3 first are letters and then the rest digits
    if (classCode.size() != 7) {
        for (int i = 0; i < classCode.size(); i++) {
            if (i < 3) {
                if (!isalpha(classCode[i])) {
                    return false;
                }
            }else {
                if (!isdigit(classCode[i])) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool isNumber(const string& locationID) {
    //Checks if the location is a valid number
    for (char c : locationID) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

bool isStudentID(const string& studentID) {
    //Checks if student ID is a valid number and if it has 8 characters
    if (studentID.size() != 8) {
        return false;
    }

    for (char c : studentID) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}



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

        bool dropClass(const string& classCode) {
            if (classCodes.find(classCode) == classCodes.end()) {
                return false;
            }
            classCodes.erase(classCode);
            return true;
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
        int maxNodeVal =0;
    public:

        void ParseCSV(const string &edges_filepath, const string &classes_filepath) {
            fstream fin;
            fin.open(edges_filepath, ios::in);
            vector<string> row;
            string line, word;
            while (getline(fin, line)) {
                stringstream ss(line);
                while (getline(ss, word, ',')) {
                    row.push_back(word);
                }


                if (isdigit(row[0][0]) && isdigit(row[1][0]) && isdigit(row.back()[0])) {
                    adjList[stoi(row[0])].emplace_back(stoi(row[1]), stoi(row.back()), true);
                    adjList[stoi(row[1])].emplace_back(stoi(row[0]), stoi(row.back()), true);
                    if (maxNodeVal < stoi(row[0])) {
                        maxNodeVal = stoi(row[0]);
                    }

                    if (maxNodeVal < stoi(row[1])) {
                        maxNodeVal = stoi(row[1]);
                    }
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

        static void add_vertice(const int& x, const int& y, const int& w, unordered_map<int, vector<tuple<int, int, bool>>>& subgraphs) {
                if (isEdge(x, y, subgraphs) == false) {
                    subgraphs[x].emplace_back(y,w,true);
                    subgraphs[y].emplace_back(x,w,true);
                }
        }

        void toggle(const vector<int>& ids) {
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
        }

        void toggle(const vector<string>& classCodes) {
            for (size_t i = 0; i < classCodes.size(); i+= 2) {
                const int x = classes[classCodes[i]];
                const int y = classes[classCodes[i + 1]];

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
        }

        string edgeStat(const int x,const int y) {
            auto it = adjList.find(x);
            if (it == adjList.end()) {
                return "DNE";
            }else {
                for (tuple<int,int,bool> adj: it->second) {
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
            //Perform BFS until you find the edge you want
            set<int> visited;
            queue<int> q;
            q.push(x);
            visited.emplace(x);

            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (auto &n : adjList[v]) {
                    if (visited.count(get<0>(n)) == 0 && get<2>(n) == true) {
                        if (get<0>(n) == y) {
                            return true;
                        }
                        visited.insert(get<0>(n));
                        q.push(get<0>(n));
                    }
                }
            }
            return false;
        }

        static bool isEdge(const int x, const int y, unordered_map<int, vector<tuple<int, int, bool>>>& subgraphs) {
            if (subgraphs.find(x) == subgraphs.end() || subgraphs.find(y) == subgraphs.end()) {
                return false;
            }else {
                for (tuple<int,int,bool> adj: subgraphs[x]) {
                    if (get<0>(adj) == y) {
                        return true;
                    }
                }
                return false;
            }
        }

        bool replaceClass(const string& studentIdS, const string& classCode1, const string& classCode2) {
            if (!isStudentID(studentIdS) ||
                !isClassCode(classCode1) ||
                !isClassCode(classCode2)) {
                return false;
                }

            int studentId = stoi(studentIdS);
            int classId = classes[classCode2];
            if (adjList.find(classId) == adjList.end()) {
                return false;
            }

            if (students[studentId].getClasses().find(classCode1) == students[studentId].getClasses().end()) {
                return false;
            }

            if (students[studentId].getClasses().find(classCode2) != students[studentId].getClasses().end()) {
                return false;
            }


            students[studentId].eraseClass(classCode1);
            students[studentId].insertClass(classCode2);
            return true;

        }

        int removeClass(const string& classCode) {
            int classId = classes[classCode];
            if (adjList.find(classId) == adjList.end()) {
                return 0;
            }

            int classRemoved = 0;
            for (auto it = students.begin(); it != students.end();) {
                bool iterate = true;
                if (dropClass(to_string(it->first), classCode, true, true)) {
                    classRemoved++;
                    if (students.find(it->first) == students.end()) {
                        iterate = false;
                    }
                }
                if (iterate) {
                    ++it;
                }
            }

            return classRemoved;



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

        bool removeStudent(const string& studentIdS) {
            if (!isStudentID(studentIdS)) {
                return false;
            }

            int studentId = stoi(studentIdS);
            if (students.find(studentId) == students.end()) {
                return false;
            }else {
                students.erase(studentId);
                return true;
            }
        }


        void add_student(const int& studentId, const string& studentName, const int& residenceId, const unordered_set<string>& classCodes) {
            const Student student(studentId, studentName, residenceId, classCodes);
            students[studentId] = student;
        }

        bool insert(vector<string> commandP) {
            string name = "";
            int i = 0;

            while (name[name.size() - 1] != '"' || name.size() == 0) {
                if (commandP.size() < i) {
                    return false;
                }
                name += commandP[i];
                i++;
            }
            string nameS;

            //String name of all quotation marks while checking everything is a letter or space
            for (char c : name) {
                if (!isalpha(c) && c!= '"' && c != ' ') {
                    return false;
                }else if (isalpha(c) || c == ' ') {
                    nameS += c;
                }
            }

            if (!isStudentID(commandP[i])) return false;;
            const int studentId = stoi(commandP[i]);

            i++;
            if (!isNumber(commandP[i])) return false;
            const int residenceID = stoi(commandP[i]);

            i++;
            if (!isNumber(commandP[i])) return false;
            int n = stoi(commandP[i]);

            unordered_set<string> classCodes;
            i++;
            bool success = false;
            for (int j = i; j < n + i; j++) {
                if (j < commandP.size()) {
                    if (j == commandP.size()  - 1) {
                        success = true;
                    }
                    if (isClassCode(commandP[j])) {
                        classCodes.insert(commandP[j]);
                    }else {
                        return false;
                    }
                }else {
                    return false;
                }
            }

            if (!success) {
                return false;
            }

            if (students.find(studentId) == students.end()) {
                const Student student(studentId, nameS, residenceID, classCodes);
                students[studentId] = student;
                return true;
            }

            return false;
        }

        void add_student(const Student& student) {
            students[student.getStudentId()] = student;
        }

        bool dropClass(const string& studentIdS, const string& classCode, bool erased = false, bool clear = true) {
            if (!isStudentID(studentIdS) || !isClassCode(classCode)) {
                return false;
            }
            int studentId = stoi(studentIdS);
            //Fails if StudenID or class doesn't exist
            if (students.find(studentId) == students.end()) {
                return false;
            }


            if (classes.find(classCode) == classes.end() && !erased) {
                return false;
            }

            //fails if the student doesn't have the class in the first place
            bool success =  students[studentId].dropClass(classCode);
            if (!success) {
                return false;
            }

            if (students[studentId].getClasses().size() == 0 && clear) {
                students.erase(studentId);
            }

            return true;
        }


        pair<string, map<string, int>> shortestEdgeInfo(const int& studentId) {
            return {students[studentId].getName(), shortestTime(studentId)};
        }

        map<string, int> shortestTime(const int& studentId) {
            map<string, int> shortestTime;
            Student student = students[studentId];
            const unordered_set<string> classVec = student.getClasses();
            unordered_map<int, pair<int,int>> sp = shortestPath(student);
            for (const string& clas : classVec) {
                const int classId = classes[clas];
                if (sp.find(classId) == sp.end()) {
                    shortestTime[clas] = -1;
                }else {
                    shortestTime[clas] = sp[classId].first;
                }

            }

            return shortestTime;
        }

         unordered_map<int, pair<int,int>> shortestPath(const Student& student) {
            priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> p;
            unordered_map<int, pair<int,int>> pd;
            p.emplace(0, student.getResidenceId());
            pd[student.getResidenceId()] = make_pair(0, -1);

            while (!p.empty()) {
                int u = p.top().second;
                int du = p.top().first;

                p.pop();
                if (du !=  pd[u].first || pd[u].first == INT_MAX) continue;

                for (auto& adjV : adjList[u]) {
                    int x = 0;
                    x = pd[u].first + get<1>(adjV);
                    int y = 0;
                    if (pd.find(get<0>(adjV)) == pd.end()) {
                        y = INT_MAX;
                    }else {
                        y = pd[get<0>(adjV)].first;
                    }

                    int v = get<0>(adjV);
                    bool open = get<2>(adjV);
                    if (!open) continue;

                    if (x < y) {
                        pd[v].first = x;
                        p.emplace(pd[v].first, v);
                        pd[v] = make_pair(pd[v].first, u);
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
                            if (get<1>(it) < min && V.find(get<0>(it)) == V.end() && get<2>(it) == true) {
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

        static int minimumSpanningTree(unordered_map<int, vector<tuple<int, int, bool>>>& subgraph) {
            set<int> V;
            set<int> vS;
            for (const auto&[first, second] : subgraph) {
                vS.insert(first);
            }

            V.insert(*vS.begin());
            vS.erase(*vS.begin());
            int total = 0;
            while (!vS.empty()) {
                int min = INT_MAX;
                int next = 0;
                for (int v : V) {
                    for (auto it : subgraph[v]) {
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

        pair<string , int> studentZoneInfo(const int& studentId) {
            return {students[studentId].getName(), studentZone(studentId)};
        }

        int studentZone(const int& studentId) {
            Student student = students[studentId];
             unordered_map<int, pair<int,int>> sp = shortestPath(student);
            const unordered_set<string> classVec = student.getClasses();
            //Replace subgraph with local adjacency list instead to use less memory
            unordered_map<int, vector<tuple<int, int, bool>>> subgraph;
            bool end = false;
            for (const string& clas : classVec) {
                end = false;
                const int classId = classes[clas];
                int v = classId;
                while (end != true && sp.find(v) != sp.end()) {
                    int u = sp[v].second;
                    int duW = sp[v].first;
                    int du = sp[u].first;
                    int w = duW - du;
                    add_vertice(v,u, w, subgraph);
                    v = u;
                    if (v == student.getResidenceId()) {
                        end = true;
                    }
                }
            }

            return minimumSpanningTree(subgraph);
        }

        bool studentExists(const int& studentId) {
            if(students.find(studentId) != students.end()) {
                return true;
            }
            return false;
        }

        //Only called in testing to see specifically a student
        Student* getStudent(const int& studentId) {
            if(students.find(studentId) != students.end()) {
                return &(students[studentId]);
            }
            return nullptr;
        }
};


#endif //GRAPH_H
