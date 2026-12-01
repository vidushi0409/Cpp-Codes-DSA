#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

const int INF = 999;

int readValue(int i, int j) {
    string token;
    cin >> token;
    if (token == "INF" || token == "inf" || token == "Inf")
        return INF;
    try {
        return stoi(token);
    } catch (...) {
        cout << "  Invalid entry '" << token << "' at (" << i << ", " << j
             << "), treated as INF" << endl;
        return INF;
    }
}

void displayMatrix(vector<vector<int>> &dist, int V) {
    cout << setw(6) << "i / j";
    for (int j = 0; j < V; j++)
        cout << setw(6) << j;
    cout << endl;

    for (int i = 0; i < V; i++) {
        cout << setw(6) << i;
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF)
                cout << setw(6) << "INF";
            else
                cout << setw(6) << dist[i][j];
        }
        cout << endl;
    }
}

void floydWarshall(vector<vector<int>> &dist, int V) {
    for (int k = 0; k < V; k++) {
        cout << "\nIntermediate vertex k = " << k << ":" << endl;
        bool changed = false;

        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    if (dist[i][k] + dist[k][j] < dist[i][j]) {
                        cout << "  dist[" << i << "][" << j << "]: dist[" << i << "][" << k
                             << "] + dist[" << k << "][" << j << "] = "
                             << dist[i][k] << " + " << dist[k][j] << " = "
                             << dist[i][k] + dist[k][j] << "  (was ";
                        if (dist[i][j] == INF) cout << "INF"; else cout << dist[i][j];
                        cout << ")" << endl;

                        dist[i][j] = dist[i][k] + dist[k][j];
                        changed = true;
                    }
                }
            }
        }

        if (!changed)
            cout << "  No entry changes" << endl;
        displayMatrix(dist, V);
    }
}

bool hasNegativeCycle(vector<vector<int>> &dist, int V) {
    for (int i = 0; i < V; i++)
        if (dist[i][i] < 0)
            return true;
    return false;
}

int main() {
    int V;
    cout << "Enter number of vertices: ";
    cin >> V;
    if (V <= 0) {
        cout << "Number of vertices must be positive" << endl;
        return 0;
    }

    vector<vector<int>> dist(V, vector<int>(V));
    cout << "Enter the " << V << " x " << V << " adjacency matrix row by row" << endl;
    cout << "(0 on the diagonal, weight for an edge, INF for no edge):" << endl;
    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            dist[i][j] = readValue(i, j);

    cout << "\nInitial Distance Matrix D:" << endl;
    displayMatrix(dist, V);

    floydWarshall(dist, V);

    bool negativeCycle = hasNegativeCycle(dist, V);

    cout << "\nAll-Pairs Shortest-Path Distance Matrix:" << endl;
    displayMatrix(dist, V);

    cout << "\nDiagonal entries:";
    for (int i = 0; i < V; i++)
        cout << " dist[" << i << "][" << i << "] = " << dist[i][i] << (i < V - 1 ? "," : "");
    cout << endl;

    if (negativeCycle)
        cout << "Negative-weight cycle exists." << endl;
    else
        cout << "No negative-weight cycle exists." << endl;

    return 0;
}
