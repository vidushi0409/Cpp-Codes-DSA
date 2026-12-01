#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int key) {
    Node* newNode = new Node;
    newNode->data = key;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

Node* insert(Node* root, int key) {
    if (root == nullptr) {
        root = createNode(key);
        return root;
    }

    if (key < root->data)
        root->left = insert(root->left, key);
    else if (key > root->data)
        root->right = insert(root->right, key);

    return root;
}

Node* constructBST(vector<int> &keys, int n) {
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

bool search(Node* root, int key) {
    if (root == nullptr)
        return false;
    if (key == root->data)
        return true;
    if (key < root->data)
        return search(root->left, key);
    else
        return search(root->right, key);
}

Node* minimum(Node* root) {
    if (root == nullptr)
        return nullptr;
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Node* maximum(Node* root) {
    if (root == nullptr)
        return nullptr;
    while (root->right != nullptr)
        root = root->right;
    return root;
}

int main() {
    int n;
    cout << "Enter number of keys: ";
    cin >> n;

    vector<int> keys(n);
    cout << "Enter " << n << " keys: ";
    for (int i = 0; i < n; i++)
        cin >> keys[i];

    int key;
    cout << "Enter key to search: ";
    cin >> key;

    Node* root = constructBST(keys, n);

    cout << "\nInorder traversal  : ";
    inorder(root);
    cout << endl;

    cout << "Preorder traversal : ";
    preorder(root);
    cout << endl;

    if (search(root, key))
        cout << "Search result      : " << key << " FOUND" << endl;
    else
        cout << "Search result      : " << key << " NOT FOUND" << endl;

    Node* minNode = minimum(root);
    Node* maxNode = maximum(root);

    if (minNode == nullptr) {
        cout << "Tree is empty" << endl;
    } else {
        cout << "Minimum element    : " << minNode->data << endl;
        cout << "Maximum element    : " << maxNode->data << endl;
    }

    return 0;
}
