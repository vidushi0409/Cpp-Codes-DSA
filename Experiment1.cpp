#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
using namespace std;

const int NOT_FOUND = -1;

int linearSearch(vector<int> &arr, int target, int &comparisons) {
    comparisons = 0;
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i] == target)
            return i;
    }
    return NOT_FOUND;
}

int binarySearch(vector<int> &arr, int target, int start, int end, int &comparisons) {
    if (start > end)
        return NOT_FOUND;

    int middle = (start + end) / 2;
    comparisons++;

    if (arr[middle] == target)
        return middle;
    if (arr[middle] > target)
        return binarySearch(arr, target, start, middle - 1, comparisons);
    else
        return binarySearch(arr, target, middle + 1, end, comparisons);
}

int insertionSort(vector<int> &arr) {
    int comparisons = 0;
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    return comparisons;
}

void printArray(vector<int> &arr) {
    for (int x : arr)
        cout << x << " ";
    cout << endl;
}

int runInsertionSort(string title, vector<int> arr) {
    cout << "\n--- " << title << " ---" << endl;
    cout << "Before sorting : ";
    printArray(arr);

    int comparisons = insertionSort(arr);

    cout << "After sorting  : ";
    printArray(arr);
    cout << "Comparisons    : " << comparisons << endl;
    return comparisons;
}

void printSearchResult(int index, int comparisons) {
    if (index == NOT_FOUND)
        cout << "Result         : Not Found" << endl;
    else
        cout << "Result         : Found at index " << index
             << " (position " << index + 1 << ")" << endl;
    cout << "Comparisons    : " << comparisons << endl;
}

int main() {
    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> original(n);
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++)
        cin >> original[i];

    cout << "Enter element to search: ";
    cin >> key;

    vector<int> ascending = original;
    sort(ascending.begin(), ascending.end());

    vector<int> descending = original;
    sort(descending.begin(), descending.end(), greater<int>());

    cout << "\n========== Part A: Linear Search ==========" << endl;
    cout << "Array          : ";
    printArray(original);
    int linearComp;
    int index = linearSearch(original, key, linearComp);
    printSearchResult(index, linearComp);

    cout << "\n========== Part B: Binary Search ==========" << endl;
    cout << "Sorted array   : ";
    printArray(ascending);
    int binaryComp = 0;
    index = binarySearch(ascending, key, 0, n - 1, binaryComp);
    printSearchResult(index, binaryComp);

    int linearSortedComp;
    linearSearch(ascending, key, linearSortedComp);
    cout << "\nOn the same sorted array:" << endl;
    cout << "  Linear Search comparisons : " << linearSortedComp << endl;
    cout << "  Binary Search comparisons : " << binaryComp << endl;

    cout << "\n========== Part C: Insertion Sort ==========" << endl;
    int randomComp = runInsertionSort("Unsorted / random input (as entered)", original);
    int bestComp   = runInsertionSort("Already sorted (ascending) input", ascending);
    int worstComp  = runInsertionSort("Reverse sorted (descending) input", descending);

    cout << "\n========== Summary (n = " << n << ") ==========" << endl;
    cout << left << setw(22) << "Input arrangement"
         << setw(14) << "Comparisons"
         << "Expected" << endl;
    cout << left << setw(22) << "Sorted ascending"
         << setw(14) << bestComp
         << "n-1 = " << n - 1 << "  -> Best case O(n)" << endl;
    cout << left << setw(22) << "Unsorted / random"
         << setw(14) << randomComp
         << "between best and worst -> Average O(n^2)" << endl;
    cout << left << setw(22) << "Sorted descending"
         << setw(14) << worstComp
         << "n(n-1)/2 = " << n * (n - 1) / 2 << "  -> Worst case O(n^2)" << endl;

    return 0;
}
