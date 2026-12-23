#include <iostream>
#include <string>
#include <algorithm> // For std::max
using namespace std;

struct Node {
    string keyword;
    string meaning;
    Node* left;
    Node* right;

    Node(string k, string m) {
        keyword = k;
        meaning = m;
        left = nullptr;
        right = nullptr;
    }
};

class Dictionary {
private:
    Node* root;
    // Recursive helper functions added in Steps 2-6
public:
    Dictionary() {
        root = nullptr;
    }
};

// Private helper inside Dictionary class
Node* insertNode(Node* current, string key, string val) {
    if (current == nullptr) {
        cout << "Keyword '" << key << "' added successfully.\n";
        return new Node(key, val);
    }
    if (key < current->keyword) {
        current->left = insertNode(current->left, key, val);
    } else if (key > current->keyword) {
        current->right = insertNode(current->right, key, val);
    } else {
        cout << "Keyword '" << key << "' already exists! Use update option.\n";
    }
    return current;
}

// Public wrapper
void addKeyword(string key, string val) {
    root = insertNode(root, key, val);
}

// Public method inside Dictionary class
void updateMeaning(string key, string newMeaning) {
    Node* current = root;
    while (current != nullptr) {
        if (key == current->keyword) {
            current->meaning = newMeaning;
            cout << "Meaning updated for '" << key << "'.\n";
            return;
        } else if (key < current->keyword) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    cout << "Keyword '" << key << "' not found in the dictionary.\n";
}

// Private helper to find minimum node in a subtree
Node* findMin(Node* node) {
    while (node && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Private recursive deletion helper
Node* deleteNode(Node* current, string key) {
    if (current == nullptr) {
        cout << "Keyword '" << key << "' not found.\n";
        return nullptr;
    }
    if (key < current->keyword) {
        current->left = deleteNode(current->left, key);
    } else if (key > current->keyword) {
        current->right = deleteNode(current->right, key);
    } else {
        // Case 1 & 2: Zero or one child
        if (current->left == nullptr) {
            Node* temp = current->right;
            delete current;
            cout << "Keyword '" << key << "' deleted.\n";
            return temp;
        } else if (current->right == nullptr) {
            Node* temp = current->left;
            delete current;
            cout << "Keyword '" << key << "' deleted.\n";
            return temp;
        }
        // Case 3: Two children
        Node* temp = findMin(current->right);
        current->keyword = temp->keyword;
        current->meaning = temp->meaning;
        current->right = deleteNode(current->right, temp->keyword);
    }
    return current;
}

// Public wrapper
void removeKeyword(string key) {
    root = deleteNode(root, key);
}

// Private helper for Ascending Order (Left -> Root -> Right)
void displayAscending(Node* current) {
    if (current == nullptr) return;
    displayAscending(current->left);
    cout << "  " << current->keyword << " : " << current->meaning << endl;
    displayAscending(current->right);
}

// Private helper for Descending Order (Right -> Root -> Left)
void displayDescending(Node* current) {
    if (current == nullptr) return;
    displayDescending(current->right);
    cout << "  " << current->keyword << " : " << current->meaning << endl;
    displayDescending(current->left);
}

// Public wrappers
void showAscending() {
    if (!root) { cout << "Dictionary is empty.\n"; return; }
    cout << "\n--- Dictionary (Ascending Order) ---\n";
    displayAscending(root);
}

void showDescending() {
    if (!root) { cout << "Dictionary is empty.\n"; return; }
    cout << "\n--- Dictionary (Descending Order) ---\n";
    displayDescending(root);
}

// Private helper to calculate tree height in nodes
int getHeight(Node* current) {
    if (current == nullptr) {
        return 0;
    }
    int leftHeight = getHeight(current->left);
    int rightHeight = getHeight(current->right);
    return max(leftHeight, rightHeight) + 1;
}

// Public wrapper
void maxComparisons() {
    int comparisons = getHeight(root);
    cout << "Maximum comparisons required to find any keyword: " << comparisons << endl;
}
