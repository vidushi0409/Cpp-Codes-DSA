#include <iostream>
#include <vector>
#include <string>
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
    if (root == nullptr)
        return createNode(key);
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

Node* minimum(Node* root) {
    if (root == nullptr)
        return nullptr;
    while (root->left != nullptr)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr)
        return nullptr;

    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {

        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }

        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* successor = minimum(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return root;
}

Node* findNode(Node* root, int key) {
    while (root != nullptr && root->data != key) {
        if (key < root->data)
            root = root->left;
        else
            root = root->right;
    }
    return root;
}

string deletionCase(Node* node) {
    if (node->left == nullptr && node->right == nullptr)
        return "Case 1 - Leaf node (no child)";
    if (node->left == nullptr || node->right == nullptr)
        return "Case 2 - Node with one child";
    return "Case 3 - Node with two children";
}

void display(Node* root) {
    cout << "  Inorder  : ";
    inorder(root);
    cout << endl;
    cout << "  Preorder : ";
    preorder(root);
    cout << endl;
}

void deleteTree(Node* root) {
    if (root == nullptr)
        return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    int n;
    cout << "Enter number of keys: ";
    cin >> n;

    vector<int> keys(n);
    cout << "Enter " << n << " keys: ";
    for (int i = 0; i < n; i++)
        cin >> keys[i];

    Node* root = constructBST(keys, n);
    cout << "\nConstructed BST:" << endl;
    display(root);
    deleteTree(root);

    for (int test = 1; test <= 3; test++) {
        int key;
        cout << "\n========== Deletion " << test << " ==========" << endl;
        cout << "Enter key to be deleted: ";
        cin >> key;

        root = constructBST(keys, n);

        cout << "BST before deletion:" << endl;
        display(root);

        Node* target = findNode(root, key);
        if (target == nullptr) {
            cout << "Key " << key << " is not present in the BST" << endl;
        } else {
            cout << deletionCase(target) << endl;
            root = deleteNode(root, key);
            cout << "Deleted key: " << key << endl;
            cout << "BST after deletion:" << endl;
            display(root);
        }

        deleteTree(root);
    }

    return 0;
}
