#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Node {
    string keyword;
    string meaning;
    Node* left;
    Node* right;
    Node(string k, string m) : keyword(k), meaning(m), left(nullptr), right(nullptr) {}
};

class Dictionary {
private:
    Node* root;

    Node* insertNode(Node* current, string key, string val) {
        if (current == nullptr) {
            cout << "Keyword '" << key << "' added.\n";
            return new Node(key, val);
        }
        if (key < current->keyword)
            current->left = insertNode(current->left, key, val);
        else if (key > current->keyword)
            current->right = insertNode(current->right, key, val);
        else
            cout << "Keyword already exists!\n";
        return current;
    }

    Node* findMin(Node* node) {
        while (node && node->left != nullptr)
            node = node->left;
        return node;
    }

    Node* deleteNode(Node* current, string key) {
        if (current == nullptr) {
            cout << "Keyword not found.\n";
            return nullptr;
        }
        if (key < current->keyword) {
            current->left = deleteNode(current->left, key);
        } else if (key > current->keyword) {
            current->right = deleteNode(current->right, key);
        } else {
            if (current->left == nullptr) {
                Node* temp = current->right;
                delete current;
                cout << "Keyword deleted.\n";
                return temp;
            } else if (current->right == nullptr) {
                Node* temp = current->left;
