#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

vector<vector<int>> graph;
vector<bool> visited;
vector<int> order;

void initializeGraph(int V) {
    graph.assign(V, vector<int>(V, 0));
    visited.assign(V, false);
}

void addEdge(int u, int v, bool directed) {
    graph[u][v] = 1;
    if (directed == false)
        graph[v][u] = 1;
}

void displayGraph(int V) {
    cout << "   ";
    for (int j = 0; j < V; j++)
        cout << setw(3) << j;
    cout << endl;

    for (int i = 0; i < V; i++) {
        cout << setw(3) << i;
        for (int j = 0; j < V; j++)
            cout << setw(3) << graph[i][j];
        cout << endl;
    }
}

void BFS(int start, int V) {
    for (int i = 0; i < V; i++)
        visited[i] = false;

    vector<int> q(V);
    int front = 0;
    int rear = 0;

    visited[start] = true;
    q[rear] = start;
    rear = rear + 1;

    while (front < rear) {
        int u = q[front];
        front = front + 1;

        cout << u << " ";
        order.push_back(u);

        for (int v = 0; v < V; v++) {
            if (graph[u][v] == 1) {
                if (visited[v] == false) {
                    visited[v] = true;
                    q[rear] = v;
                    rear = rear + 1;
                }
            }
        }
    }
}

void DFS(int u, int V) {
    visited[u] = true;
    cout << u << " ";
    order.push_back(u);

    for (int v = 0; v < V; v++) {
        if (graph[u][v] == 1) {
            if (visited[v] == false)
                DFS(v, V);
        }
    }
}

void callBFS(int start, int V) {
    for (int i = 0; i < V; i++)
        visited[i] = false;
    cout << "\nBFS Traversal:" << endl;
    BFS(start, V);
    cout << endl;
}

void callDFS(int start, int V) {
    for (int i = 0; i < V; i++)
        visited[i] = false;
    cout << "\nDFS Traversal:" << endl;
    DFS(start, V);
    cout << endl;
}

void verify(string name, int V) {
    vector<int> count(V, 0);
    for (int i = 0; i < (int)order.size(); i++)
        count[order[i]]++;

    bool ok = true;
    for (int i = 0; i < V; i++)
        if (count[i] > 1)
            ok = false;

    cout << name << ": " << order.size() << " vertices visited, ";
    if (ok)
        cout << "each exactly once" << endl;
    else
        cout << "ERROR - a vertex was visited more than once" << endl;

    cout << "  Not reachable from start: ";
    bool any = false;
    for (int i = 0; i < V; i++) {
        if (count[i] == 0) {
            cout << i << " ";
            any = true;
        }
    }
    if (!any)
        cout << "none";
    cout << endl;
}

int main() {
    int V, E, type;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    cout << "Enter graph type (0 = undirected, 1 = directed): ";
    cin >> type;
    bool directed = (type == 1);

    if (V <= 0) {
        cout << "Number of vertices must be positive" << endl;
        return 0;
    }

    initializeGraph(V);

    cout << "Enter " << E << " edges (u v), vertices 0 to " << V - 1 << ":" << endl;
    for (int i = 1; i <= E; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "  Edge (" << u << ", " << v << ") is invalid, skipped" << endl;
            continue;
        }
        addEdge(u, v, directed);
    }

    cout << "\nGraph Type: " << (directed ? "Directed" : "Undirected") << endl;
    cout << "\nAdjacency Matrix:" << endl;
    displayGraph(V);

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    if (start < 0 || start >= V) {
        cout << "Invalid starting vertex" << endl;
        return 0;
    }
    cout << "\nStarting Vertex:" << endl << start << endl;

    order.clear();
    callBFS(start, V);
    vector<int> bfsOrder = order;

    order.clear();
    callDFS(start, V);
    vector<int> dfsOrder = order;

    cout << "\nVerification:" << endl;
    order = bfsOrder;
    verify("BFS", V);
    order = dfsOrder;
    verify("DFS", V);

    return 0;
}
