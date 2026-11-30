# Data Structures Practicals (DSC 07)

C++ solutions to the practical list of **Data Structures (DSC 07)**, B.Sc. (H) Computer Science, Semester III, University of Delhi (NEP UGCF 2022).

Click a question in the index to jump to its program.

## Index

| Q. No. | Question |
|:---:|---|
| 1 | [Write a program to implement singly linked list as an ADT that supports the following operations: (i) Insert an element x at the beginning of the singly linked list (ii) Insert an element x at ith position in the singly linked list (iii) Remove an element from the beginning of the singly linked list (iv) Remove an element from ith position in the singly linked list (v) Search for an element x in the singly linked list and return its pointer](#question-1) |
| 2 | [Write a program to implement doubly linked list as an ADT that supports the following operations: (i) Insert an element x at the beginning of the doubly linked list (ii) Insert an element x at the end of the doubly linked list (iii) Remove an element from the beginning of the doubly linked list (iv) Remove an element from the end of the doubly linked list](#question-2) |
| 3 | [Write a program to implement circular linked list as an ADT which supports the following operations: (i) Insert an element x in the list (ii) Remove an element from the list (iii) Search for an element x in the list and return its pointer](#question-3) |
| 4 | [Implement Stack as an ADT and use it to evaluate a prefix/postfix expression.](#question-4) |
| 5 | [Implement Queue as an ADT.](#question-5) |
| 6 | [Write a program to implement Binary Search Tree as an ADT which supports the following operations: (i) Insert an element x (ii) Delete an element x (iii) Search for an element x in the BST (iv) Display the elements of the BST in preorder, inorder, and postorder traversal](#question-6) |
| 7 | [Write a program to implement insert and search operation in AVL trees.](#question-7) |

**How to run:** copy a program into a file, then compile and run it with `g++ file.cpp -o prog` and `./prog`. Each program is menu-driven.

---

## Question 1

**Write a program to implement singly linked list as an ADT that supports the following operations:**

- (i) Insert an element x at the beginning of the singly linked list
- (ii) Insert an element x at ith position in the singly linked list
- (iii) Remove an element from the beginning of the singly linked list
- (iv) Remove an element from ith position in the singly linked list
- (v) Search for an element x in the singly linked list and return its pointer

```cpp
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int d, Node* n = NULL) : data(d), next(n) {}
};

class SinglyLinkedList {
    Node* head;
    int count;

public:
    SinglyLinkedList() : head(NULL), count(0) {}

    ~SinglyLinkedList() {
        while (head != NULL) removeFront();
    }

    bool empty() const { return head == NULL; }
    int size() const { return count; }

    // i. Insert x at the beginning
    void insertFront(int x) {
        head = new Node(x, head);
        count++;
    }

    // ii. Insert x at position i (positions start at 1)
    bool insertAt(int i, int x) {
        if (i < 1 || i > count + 1) return false;
        if (i == 1) { insertFront(x); return true; }
        Node* p = head;
        for (int k = 1; k < i - 1; k++) p = p->next;   // p = node at position i-1
        p->next = new Node(x, p->next);
        count++;
        return true;
    }

    // iii. Remove the element at the beginning
    bool removeFront(int* removed = NULL) {
        if (empty()) return false;
        Node* t = head;
        if (removed) *removed = t->data;
        head = head->next;
        delete t;
        count--;
        return true;
    }

    // iv. Remove the element at position i
    bool removeAt(int i, int* removed = NULL) {
        if (i < 1 || i > count) return false;
        if (i == 1) return removeFront(removed);
        Node* p = head;
        for (int k = 1; k < i - 1; k++) p = p->next;   // p = node at position i-1
        Node* t = p->next;
        if (removed) *removed = t->data;
        p->next = t->next;
        delete t;
        count--;
        return true;
    }

    // v. Search for x and return a pointer to its node (NULL if absent)
    Node* search(int x) const {
        for (Node* p = head; p != NULL; p = p->next)
            if (p->data == x) return p;
        return NULL;
    }

    void display() const {
        if (empty()) { cout << "List is empty\n"; return; }
        cout << "List: ";
        for (Node* p = head; p != NULL; p = p->next) cout << p->data << " -> ";
        cout << "NULL\n";
    }
};

int main() {
    SinglyLinkedList list;
    int choice, x, i;
    do {
        cout << "\n--- Singly Linked List ---\n"
             << "1. Insert at beginning\n2. Insert at position i\n"
             << "3. Remove from beginning\n4. Remove from position i\n"
             << "5. Search\n6. Display\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
        case 1:
            cout << "Enter element: "; cin >> x;
            list.insertFront(x);
            list.display();
            break;
        case 2:
            cout << "Enter position and element: "; cin >> i >> x;
            if (list.insertAt(i, x)) list.display();
            else cout << "Invalid position\n";
            break;
        case 3:
            if (list.removeFront(&x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 4:
            cout << "Enter position: "; cin >> i;
            if (list.removeAt(i, &x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "Invalid position\n";
            break;
        case 5: {
            cout << "Enter element to search: "; cin >> x;
            Node* p = list.search(x);
            if (p) cout << x << " found at address " << p << "\n";
            else cout << x << " not found\n";
            break;
        }
        case 6:
            list.display();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

[Back to index](#index)

---

## Question 2

**Write a program to implement doubly linked list as an ADT that supports the following operations:**

- (i) Insert an element x at the beginning of the doubly linked list
- (ii) Insert an element x at the end of the doubly linked list
- (iii) Remove an element from the beginning of the doubly linked list
- (iv) Remove an element from the end of the doubly linked list

```cpp
#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int d = 0) : data(d), prev(NULL), next(NULL) {}
};

// Uses two sentinel nodes (header and trailer) that hold no data,
// so inserting and removing never needs special cases for the ends.
class DoublyLinkedList {
    DNode* header;
    DNode* trailer;

    // insert x just before node v
    void add(DNode* v, int x) {
        DNode* u = new DNode(x);
        u->prev = v->prev;
        u->next = v;
        v->prev->next = u;
        v->prev = u;
    }
    // unlink node v and return its value
    int remove(DNode* v) {
        int x = v->data;
        v->prev->next = v->next;
        v->next->prev = v->prev;
        delete v;
        return x;
    }

public:
    DoublyLinkedList() {
        header = new DNode;
        trailer = new DNode;
        header->next = trailer;
        trailer->prev = header;
    }
    ~DoublyLinkedList() {
        while (!empty()) removeFront();
        delete header;
        delete trailer;
    }

    bool empty() const { return header->next == trailer; }

    void insertFront(int x) { add(header->next, x); }   // i
    void insertBack(int x) { add(trailer, x); }          // ii

    bool removeFront(int* removed = NULL) {              // iii
        if (empty()) return false;
        int x = remove(header->next);
        if (removed) *removed = x;
        return true;
    }
    bool removeBack(int* removed = NULL) {               // iv
        if (empty()) return false;
        int x = remove(trailer->prev);
        if (removed) *removed = x;
        return true;
    }

    void display() const {
        if (empty()) { cout << "List is empty\n"; return; }
        cout << "Forward : NULL <-> ";
        for (DNode* p = header->next; p != trailer; p = p->next) cout << p->data << " <-> ";
        cout << "NULL\nBackward: NULL <-> ";
        for (DNode* p = trailer->prev; p != header; p = p->prev) cout << p->data << " <-> ";
        cout << "NULL\n";
    }
};

int main() {
    DoublyLinkedList list;
    int choice, x;
    do {
        cout << "\n--- Doubly Linked List ---\n"
             << "1. Insert at beginning\n2. Insert at end\n"
             << "3. Remove from beginning\n4. Remove from end\n"
             << "5. Display\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
        case 1:
            cout << "Enter element: "; cin >> x;
            list.insertFront(x);
            list.display();
            break;
        case 2:
            cout << "Enter element: "; cin >> x;
            list.insertBack(x);
            list.display();
            break;
        case 3:
            if (list.removeFront(&x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 4:
            if (list.removeBack(&x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 5:
            list.display();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

[Back to index](#index)

---

## Question 3

**Write a program to implement circular linked list as an ADT which supports the following operations:**

- (i) Insert an element x in the list
- (ii) Remove an element from the list
- (iii) Search for an element x in the list and return its pointer

```cpp
#include <iostream>
using namespace std;

struct CNode {
    int data;
    CNode* next;
    CNode(int d) : data(d), next(NULL) {}
};

// The list keeps one pointer, tail (the last node).
// tail->next is the first node, so both ends are reachable in O(1).
class CircularLinkedList {
    CNode* tail;

public:
    CircularLinkedList() : tail(NULL) {}
    ~CircularLinkedList() {
        while (tail != NULL) remove(tail->data);
    }

    bool empty() const { return tail == NULL; }

    // i. Insert x at the end of the list
    void insert(int x) {
        CNode* v = new CNode(x);
        if (tail == NULL) {
            v->next = v;              // a single node points to itself
        } else {
            v->next = tail->next;     // new node points to the first node
            tail->next = v;
        }
        tail = v;
    }

    // ii. Remove the first occurrence of x
    bool remove(int x) {
        if (tail == NULL) return false;
        CNode* prev = tail;
        do {
            CNode* cur = prev->next;
            if (cur->data == x) {
                if (cur == prev) {            // it was the only node
                    tail = NULL;
                } else {
                    prev->next = cur->next;
                    if (cur == tail) tail = prev;
                }
                delete cur;
                return true;
            }
            prev = cur;
        } while (prev != tail);
        return false;
    }

    // iii. Search for x and return a pointer to its node (NULL if absent)
    CNode* search(int x) const {
        if (tail == NULL) return NULL;
        CNode* p = tail->next;
        do {
            if (p->data == x) return p;
            p = p->next;
        } while (p != tail->next);    // stop when we are back at the first node
        return NULL;
    }

    void display() const {
        if (tail == NULL) { cout << "List is empty\n"; return; }
        cout << "List: ";
        CNode* p = tail->next;
        do {
            cout << p->data << " -> ";
            p = p->next;
        } while (p != tail->next);
        cout << "(back to " << tail->next->data << ")\n";
    }
};

int main() {
    CircularLinkedList list;
    int choice, x;
    do {
        cout << "\n--- Circular Linked List ---\n"
             << "1. Insert\n2. Remove\n3. Search\n4. Display\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
        case 1:
            cout << "Enter element: "; cin >> x;
            list.insert(x);
            list.display();
            break;
        case 2:
            cout << "Enter element to remove: "; cin >> x;
            if (list.remove(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << x << " not found\n";
            break;
        case 3: {
            cout << "Enter element to search: "; cin >> x;
            CNode* p = list.search(x);
            if (p) cout << x << " found at address " << p << "\n";
            else cout << x << " not found\n";
            break;
        }
        case 4:
            list.display();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

[Back to index](#index)

---

## Question 4

**Implement Stack as an ADT and use it to evaluate a prefix/postfix expression.**

```cpp
// Enter tokens separated by spaces, e.g. postfix: 6 2 3 + - 3 8 2 / + *  (= 7), prefix: - * 2 3 / 8 4  (= 4)
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

// Stack ADT implemented with a singly linked list (top = head).
template <typename T>
class Stack {
    struct Node {
        T data;
        Node* next;
    };
    Node* topNode;
    int count;

public:
    Stack() : topNode(NULL), count(0) {}
    ~Stack() { while (!empty()) pop(); }

    bool empty() const { return topNode == NULL; }
    int size() const { return count; }

    void push(const T& x) {
        topNode = new Node{x, topNode};
        count++;
    }
    T pop() {
        if (empty()) throw string("Stack underflow");
        Node* t = topNode;
        T x = t->data;
        topNode = t->next;
        delete t;
        count--;
        return x;
    }
    T top() const {
        if (empty()) throw string("Stack is empty");
        return topNode->data;
    }
};

bool isOperator(const string& t) {
    return t == "+" || t == "-" || t == "*" || t == "/" || t == "^";
}

double apply(double a, double b, const string& op) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) throw string("Division by zero");
        return a / b;
    }
    double r = 1;                       // op == "^", integer powers
    for (int i = 0; i < (int)b; i++) r *= a;
    return r;
}

vector<string> tokenize(const string& s) {
    vector<string> tokens;
    stringstream ss(s);
    string t;
    while (ss >> t) tokens.push_back(t);
    return tokens;
}

// Postfix: scan left to right; the first value popped is the RIGHT operand.
double evaluatePostfix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (size_t i = 0; i < tokens.size(); i++) {
        const string& t = tokens[i];
        if (isOperator(t)) {
            double b = st.pop();
            double a = st.pop();
            st.push(apply(a, b, t));
        } else {
            st.push(atof(t.c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}

// Prefix: scan right to left; the first value popped is the LEFT operand.
double evaluatePrefix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (int i = (int)tokens.size() - 1; i >= 0; i--) {
        const string& t = tokens[i];
        if (isOperator(t)) {
            double a = st.pop();
            double b = st.pop();
            st.push(apply(a, b, t));
        } else {
            st.push(atof(t.c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}

int main() {
    int choice;
    string expr;
    do {
        cout << "\n--- Stack: Expression Evaluation ---\n"
             << "1. Evaluate postfix expression\n2. Evaluate prefix expression\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        cin.ignore(1000, '\n');
        if (choice == 1 || choice == 2) {
            cout << "Enter expression (tokens separated by spaces): ";
            getline(cin, expr);
            try {
                double r = (choice == 1) ? evaluatePostfix(expr) : evaluatePrefix(expr);
                cout << "Result = " << r << "\n";
            } catch (const string& e) {
                cout << "Error: " << (e == "Stack underflow" ? "Invalid expression" : e) << "\n";
            }
        } else if (choice != 0) {
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

[Back to index](#index)

---

## Question 5

**Implement Queue as an ADT.**

```cpp
#include <iostream>
using namespace std;

class Queue {
    static const int CAPACITY = 5;
    int Q[CAPACITY];
    int f;      // index of the front element
    int n;      // number of elements

public:
    Queue() : f(0), n(0) {}

    bool empty() const { return n == 0; }
    bool full() const { return n == CAPACITY; }
    int size() const { return n; }

    bool enqueue(int x) {
        if (full()) return false;              // overflow
        Q[(f + n) % CAPACITY] = x;
        n++;
        return true;
    }
    bool dequeue(int* removed = NULL) {
        if (empty()) return false;             // underflow
        if (removed) *removed = Q[f];
        f = (f + 1) % CAPACITY;
        n--;
        return true;
    }
    bool front(int* x) const {
        if (empty()) return false;
        *x = Q[f];
        return true;
    }

    void display() const {
        if (empty()) { cout << "Queue is empty\n"; return; }
        cout << "Front -> ";
        for (int k = 0; k < n; k++) cout << Q[(f + k) % CAPACITY] << " ";
        cout << "<- Rear   (front index = " << f
             << ", rear index = " << (f + n - 1) % CAPACITY << ", size = " << n << ")\n";
    }
};

int main() {
    Queue q;
    int choice, x;
    do {
        cout << "\n--- Queue (circular array, capacity 5) ---\n"
             << "1. Enqueue\n2. Dequeue\n3. Front\n4. Size\n5. Display\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
        case 1:
            cout << "Enter element: "; cin >> x;
            if (q.enqueue(x)) q.display();
            else cout << "Queue overflow: queue is full\n";
            break;
        case 2:
            if (q.dequeue(&x)) { cout << "Dequeued " << x << "\n"; q.display(); }
            else cout << "Queue underflow: queue is empty\n";
            break;
        case 3:
            if (q.front(&x)) cout << "Front element: " << x << "\n";
            else cout << "Queue is empty\n";
            break;
        case 4:
            cout << "Size: " << q.size() << "\n";
            break;
        case 5:
            q.display();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

[Back to index](#index)

---

## Question 6

**Write a program to implement Binary Search Tree as an ADT which supports the following operations:**

- (i) Insert an element x
- (ii) Delete an element x
- (iii) Search for an element x in the BST
- (iv) Display the elements of the BST in preorder, inorder, and postorder traversal

```cpp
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
```

[Back to index](#index)

---

## Question 7

**Write a program to implement insert and search operation in AVL trees.**

```cpp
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
```

[Back to index](#index)
