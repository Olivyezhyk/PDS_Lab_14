#pragma once
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>

using namespace std;

class Graph {
public:
    int N, M;
    vector<vector<int>> adjList;

    Graph(int n);
    void addEdge(int from, int to);
    bool readGraphFromFile(const string& fileName);
    void printAdjacencyMatrix() const;
    bool isIrreflexive() const;
    bool isAsymmetric() const;
};

Graph::Graph(int n) : M(0) {
    adjList.resize(n);
    N = n;
}

void Graph::addEdge(int from, int to) {
    adjList[from].push_back(to);
}

bool Graph::readGraphFromFile(const string& fileName) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cerr << "Failed to open the file." << endl;
        return false;
    }

    int n, m;
    file >> n >> m;

    if (n <= 0 || m < 0) {
        cerr << "Number of vertices must be >0 and edges >=0." << endl;
        return false;
    }

    adjList.clear();
    adjList.resize(n);

    for (int i = 0; i < m; i++) {
        int start, end;
        if (!(file >> start >> end)) {
            cerr << "Error reading an edge." << endl;
            return false;
        }
        if (start < 1 || start > n || end < 1 || end > n) {
            cerr << "Error: invalid edge indices: " << start << " -> " << end << endl;
            return false;
        }
        addEdge(start - 1, end - 1);
    }
    file.close();
    N = n;
    M = m;
    return true;
}

void Graph::printAdjacencyMatrix() const {
    vector<vector<int>> adjMatrix(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++)
        for (int neighbor : adjList[i])
            adjMatrix[i][neighbor] = 1;

    cout << "Adjacency matrix of the graph:" << endl;
    for (const auto& row : adjMatrix) {
        for (int val : row)
            cout << setw(5) << val << " ";
        cout << endl;
    }
}

bool Graph::isIrreflexive() const {
    for (int i = 0; i < N; i++)
        for (int j : adjList[i])
            if (i == j)
                return false;
    return true;
}

bool Graph::isAsymmetric() const {
    for (int i = 0; i < N; i++) {
        for (int j : adjList[i]) {
            if (i != j) {
                for (int k : adjList[j]) {
                    if (k == i)
                        return false;
                }
            }
        }
    }
    return true;
}
