#include <Windows.h>
#include "Graph.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string filePath;
    cout << "Enter the path to the graph file: ";
    getline(cin, filePath);

    Graph graph(0);

    if (!graph.readGraphFromFile(filePath)) {
        cerr << "Error reading the graph from the file." << endl;
        return 1;
    }

    graph.printAdjacencyMatrix();

    cout << (graph.isIrreflexive() ? "The graph is irreflexive." : "The graph is not irreflexive.") << endl;
    cout << (graph.isAsymmetric() ? "The graph is asymmetric." : "The graph is not asymmetric.") << endl;

    return 0;
}
