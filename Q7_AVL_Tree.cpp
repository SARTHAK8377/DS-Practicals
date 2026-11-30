/*
 * Q7. Write a program to implement insert and search operation in AVL trees.
 */
#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;          // height of a leaf = 0
    Node* left;
    Node* right;
    Node(int k) : key(k), height(0), left(NULL), right(NULL) {}
};

class AVLTree {
    Node* root;

    static int height(Node* n) { return n ? n->height : -1; }
    static int balanceFactor(Node* n) { return height(n->left) - height(n->right); }
    static void update(Node* n) {
        int hl = height(n->left), hr = height(n->right);
        n->height = 1 + (hl > hr ? hl : hr);
    }

    static Node* rotateRight(Node* z) {
        Node* y = z->left;
        z->left = y->right;
        y->right = z;
        update(z);
        update(y);
        return y;
    }
    static Node* rotateLeft(Node* z) {
        Node* y = z->right;
        z->right = y->left;
        y->left = z;
        update(z);
        update(y);
        return y;
    }

    Node* insert(Node* n, int x, bool& added) {
        if (n == NULL) { added = true; return new Node(x); }
        if (x < n->key) n->left = insert(n->left, x, added);
        else if (x > n->key) n->right = insert(n->right, x, added);
        else return n;                                   // duplicate: not inserted

        update(n);
        int bf = balanceFactor(n);
        if (bf > 1 && x < n->left->key) {               // LL case
            cout << "  LL imbalance at " << n->key << ": right rotation\n";
            return rotateRight(n);
        }
        if (bf < -1 && x > n->right->key) {             // RR case
            cout << "  RR imbalance at " << n->key << ": left rotation\n";
            return rotateLeft(n);
        }
        if (bf > 1) {                                   // LR case
            cout << "  LR imbalance at " << n->key << ": left-right rotation\n";
            n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (bf < -1) {                                  // RL case
            cout << "  RL imbalance at " << n->key << ": right-left rotation\n";
            n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }

    void inorder(Node* n) const {
        if (n == NULL) return;
        inorder(n->left);
        cout << n->key << " ";
        inorder(n->right);
    }
    void preorder(Node* n) const {
        if (n == NULL) return;
        cout << n->key << "(bf " << balanceFactor(n) << ") ";
        preorder(n->left);
        preorder(n->right);
    }
    // Prints the tree sideways: the root is on the left, right subtree on top.
    void printTree(Node* n, int depth) const {
        if (n == NULL) return;
        printTree(n->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "      ";
        cout << n->key << "\n";
        printTree(n->left, depth + 1);
    }
    void destroy(Node* n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    AVLTree() : root(NULL) {}
    ~AVLTree() { destroy(root); }

    bool insert(int x) { bool added = false; root = insert(root, x, added); return added; }

    Node* search(int x) const {
        Node* n = root;
        while (n != NULL && n->key != x) n = (x < n->key) ? n->left : n->right;
        return n;
    }

    void display() const {
        if (root == NULL) { cout << "Tree is empty\n"; return; }
        cout << "Inorder : "; inorder(root); cout << "\n";
        cout << "Preorder: "; preorder(root); cout << "\n";
        cout << "Tree (rotated 90 degrees, root on the left):\n";
        printTree(root, 0);
    }
};

int main() {
    AVLTree tree;
    int choice, x;
    do {
        cout << "\n--- AVL Tree ---\n"
             << "1. Insert\n2. Search\n3. Display\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
        case 1:
            cout << "Enter element: "; cin >> x;
            if (tree.insert(x)) { cout << x << " inserted\n"; tree.display(); }
            else cout << x << " is already in the tree\n";
            break;
        case 2:
            cout << "Enter element to search: "; cin >> x;
            if (tree.search(x)) cout << x << " found\n";
            else cout << x << " not found\n";
            break;
        case 3:
            tree.display();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
