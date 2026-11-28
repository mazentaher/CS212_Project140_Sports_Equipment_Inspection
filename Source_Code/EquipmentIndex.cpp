#include "EquipmentIndex.h"

#include "EquipmentList.h"

#include <iostream>

using std::cout;
using std::endl;

namespace equipmentIndex {

namespace {

struct Node {
    int data;
    equipment::node* record;
    struct Node* left, * right;
    Node(int data, equipment::node* record) {
        this->data = data;
        this->record = record;
        left = right = NULL;
    }
};
Node* root = nullptr;

Node* insert(Node* root, int key, equipment::node* record) {
    if (root == nullptr)
        return new Node(key, record);

    if (key < root->data)
        root->left = insert(root->left, key, record);
    else
        root->right = insert(root->right, key, record);

    return root;
}

Node* search(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (root->data == key) return root;

    if (key > root->data)
        return search(root->right, key);
    else
        return search(root->left, key);
}

Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr)
        curr = curr->left;
    return curr;
}

Node* delNode(Node* root, int x) {
    if (root == nullptr)
        return root;

    if (root->data > x)
        root->left = delNode(root->left, x);
    else if (root->data < x)
        root->right = delNode(root->right, x);
    else {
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
        Node* succ = getSuccessor(root);
        root->data = succ->data;
        root->record = succ->record;
        root->right = delNode(root->right, succ->data);
    }
    return root;
}

void inorderTraversal(Node* node) {
    if (node == NULL)
        return;
    inorderTraversal(node->left);
    cout << node->data << " ";
    inorderTraversal(node->right);
}

void preorderTraversal(Node* node) {
    if (node == NULL)
        return;
    cout << node->data << " ";
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

void postorderTraversal(Node* node) {
    if (node == NULL)
        return;
    postorderTraversal(node->left);
    postorderTraversal(node->right);
    cout << node->data << " ";
}

} // namespace

void addRecord(equipment::node* record) {
    root = insert(root, record->id, record);
}

void linkRecord(equipment::node* record) {
    search(root, record->id)->record = record;
}

void removeRecord(int id) {
    root = delNode(root, id);
}

equipment::node* findRecord(int id) {
    Node* match = search(root, id);
    return match == nullptr ? nullptr : match->record;
}

bool isEmpty() {
    return root == nullptr;
}

void showTraversals() {
    if (root == nullptr) {
        cout << "Tree is empty.\n";
        return;
    }
    cout << "Inorder   : ";
    inorderTraversal(root);
    cout << endl;
    cout << "Preorder  : ";
    preorderTraversal(root);
    cout << endl;
    cout << "Postorder : ";
    postorderTraversal(root);
    cout << endl;
}

} // namespace equipmentIndex
