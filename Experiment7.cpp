#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

void makeSet(vector<int> &parent, vector<int> &rankArr, int x) {
    parent[x] = x;
    rankArr[x] = 0;
}

int findSet(vector<int> &parent, int x) {
    if (parent[x] != x)
        parent[x] = findSet(parent, parent[x]);
    return parent[x];
}

void unionSets(vector<int> &parent, vector<int> &rankArr, int x, int y) {
    int rootX = findSet(parent, x);
    int rootY = findSet(parent, y);

    cout << "Union(" << x << ", " << y << "): Find(" << x << ") = " << rootX
         << ", Find(" << y << ") = " << rootY << endl;

    if (rootX == rootY) {
        cout << "  Already in the same set - nothing to do" << endl;
        return;
    }

    if (rankArr[rootX] < rankArr[rootY]) {
        parent[rootX] = rootY;
        cout << "  rank[" << rootX << "] < rank[" << rootY << "] -> attach "
             << rootX << " under " << rootY << endl;
    }
    else if (rankArr[rootX] > rankArr[rootY]) {
        parent[rootY] = rootX;
        cout << "  rank[" << rootX << "] > rank[" << rootY << "] -> attach "
             << rootY << " under " << rootX << endl;
    }
    else {
        parent[rootY] = rootX;
        rankArr[rootX] = rankArr[rootX] + 1;
        cout << "  Equal ranks -> attach " << rootY << " under " << rootX
             << ", rank of " << rootX << " becomes " << rankArr[rootX] << endl;
    }
}

void display(vector<int> &parent, vector<int> &rankArr, int n) {
    cout << left << setw(10) << "Element" << setw(9) << "Parent" << "Rank" << endl;
    for (int i = 0; i < n; i++)
        cout << left << setw(10) << i << setw(9) << parent[i] << rankArr[i] << endl;
}

void displayParent(vector<int> &parent, int n) {
    for (int i = 0; i < n; i++)
        cout << parent[i] << " ";
    cout << endl;
}

void printPath(vector<int> &parent, int x) {
    cout << x;
    while (parent[x] != x) {
        x = parent[x];
        cout << " -> " << x;
    }
    cout << endl;
}

void displaySets(vector<int> &parent, int n) {
    for (int root = 0; root < n; root++) {
        if (findSet(parent, root) != root)
            continue;
        cout << "{";
        bool first = true;
        for (int i = 0; i < n; i++) {
            if (findSet(parent, i) == root) {
                if (!first)
                    cout << ", ";
                cout << i;
                first = false;
            }
        }
        cout << "}  representative = " << root << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    if (n <= 0) {
        cout << "Number of elements must be positive" << endl;
        return 0;
    }

    vector<int> parent(n);
    vector<int> rankArr(n);

    for (int i = 0; i < n; i++)
        makeSet(parent, rankArr, i);

    cout << "\nInitial Parent and Rank:" << endl;
    display(parent, rankArr, n);

    int u;
    cout << "\nEnter number of Union operations: ";
    cin >> u;
    for (int i = 0; i < u; i++) {
        int x, y;
        cout << "Enter pair " << i + 1 << " (x y): ";
        cin >> x >> y;
        if (x < 0 || x >= n || y < 0 || y >= n) {
            cout << "  Invalid elements, skipped" << endl;
            continue;
        }
        unionSets(parent, rankArr, x, y);
        cout << "  Parent: ";
        displayParent(parent, n);
        cout << "  Rank  : ";
        displayParent(rankArr, n);
    }

    cout << "\nAfter Union Operations:" << endl;
    display(parent, rankArr, n);

    int x;
    cout << "\nEnter element for Find: ";
    cin >> x;
    if (x < 0 || x >= n) {
        cout << "Invalid element" << endl;
        return 0;
    }
    cout << "\nElement for Find:" << endl << x << endl;

    vector<int> before = parent;
    cout << "\nPath before Find: ";
    printPath(parent, x);

    int rep = findSet(parent, x);
    cout << "\nRepresentative:" << endl << rep << endl;

    cout << "\nParent Array Before Find:" << endl;
    displayParent(before, n);
    cout << "\nParent Array After Find:" << endl;
    displayParent(parent, n);

    cout << "\nVerification:" << endl;
    cout << "Before Find: parent[" << x << "] = " << before[x] << endl;
    cout << "After Find : parent[" << x << "] = " << parent[x] << endl;
    if (before[x] != parent[x])
        cout << "Path compression occurred: " << x
             << " is now directly connected to representative " << rep << endl;
    else
        cout << "No change needed: " << x
             << " was already the root or a direct child of the root" << endl;

    cout << "\nFinal Sets:" << endl;
    displaySets(parent, n);

    return 0;
}
