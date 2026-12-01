#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

int imbalanceCount = 0;

Node* createNode(int key) {
    Node* newNode = new Node;
    newNode->data = key;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->height = 1;
    return newNode;
}

int getHeight(Node* root) {
    if (root == nullptr)
        return 0;
    return root->height;
}

int getBalance(Node* root) {
    if (root == nullptr)
        return 0;
    return getHeight(root->left) - getHeight(root->right);
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(getHeight(y->left), getHeight(y->right));
    x->height = 1 + max(getHeight(x->left), getHeight(x->right));

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(getHeight(x->left), getHeight(x->right));
    y->height = 1 + max(getHeight(y->left), getHeight(y->right));

    return y;
}

Node* insert(Node* root, int key) {
    if (root == nullptr)
        return createNode(key);

    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);
    else
        return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    if (balance > 1 && key < root->left->data) {
        cout << "Imbalance detected: LL at node " << root->data << endl;
        cout << "Rotation performed:" << endl;
        cout << "Right Rotation" << endl << endl;
        imbalanceCount++;
        return rightRotate(root);
    }

    if (balance < -1 && key > root->right->data) {
        cout << "Imbalance detected: RR at node " << root->data << endl;
        cout << "Rotation performed:" << endl;
        cout << "Left Rotation" << endl << endl;
        imbalanceCount++;
        return leftRotate(root);
    }

    if (balance > 1 && key > root->left->data) {
        cout << "Imbalance detected: LR at node " << root->data << endl;
        cout << "Rotations performed:" << endl;
        cout << "Left Rotation followed by Right Rotation" << endl << endl;
        imbalanceCount++;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && key < root->right->data) {
        cout << "Imbalance detected: RL at node " << root->data << endl;
        cout << "Rotations performed:" << endl;
        cout << "Right Rotation followed by Left Rotation" << endl << endl;
        imbalanceCount++;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* constructAVL(vector<int> &keys, int n) {
    Node* root = nullptr;
    for (int i = 0; i < n; i++)
        root = insert(root, keys[i]);
    return root;
}

void inorder(Node* root) {
    if (root == nullptr)
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == nullptr)
        return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void displayBalance(Node* root) {
    if (root == nullptr)
        return;
    displayBalance(root->left);
    int balance = getHeight(root->left) - getHeight(root->right);
    cout << left << setw(9) << root->data
         << setw(11) << root->height
         << balance << endl;
    displayBalance(root->right);
}

bool isAVL(Node* root) {
    if (root == nullptr)
        return true;
    int balance = getBalance(root);
    if (balance < -1 || balance > 1)
        return false;
    return isAVL(root->left) && isAVL(root->right);
}

void deleteTree(Node* root) {
    if (root == nullptr)
        return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    int tests;
    cout << "Enter number of test cases: ";
    cin >> tests;

    for (int t = 1; t <= tests; t++) {
        cout << "\n========== Test Case " << t << " ==========" << endl;

        int n;
        cout << "Enter number of keys: ";
        cin >> n;

        vector<int> keys(n);
        cout << "Enter " << n << " keys: ";
        for (int i = 0; i < n; i++)
            cin >> keys[i];

        cout << "\nInput sequence: ";
        for (int i = 0; i < n; i++)
            cout << keys[i] << " ";
        cout << endl << endl;

        imbalanceCount = 0;
        Node* root = constructAVL(keys, n);

        if (imbalanceCount == 0)
            cout << "No imbalance detected - no rotation required" << endl << endl;

        cout << "Inorder Traversal:" << endl;
        inorder(root);
        cout << endl << endl;

        cout << "Preorder Traversal:" << endl;
        preorder(root);
        cout << endl << endl;

        cout << left << setw(9) << "Node" << setw(11) << "Height" << "Balance Factor" << endl;
        displayBalance(root);
        cout << endl;

        if (isAVL(root))
            cout << "AVL Condition: Satisfied" << endl;
        else
            cout << "AVL Condition: Not Satisfied" << endl;

        deleteTree(root);
    }

    return 0;
}
