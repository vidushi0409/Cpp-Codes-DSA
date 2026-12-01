#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

const int EMPTY = -1;

const int LINEAR_PROBING = 1;
const int DOUBLE_HASHING = 2;

int h1(int key, int m) {
    return key % m;
}

int h2(int key, int m) {
    return 1 + (key % (m - 1));
}

int insertLinear(vector<int> &table, int m, int key) {
    int index = h1(key, m);
    int collisions = 0;

    while (table[index] != EMPTY) {
        collisions++;
        if (collisions == m)
            return -1;
        index = (index + 1) % m;
    }

    table[index] = key;
    cout << "  Key " << key << " : h1 = " << h1(key, m)
         << ", collisions = " << collisions
         << ", placed at index " << index << endl;
    return collisions;
}

int insertDoubleHash(vector<int> &table, int m, int key) {
    int index = h1(key, m);
    int step = h2(key, m);
    int collisions = 0;

    while (table[index] != EMPTY) {
        collisions++;
        if (collisions == m)
            return -1;
        index = (index + step) % m;
    }

    table[index] = key;
    cout << "  Key " << key << " : h1 = " << h1(key, m)
         << ", h2 = " << step
         << ", collisions = " << collisions
         << ", placed at index " << index << endl;
    return collisions;
}

bool search(vector<int> &table, int m, int key, int method, int &probes) {
    int index = h1(key, m);
    int step = 0;
    if (method == DOUBLE_HASHING)
        step = h2(key, m);

    probes = 0;
    while (probes < m) {
        probes++;
        if (table[index] == EMPTY)
            return false;
        if (table[index] == key)
            return true;

        if (method == LINEAR_PROBING)
            index = (index + 1) % m;
        else
            index = (index + step) % m;
    }
    return false;
}

void displayTable(vector<int> &table, int m) {
    cout << left << setw(8) << "Index" << "Key" << endl;
    for (int i = 0; i < m; i++) {
        cout << left << setw(8) << i;
        if (table[i] == EMPTY)
            cout << "EMPTY" << endl;
        else
            cout << table[i] << endl;
    }
}

int runMethod(int method, int m, vector<int> &keys,
              vector<int> &searchKeys, vector<int> &searchProbes) {

    vector<int> table(m, EMPTY);
    int totalCollisions = 0;

    cout << "Insertion steps:" << endl;
    for (int i = 0; i < (int)keys.size(); i++) {
        int c;
        if (method == LINEAR_PROBING)
            c = insertLinear(table, m, keys[i]);
        else
            c = insertDoubleHash(table, m, keys[i]);

        if (c == -1)
            cout << "  Key " << keys[i]
                 << " : could NOT be inserted (no empty location found)" << endl;
        else
            totalCollisions += c;
    }

    cout << "\nHash Table:" << endl;
    displayTable(table, m);

    cout << "\nNumber of Collisions/Probes:" << endl;
    cout << totalCollisions << endl;

    for (int i = 0; i < (int)searchKeys.size(); i++) {
        int probes;
        bool found = search(table, m, searchKeys[i], method, probes);

        cout << "\nSearch Key:" << endl << searchKeys[i] << endl;
        cout << "Result:" << endl << (found ? "FOUND" : "NOT FOUND") << endl;
        cout << "Number of Probes:" << endl << probes << endl;

        searchProbes[i] = probes;
    }
    return totalCollisions;
}

int main() {
    int m;
    cout << "Enter hash-table size m: ";
    cin >> m;
    if (m < 2) {
        cout << "Table size must be at least 2" << endl;
        return 0;
    }

    int n;
    cout << "Enter number of keys: ";
    cin >> n;
    vector<int> keys(n);
    cout << "Enter " << n << " keys (non-negative): ";
    for (int i = 0; i < n; i++)
        cin >> keys[i];

    int s;
    cout << "Enter number of search keys: ";
    cin >> s;
    vector<int> searchKeys(s);
    cout << "Enter " << s << " search keys: ";
    for (int i = 0; i < s; i++)
        cin >> searchKeys[i];

    cout << "\nh1(k) = k mod " << m << endl;
    cout << "h2(k) = 1 + (k mod " << m - 1 << ")" << endl;

    vector<int> linearProbes(s);
    cout << "\n==================== LINEAR PROBING ====================" << endl;
    int linearCollisions = runMethod(LINEAR_PROBING, m, keys, searchKeys, linearProbes);

    vector<int> doubleProbes(s);
    cout << "\n==================== DOUBLE HASHING ====================" << endl;
    int doubleCollisions = runMethod(DOUBLE_HASHING, m, keys, searchKeys, doubleProbes);

    cout << "\n====================== COMPARISON ======================" << endl;
    cout << "Insertion collisions:" << endl;
    cout << "  Linear Probing : " << linearCollisions << " collisions" << endl;
    cout << "  Double Hashing : " << doubleCollisions << " collisions" << endl;

    for (int i = 0; i < s; i++) {
        cout << "Search key " << searchKeys[i] << ":" << endl;
        cout << "  Linear Probing : " << linearProbes[i] << " probes" << endl;
        cout << "  Double Hashing : " << doubleProbes[i] << " probes" << endl;
    }

    return 0;
}
