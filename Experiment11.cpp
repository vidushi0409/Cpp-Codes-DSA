#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

vector<vector<int>> graph;
vector<int> degree;
vector<bool> visited;
int oddCount = 0;
int V;

void initializeGraph() {
    graph.assign(V, vector<int>(V, 0));
    degree.assign(V, 0);
    visited.assign(V, false);
}

void addEdge(int u, int v) {
    graph[u][v] = 1;
    graph[v][u] = 1;
}

void calculateDegrees() {
    oddCount = 0;
    for (int i = 0; i < V; i++) {
        degree[i] = 0;
        for (int j = 0; j < V; j++)
            degree[i] = degree[i] + graph[i][j];
        if (degree[i] % 2 == 1)
            oddCount = oddCount + 1;
    }
}

void DFS(int u) {
    visited[u] = true;
    for (int v = 0; v < V; v++)
        if (graph[u][v] == 1 && visited[v] == false)
            DFS(v);
}

bool checkConnectivity() {
    for (int i = 0; i < V; i++)
        visited[i] = false;

    int start = -1;
    for (int i = 0; i < V; i++) {
        if (degree[i] > 0) {
            start = i;
            break;
        }
    }
    if (start == -1)
        return true;

    DFS(start);

    for (int i = 0; i < V; i++)
        if (degree[i] > 0 && visited[i] == false)
            return false;
    return true;
}

void displayDegrees() {
    cout << left << setw(10) << "Vertex" << setw(10) << "Degree" << "Odd/Even" << endl;
    for (int i = 0; i < V; i++)
        cout << left << setw(10) << i << setw(10) << degree[i]
             << (degree[i] % 2 == 1 ? "odd" : "even") << endl;
    cout << right;

    cout << "Number of odd-degree vertices = " << oddCount;
    if (oddCount > 0) {
        cout << "  (";
        for (int i = 0; i < V; i++)
            if (degree[i] % 2 == 1)
                cout << " " << i;
        cout << " )";
    }
    cout << endl;
}

void detectEuler() {
    calculateDegrees();
    displayDegrees();

    bool connected = checkConnectivity();
    cout << "Non-isolated vertices connected: " << (connected ? "Yes" : "No") << endl;

    cout << "\nEuler path/circuit result:" << endl;
    if (connected == false) {
        cout << "Neither Euler path nor Euler circuit exists" << endl;
        return;
    }

    if (oddCount == 0) {
        cout << "Euler circuit exists" << endl;
        cout << "Euler path exists" << endl;
    }
    else if (oddCount == 2)
        cout << "Euler path exists, but Euler circuit does not" << endl;
    else
        cout << "Neither Euler path nor Euler circuit exists" << endl;
}

int main() {
    int tests;
    cout << "Enter number of test cases: ";
    cin >> tests;

    for (int t = 1; t <= tests; t++) {
        cout << "\n========== Test Case " << t << " ==========" << endl;

        int E;
        cout << "Enter V and E: ";
        cin >> V >> E;
        if (V <= 0 || E < 0) {
            cout << "Invalid input" << endl;
            continue;
        }

        initializeGraph();

        cout << "Enter " << E << " edges (u v):" << endl;
        for (int i = 0; i < E; i++) {
            int u, v;
            cin >> u >> v;
            if (u < 0 || u >= V || v < 0 || v >= V) {
                cout << "  Edge (" << u << ", " << v << ") is invalid, skipped" << endl;
                continue;
            }
            if (u == v) {
                cout << "  Self-loop (" << u << ", " << v << ") not allowed, skipped" << endl;
                continue;
            }
            if (graph[u][v] == 1) {
                cout << "  Parallel edge (" << u << ", " << v << ") not allowed, skipped" << endl;
                continue;
            }
            addEdge(u, v);
        }

        cout << endl;
        detectEuler();
    }

    return 0;
}
