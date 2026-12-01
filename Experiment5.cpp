#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void maxHeapify(vector<int> &arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        maxHeapify(arr, n, largest);
    }
}

void buildMaxHeap(vector<int> &arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(arr, n, i);
}

int insertHeap(vector<int> &arr, int n, int key) {
    arr[n] = key;
    n = n + 1;
    int i = n - 1;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (arr[parent] >= arr[i])
            break;
        swap(arr[parent], arr[i]);
        i = parent;
    }
    return n;
}

int deleteMax(vector<int> &arr, int &n) {
    if (n == 0) {
        cout << "ERROR: Heap is empty" << endl;
        return -1;
    }

    int maxValue = arr[0];
    arr[0] = arr[n - 1];
    n = n - 1;

    if (n > 0)
        maxHeapify(arr, n, 0);

    return maxValue;
}

void displayHeap(vector<int> &arr, int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

bool isMaxHeap(vector<int> &arr, int n) {
    for (int i = 0; i < n; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < n && arr[i] < arr[left])
            return false;
        if (right < n && arr[i] < arr[right])
            return false;
    }
    return true;
}

void verify(vector<int> &arr, int n) {
    if (n == 0)
        return;
    if (isMaxHeap(arr, n))
        cout << "Verification: Max-heap property satisfied, root " << arr[0]
             << " is the maximum element" << endl;
    else
        cout << "Verification: Max-heap property NOT satisfied" << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n + 1);
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\nOriginal Array:" << endl;
    displayHeap(arr, n);

    buildMaxHeap(arr, n);
    cout << "\nMax-Heap after Construction:" << endl;
    displayHeap(arr, n);
    verify(arr, n);

    int key;
    cout << "\nEnter element to insert: ";
    cin >> key;
    cout << "\nElement to Insert:" << endl;
    cout << key << endl;

    n = insertHeap(arr, n, key);
    cout << "\nMax-Heap after Insertion:" << endl;
    displayHeap(arr, n);
    verify(arr, n);

    int maxValue = deleteMax(arr, n);
    cout << "\nDeleted Maximum Element:" << endl;
    cout << maxValue << endl;

    cout << "\nMax-Heap after Deletion:" << endl;
    displayHeap(arr, n);
    verify(arr, n);

    return 0;
}
