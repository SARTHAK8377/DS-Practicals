/*
 * Q6. Write a program to implement Binary Search Tree as an ADT which supports
 *     the following operations:
 *     i.   Insert an element x
 *     ii.  Delete an element x
 *     iii. Search for an element x in the BST
 *     iv.  Display the elements of the BST in preorder, inorder, and postorder traversal
 */
#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(NULL), right(NULL) {}
};

class BST {
    Node* root;

    Node* insert(Node* v, int x, bool& added) {
        if (v == NULL) { added = true; return new Node(x); }
        if (x < v->key) v->left = insert(v->left, x, added);
        else if (x > v->key) v->right = insert(v->right, x, added);
        return v;                                   // duplicate: not inserted
    }

    // Deletion by copying: a node with two children takes the key of its
    // inorder successor (smallest key in the right subtree).
    Node* remove(Node* v, int x, bool& removed) {
        if (v == NULL) return NULL;
        if (x < v->key) v->left = remove(v->left, x, removed);
        else if (x > v->key) v->right = remove(v->right, x, removed);
        else {
            removed = true;
            if (v->left == NULL) { Node* r = v->right; delete v; return r; }   // leaf or one child
            if (v->right == NULL) { Node* l = v->left; delete v; return l; }   // one child
            Node* s = v->right;                                                // two children
            while (s->left != NULL) s = s->left;
            v->key = s->key;
            v->right = remove(v->right, s->key, removed);
        }
        return v;
    }

    void preorder(Node* v) const {
        if (v == NULL) return;
        cout << v->key << " ";
        preorder(v->left);
        preorder(v->right);
    }
    void inorder(Node* v) const {
        if (v == NULL) return;
        inorder(v->left);
        cout << v->key << " ";
        inorder(v->right);
    }
    void postorder(Node* v) const {
        if (v == NULL) return;
        postorder(v->left);
        postorder(v->right);
        cout << v->key << " ";
    }
    void destroy(Node* v) {
        if (v == NULL) return;
        destroy(v->left);
        destroy(v->right);
        delete v;
    }

public:
    BST() : root(NULL) {}
    ~BST() { destroy(root); }

    bool empty() const { return root == NULL; }

    bool insert(int x) { bool added = false; root = insert(root, x, added); return added; }   // i
    bool remove(int x) { bool removed = false; root = remove(root, x, removed); return removed; }   // ii

    Node* search(int x) const {                                                    // iii
        Node* v = root;
        while (v != NULL && v->key != x) v = (x < v->key) ? v->left : v->right;
        return v;
    }

    void display() const {                                                         // iv
        if (empty()) { cout << "Tree is empty\n"; return; }
        cout << "Preorder : "; preorder(root); cout << "\n";
        cout << "Inorder  : "; inorder(root); cout << "\n";
        cout << "Postorder: "; postorder(root); cout << "\n";
    }
};

int main() {
    BST tree;
    int choice, x;
    do {
        cout << "\n--- Binary Search Tree ---\n"
             << "1. Insert\n2. Delete\n3. Search\n4. Display traversals\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
        case 1:
            cout << "Enter element: "; cin >> x;
            if (tree.insert(x)) cout << x << " inserted\n";
            else cout << x << " is already in the tree\n";
            break;
        case 2:
            cout << "Enter element to delete: "; cin >> x;
            if (tree.remove(x)) { cout << x << " deleted\n"; tree.display(); }
            else cout << x << " not found\n";
            break;
        case 3:
            cout << "Enter element to search: "; cin >> x;
            if (tree.search(x)) cout << x << " found\n";
            else cout << x << " not found\n";
            break;
        case 4:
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
