#include <iostream>
#include <vector>
#include <iomanip>
#include <climits>
using namespace std;

const int INF = INT_MAX;

void printDist(int d) {
    if (d == INF)
        cout << setw(6) << "INF";
    else
        cout << setw(6) << d;
}

void printDistArray(vector<int> &dist, int V) {
    for (int i = 0; i < V; i++)
        printDist(dist[i]);
    cout << endl;
}

bool bellmanFord(vector<int> &src, vector<int> &dest, vector<int> &weight,
                 int V, int E, int source, vector<int> &dist, vector<int> &pred) {

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        pred[i] = -1;
    }
    dist[source] = 0;

    cout << "\n" << left << setw(14) << "Stage" << right;
    for (int i = 0; i < V; i++)
        cout << setw(6) << ("d[" + to_string(i) + "]");
    cout << endl;
    cout << left << setw(14) << "Initial" << right;
    printDistArray(dist, V);

    vector<string> updates;
    for (int pass = 1; pass <= V - 1; pass++) {
        string changes = "";
        for (int i = 0; i < E; i++) {
            int u = src[i];
            int v = dest[i];
            int w = weight[i];

            if (dist[u] != INF) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pred[v] = u;
                    changes += "  Edge " + to_string(u) + " -> " + to_string(v)
                             + " sets dist[" + to_string(v) + "] = "
                             + to_string(dist[v]) + "\n";
                }
            }
        }
        cout << left << setw(14) << ("After pass " + to_string(pass)) << right;
        printDistArray(dist, V);

        if (changes == "")
            changes = "  No distance changes\n";
        updates.push_back(changes);
    }

    cout << "\nImportant updates:" << endl;
    for (int p = 0; p < (int)updates.size(); p++)
        cout << "Pass " << p + 1 << ":\n" << updates[p];

    bool negativeCycle = false;
    for (int i = 0; i < E; i++) {
        int u = src[i];
        int v = dest[i];
        int w = weight[i];
        if (dist[u] != INF) {
            if (dist[u] + w < dist[v]) {
                negativeCycle = true;
                cout << "\nEdge " << u << " -> " << v
                     << " can still reduce dist[" << v << "]" << endl;
                break;
            }
        }
    }
    return negativeCycle;
}

void printPath(vector<int> &pred, int v) {
    vector<int> path;
    while (v != -1) {
        path.push_back(v);
        v = pred[v];
    }
    for (int i = (int)path.size() - 1; i >= 0; i--) {
        cout << path[i];
        if (i > 0)
            cout << " -> ";
    }
}

void displayResults(vector<int> &dist, vector<int> &pred, int V, int source) {
    cout << "\n" << left << setw(10) << "Vertex" << "Distance from Source" << endl;
    for (int i = 0; i < V; i++) {
        cout << left << setw(10) << i;
        if (dist[i] == INF)
            cout << "INF (Unreachable)" << endl;
        else
            cout << dist[i] << endl;
    }
    cout << right;

    cout << "\nNo negative-weight cycle is reachable from the source." << endl;

    cout << "\nShortest paths:" << endl;
    for (int i = 0; i < V; i++) {
        if (i == source)
            continue;
        cout << "  To vertex " << i << ": ";
        if (dist[i] == INF)
            cout << "no path" << endl;
        else {
            printPath(pred, i);
            cout << "  (cost = " << dist[i] << ")" << endl;
        }
    }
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

    vector<int> src(E), dest(E), weight(E);
    cout << "Enter " << E << " directed edges as (src dest weight):" << endl;
    for (int i = 0; i < E; i++) {
        cin >> src[i] >> dest[i] >> weight[i];
        if (src[i] < 0 || src[i] >= V || dest[i] < 0 || dest[i] >= V) {
            cout << "Edge " << i << " has an invalid vertex" << endl;
            return 0;
        }
    }

    int source;
    cout << "Enter source vertex: ";
    cin >> source;
    if (source < 0 || source >= V) {
        cout << "Invalid source vertex" << endl;
        return 0;
    }

    vector<int> dist(V), pred(V);
    bool negativeCycle = bellmanFord(src, dest, weight, V, E, source, dist, pred);

    if (negativeCycle)
        cout << "Negative-weight cycle reachable from source." << endl;
    else
        displayResults(dist, pred, V, source);

    return 0;
}
