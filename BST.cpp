#include <iostream>
struct BSTNode {
    int data;
    BSTNode* left;
    BSTNode* right;
    BSTNode(int val) : data(val), left(nullptr), right(nullptr) {}
};
class BST {
private:
    BSTNode* root;
    BSTNode* insertHelper(BSTNode* node, int val) {
        if (!node) return new BSTNode(val);
        if (val < node->data) {
            node->left = insertHelper(node->left, val);
        } else if (val > node->data) {
            node->right = insertHelper(node->right, val);
        }
        return node;
    }
    bool searchHelper(BSTNode* node, int val) {
        if (!node) return false;
        if (node->data == val) return true;
        if (val < node->data) return searchHelper(node->left, val);
        return searchHelper(node->right, val);
    }
    BSTNode* findMin(BSTNode* node) {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }
    BSTNode* removeHelper(BSTNode* node, int val) {
        if (!node) return nullptr;
        if (val < node->data) {
            node->left = removeHelper(node->left, val);
        } else if (val > node->data) {
            node->right = removeHelper(node->right, val);
        } else {
            if (!node->left) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* temp = findMin(node->right);
            node->data = temp->data; // Copy value
            node->right = removeHelper(node->right, temp->data);
        }
        return node;
    }
    void inorderHelper(BSTNode* node) {
        if (!node) return;
        inorderHelper(node->left);
        std::cout << node->data << " ";
        inorderHelper(node->right);
    }
    void destroyTree(BSTNode* node) {
        if (!node) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
public:
    BST() : root(nullptr) {}
    void insert(int val) { root = insertHelper(root, val); }
    bool search(int val) { return searchHelper(root, val); }
    void remove(int val) { root = removeHelper(root, val); }
    void display() {
        inorderHelper(root);
        std::cout << "\n";
    }
    ~BST() { destroyTree(root); }
};
int main() {
    BST tree;
    std::cout << "\n--- Binary Search Tree Demonstration ---\n";
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    std::cout << "Inorder traversal (Sorted representation): ";
    tree.display();
    std::cout << "Searching for 40: " << (tree.search(40) ? "Found" : "Not Found") << "\n";
    std::cout << "Searching for 90: " << (tree.search(90) ? "Found" : "Not Found") << "\n";
    std::cout << "Removing node 30 (Node with two children)...\n";
    tree.remove(30);
    std::cout << "Inorder traversal after removal: ";
    tree.display();
    return 0;
}