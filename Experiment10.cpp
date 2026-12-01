#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Edge {
    int source;
    int destination;
    int weight;
};

vector<int> parent;
vector<int> rankArr;

void makeSet(int x) {
    parent[x] = x;
    rankArr[x] = 0;
}

int findSet(int x) {
    if (parent[x] != x)
        parent[x] = findSet(parent[x]);
    return parent[x];
}

void unionSets(int x, int y) {
    int rootX = findSet(x);
    int rootY = findSet(y);
    if (rootX == rootY)
        return;

    if (rankArr[rootX] < rankArr[rootY])
        parent[rootX] = rootY;
    else if (rankArr[rootX] > rankArr[rootY])
        parent[rootY] = rootX;
    else {
        parent[rootY] = rootX;
        rankArr[rootX] = rankArr[rootX] + 1;
    }
}

void displaySets(int V) {
    cout << "  Vertex: ";
    for (int i = 0; i < V; i++) cout << setw(3) << i;
    cout << endl << "  Parent: ";
    for (int i = 0; i < V; i++) cout << setw(3) << parent[i];
    cout << endl << "  Rank:   ";
    for (int i = 0; i < V; i++) cout << setw(3) << rankArr[i];
    cout << endl;
}

void displayEdges(vector<Edge> &list, int count) {
    cout << left << setw(10) << "Edge" << "Weight" << endl;
    for (int i = 0; i < count; i++) {
        string e = to_string(list[i].source) + " - " + to_string(list[i].destination);
        cout << left << setw(10) << e << list[i].weight << endl;
    }
    cout << right;
}

bool compareWeight(Edge a, Edge b) {
    return a.weight < b.weight;
}

void sortEdges(vector<Edge> &edges) {
    stable_sort(edges.begin(), edges.end(), compareWeight);
}

int kruskal(vector<Edge> &edges, int E, int V, vector<Edge> &mst, int &totalCost) {
    sortEdges(edges);
    cout << "\nStep 1: Sorted Edges" << endl;
    displayEdges(edges, E);

    for (int v = 0; v < V; v++)
        makeSet(v);
    cout << "\nStep 2: Initialize Disjoint Sets" << endl;
    displaySets(V);

    int mstEdges = 0;
    totalCost = 0;

    cout << "\nStep 3: Process Edges" << endl;
    int i;
    for (i = 0; i < E; i++) {
        int u = edges[i].source;
        int v = edges[i].destination;
        int w = edges[i].weight;

        int rootU = findSet(u);
        int rootV = findSet(v);

        cout << "\nEdge " << u << " - " << v << ", weight " << w << ":" << endl;
        cout << "  Find(" << u << ") = " << rootU << ", Find(" << v << ") = " << rootV << endl;

        if (rootU != rootV) {
            cout << "  " << rootU << " != " << rootV << " -> SELECTED" << endl;
            mst.push_back(edges[i]);
            totalCost = totalCost + w;
            unionSets(rootU, rootV);
            mstEdges = mstEdges + 1;

            cout << "  After Union(" << rootU << ", " << rootV << "):" << endl;
            displaySets(V);

            if (mstEdges == V - 1) {
                cout << "\nMST now contains V - 1 = " << V - 1
                     << " edges. Algorithm stops." << endl;
                break;
            }
        } else {
            cout << "  REJECTED - Find(" << u << ") == Find(" << v
                 << "), it would create a cycle" << endl;
        }
    }

    if (i + 1 < E) {
        cout << "\nCycle Detection for the remaining edges:" << endl;
        for (int j = i + 1; j < E; j++) {
            int u = edges[j].source;
            int v = edges[j].destination;
            cout << "  Edge " << u << " - " << v << " : ";
            if (findSet(u) == findSet(v))
                cout << "REJECTED  (Find(" << u << ") == Find(" << v << ") = "
                     << findSet(u) << ")" << endl;
            else
                cout << "different sets" << endl;
        }
    }

    return mstEdges;
}

void displayMST(vector<Edge> &mst, int mstEdges, int totalCost) {
    cout << "\nEdges selected for MST:" << endl;
    displayEdges(mst, mstEdges);
    cout << "\nTotal MST Cost = " << totalCost << endl;
}

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    if (V <= 0 || E < 0) {
        cout << "Invalid input" << endl;
        return 0;
    }

    vector<Edge> edges;
    cout << "Enter " << E << " edges as (source destination weight):" << endl;
    for (int i = 0; i < E; i++) {
        Edge e;
        cin >> e.source >> e.destination >> e.weight;
        if (e.source < 0 || e.source >= V || e.destination < 0 || e.destination >= V) {
            cout << "  Edge (" << e.source << ", " << e.destination
                 << ") is invalid, skipped" << endl;
            continue;
        }
        edges.push_back(e);
    }
    E = (int)edges.size();

    parent.resize(V);
    rankArr.resize(V);

    vector<Edge> mst;
    int totalCost;
    int mstEdges = kruskal(edges, E, V, mst, totalCost);

    displayMST(mst, mstEdges, totalCost);

    if (mstEdges == V - 1)
        cout << "MST has V - 1 = " << V - 1 << " edges -> Verified" << endl;
    else
        cout << "Only " << mstEdges << " edges selected - graph is NOT connected, "
             << "so no spanning tree exists" << endl;

    return 0;
}
