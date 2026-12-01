#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
using namespace std;

const int INF = INT_MAX;
const int NIL = -1;

void printValue(int x) {
    if (x == INF)
        cout << setw(5) << "INF";
    else
        cout << setw(5) << x;
}

void displayMatrix(vector<vector<int>> &graph, int V) {
    cout << "     ";
    for (int j = 0; j < V; j++)
        cout << setw(5) << j;
    cout << endl;
    for (int i = 0; i < V; i++) {
        cout << setw(5) << i;
        for (int j = 0; j < V; j++)
            printValue(graph[i][j]);
        cout << endl;
    }
}

void displayArrays(vector<int> &key, vector<int> &parent, vector<bool> &inMST, int V) {
    cout << "  key    = ";
    for (int v = 0; v < V; v++)
        printValue(key[v]);
    cout << endl;

    cout << "  parent = ";
    for (int v = 0; v < V; v++) {
        if (parent[v] == NIL)
            cout << setw(5) << "-";
        else
            cout << setw(5) << parent[v];
    }
    cout << endl;

    cout << "  inMST  = ";
    for (int v = 0; v < V; v++)
        cout << setw(5) << (inMST[v] ? "T" : "F");
    cout << endl;
}

int findMinKey(vector<int> &key, vector<bool> &inMST, int V) {
    int min = INF;
    int minVertex = -1;

    for (int v = 0; v < V; v++) {
        if (inMST[v] == false && key[v] < min) {
            min = key[v];
            minVertex = v;
        }
    }
    return minVertex;
}

bool prim(vector<vector<int>> &graph, int start, int V,
          vector<int> &parent, vector<int> &key) {

    vector<bool> inMST(V);
    for (int v = 0; v < V; v++) {
        key[v] = INF;
        parent[v] = NIL;
        inMST[v] = false;
    }
    key[start] = 0;

    cout << "\nInitial:" << endl;
    displayArrays(key, parent, inMST, V);

    for (int step = 1; step <= V; step++) {
        int u = findMinKey(key, inMST, V);
        if (u == -1) {
            cout << "\nNo remaining vertex is reachable - graph is NOT connected" << endl;
            return false;
        }
        inMST[u] = true;

        cout << "\nStep " << step << ": select vertex " << u
             << " (key = " << key[u] << ")" << endl;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] != INF) {
                if (inMST[v] == false && graph[u][v] < key[v]) {
                    key[v] = graph[u][v];
                    parent[v] = u;
                }
            }
        }
        displayArrays(key, parent, inMST, V);
    }
    return true;
}

void displayMST(vector<int> &parent, vector<vector<int>> &graph, int start, int V) {
    int totalCost = 0;
    int edgeCount = 0;

    cout << "\nMST Edges:" << endl;
    cout << left << setw(10) << "Edge" << "Weight" << endl;

    for (int v = 0; v < V; v++) {
        if (v != start) {
            int u = parent[v];
            int weight = graph[u][v];
            cout << left << setw(10) << (to_string(u) + " - " + to_string(v))
                 << weight << endl;
            totalCost = totalCost + weight;
            edgeCount++;
        }
    }
    cout << right;

    cout << "\nTotal MST Cost = " << totalCost << endl;

    cout << "Number of MST edges = " << edgeCount << " (V - 1 = " << V - 1 << ") -> ";
    if (edgeCount == V - 1)
        cout << "Verified" << endl;
    else
        cout << "NOT verified" << endl;
}

int main() {
    int V;
    cout << "Enter number of vertices: ";
    cin >> V;
    if (V <= 0) {
        cout << "Number of vertices must be positive" << endl;
        return 0;
    }

    vector<vector<int>> graph(V, vector<int>(V, INF));
    for (int i = 0; i < V; i++)
        graph[i][i] = 0;

    int E;
    cout << "Enter number of edges: ";
    cin >> E;
    cout << "Enter " << E << " edges as (u v weight):" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u < 0 || u >= V || v < 0 || v >= V || u == v) {
            cout << "  Edge (" << u << ", " << v << ") is invalid, skipped" << endl;
            continue;
        }
        graph[u][v] = w;
        graph[v][u] = w;
    }

    cout << "\nWeighted Adjacency Matrix:" << endl;
    displayMatrix(graph, V);

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    if (start < 0 || start >= V) {
        cout << "Invalid starting vertex" << endl;
        return 0;
    }

    vector<int> parent(V);
    vector<int> key(V);
    bool connected = prim(graph, start, V, parent, key);

    if (connected)
        displayMST(parent, graph, start, V);
    else
        cout << "A spanning tree does not exist for a disconnected graph" << endl;

    return 0;
}
