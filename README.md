# Data Structures Practicals (DSC 07)

C++ and Python solutions to the practical list of **Data Structures (DSC 07)**, B.Sc. (H) Computer Science, Semester III, University of Delhi (NEP UGCF 2022).

Click a question to jump to it, or click **C++** / **Python** to jump straight to that version.

## Index

| Q. No. | Question | Code |
|:---:|---|:---:|
| 1 | [Write a program to implement singly linked list as an ADT that supports the following operations: (i) Insert an element x at the beginning of the singly linked list (ii) Insert an element x at ith position in the singly linked list (iii) Remove an element from the beginning of the singly linked list (iv) Remove an element from ith position in the singly linked list (v) Search for an element x in the singly linked list and return its pointer](#question-1) | [C++](#c-code) · [Python](#python-code) |
| 2 | [Write a program to implement doubly linked list as an ADT that supports the following operations: (i) Insert an element x at the beginning of the doubly linked list (ii) Insert an element x at the end of the doubly linked list (iii) Remove an element from the beginning of the doubly linked list (iv) Remove an element from the end of the doubly linked list](#question-2) | [C++](#c-code-1) · [Python](#python-code-1) |
| 3 | [Write a program to implement circular linked list as an ADT which supports the following operations: (i) Insert an element x in the list (ii) Remove an element from the list (iii) Search for an element x in the list and return its pointer](#question-3) | [C++](#c-code-2) · [Python](#python-code-2) |
| 4 | [Implement Stack as an ADT and use it to evaluate a prefix/postfix expression.](#question-4) | [C++](#c-code-3) · [Python](#python-code-3) |
| 5 | [Implement Queue as an ADT.](#question-5) | [C++](#c-code-4) · [Python](#python-code-4) |
| 6 | [Write a program to implement Binary Search Tree as an ADT which supports the following operations: (i) Insert an element x (ii) Delete an element x (iii) Search for an element x in the BST (iv) Display the elements of the BST in preorder, inorder, and postorder traversal](#question-6) | [C++](#c-code-5) · [Python](#python-code-5) |
| 7 | [Write a program to implement insert and search operation in AVL trees.](#question-7) | [C++](#c-code-6) · [Python](#python-code-6) |

## How to use

Each question has a **Full program** block (click it to open) that you can copy in one go and run. Below it, the same program is split into one code block per part of the question, so you can copy just the part you need. A single part on its own will not compile or run, because it needs the setup block and the main program.

- **C++:** save as `q1.cpp`, then run `g++ q1.cpp -o q1` and `./q1`
- **Python:** save as `q1.py`, then run `python q1.py`

In the Python blocks, the indented parts are methods of the class from the setup block, so keep their indentation when you paste them.

---

## Question 1

**Write a program to implement singly linked list as an ADT that supports the following operations:**

- (i) Insert an element x at the beginning of the singly linked list
- (ii) Insert an element x at ith position in the singly linked list
- (iii) Remove an element from the beginning of the singly linked list
- (iv) Remove an element from ith position in the singly linked list
- (v) Search for an element x in the singly linked list and return its pointer

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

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
    ~SinglyLinkedList() { int t; while (removeFront(t)) {} }

    void insertFront(int x);               // (i)
    bool insertAt(int i, int x);           // (ii)
    bool removeFront(int& removed);        // (iii)
    bool removeAt(int i, int& removed);    // (iv)
    Node* search(int x) const;             // (v)
    void display() const;
};

void SinglyLinkedList::display() const {
    if (head == NULL) { cout << "List is empty\n"; return; }
    cout << "List: ";
    for (Node* p = head; p != NULL; p = p->next) cout << p->data << " -> ";
    cout << "NULL\n";
}

void SinglyLinkedList::insertFront(int x) {
    head = new Node(x, head);      // new node points to the old first node
    count++;
}

// positions start at 1
bool SinglyLinkedList::insertAt(int i, int x) {
    if (i < 1 || i > count + 1) return false;
    if (i == 1) { insertFront(x); return true; }
    Node* p = head;
    for (int k = 1; k < i - 1; k++) p = p->next;    // p = node at position i-1
    p->next = new Node(x, p->next);
    count++;
    return true;
}

bool SinglyLinkedList::removeFront(int& removed) {
    if (head == NULL) return false;
    Node* t = head;
    removed = t->data;
    head = head->next;
    delete t;
    count--;
    return true;
}

bool SinglyLinkedList::removeAt(int i, int& removed) {
    if (i < 1 || i > count) return false;
    if (i == 1) return removeFront(removed);
    Node* p = head;
    for (int k = 1; k < i - 1; k++) p = p->next;    // p = node at position i-1
    Node* t = p->next;
    removed = t->data;
    p->next = t->next;                              // bypass the node, then free it
    delete t;
    count--;
    return true;
}

Node* SinglyLinkedList::search(int x) const {
    for (Node* p = head; p != NULL; p = p->next)
        if (p->data == x) return p;
    return NULL;                                    // not found
}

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
            list.insertFront(x); list.display();
            break;
        case 2:
            cout << "Enter position and element: "; cin >> i >> x;
            if (list.insertAt(i, x)) list.display(); else cout << "Invalid position\n";
            break;
        case 3:
            if (list.removeFront(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 4:
            cout << "Enter position: "; cin >> i;
            if (list.removeAt(i, x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "Invalid position\n";
            break;
        case 5: {
            cout << "Enter element to search: "; cin >> x;
            Node* p = list.search(x);
            if (p) cout << x << " found at address " << p << "\n";
            else cout << x << " not found\n";
            break;
        }
        case 6: list.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Setup: header files, node structure and class**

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
    ~SinglyLinkedList() { int t; while (removeFront(t)) {} }

    void insertFront(int x);               // (i)
    bool insertAt(int i, int x);           // (ii)
    bool removeFront(int& removed);        // (iii)
    bool removeAt(int i, int& removed);    // (iv)
    Node* search(int x) const;             // (v)
    void display() const;
};

void SinglyLinkedList::display() const {
    if (head == NULL) { cout << "List is empty\n"; return; }
    cout << "List: ";
    for (Node* p = head; p != NULL; p = p->next) cout << p->data << " -> ";
    cout << "NULL\n";
}
```

**(i) Insert an element x at the beginning**

```cpp
void SinglyLinkedList::insertFront(int x) {
    head = new Node(x, head);      // new node points to the old first node
    count++;
}
```

**(ii) Insert an element x at ith position**

```cpp
// positions start at 1
bool SinglyLinkedList::insertAt(int i, int x) {
    if (i < 1 || i > count + 1) return false;
    if (i == 1) { insertFront(x); return true; }
    Node* p = head;
    for (int k = 1; k < i - 1; k++) p = p->next;    // p = node at position i-1
    p->next = new Node(x, p->next);
    count++;
    return true;
}
```

**(iii) Remove an element from the beginning**

```cpp
bool SinglyLinkedList::removeFront(int& removed) {
    if (head == NULL) return false;
    Node* t = head;
    removed = t->data;
    head = head->next;
    delete t;
    count--;
    return true;
}
```

**(iv) Remove an element from ith position**

```cpp
bool SinglyLinkedList::removeAt(int i, int& removed) {
    if (i < 1 || i > count) return false;
    if (i == 1) return removeFront(removed);
    Node* p = head;
    for (int k = 1; k < i - 1; k++) p = p->next;    // p = node at position i-1
    Node* t = p->next;
    removed = t->data;
    p->next = t->next;                              // bypass the node, then free it
    delete t;
    count--;
    return true;
}
```

**(v) Search for an element x and return its pointer**

```cpp
Node* SinglyLinkedList::search(int x) const {
    for (Node* p = head; p != NULL; p = p->next)
        if (p->data == x) return p;
    return NULL;                                    // not found
}
```

**Main program (menu)**

```cpp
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
            list.insertFront(x); list.display();
            break;
        case 2:
            cout << "Enter position and element: "; cin >> i >> x;
            if (list.insertAt(i, x)) list.display(); else cout << "Invalid position\n";
            break;
        case 3:
            if (list.removeFront(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 4:
            cout << "Enter position: "; cin >> i;
            if (list.removeAt(i, x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "Invalid position\n";
            break;
        case 5: {
            cout << "Enter element to search: "; cin >> x;
            Node* p = list.search(x);
            if (p) cout << x << " found at address " << p << "\n";
            else cout << x << " not found\n";
            break;
        }
        case 6: list.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class Node:
    def __init__(self, data, next=None):
        self.data = data
        self.next = next


class SinglyLinkedList:
    def __init__(self):
        self.head = None
        self.count = 0

    def display(self):
        if self.head is None:
            print("List is empty")
            return
        items = []
        p = self.head
        while p is not None:
            items.append(str(p.data))
            p = p.next
        print("List: " + " -> ".join(items) + " -> None")

    def insert_front(self, x):
        self.head = Node(x, self.head)     # new node points to the old first node
        self.count += 1

    def insert_at(self, i, x):             # positions start at 1
        if i < 1 or i > self.count + 1:
            return False
        if i == 1:
            self.insert_front(x)
            return True
        p = self.head
        for _ in range(i - 2):             # p = node at position i-1
            p = p.next
        p.next = Node(x, p.next)
        self.count += 1
        return True

    def remove_front(self):
        if self.head is None:
            return None
        x = self.head.data
        self.head = self.head.next
        self.count -= 1
        return x

    def remove_at(self, i):
        if i < 1 or i > self.count:
            return None
        if i == 1:
            return self.remove_front()
        p = self.head
        for _ in range(i - 2):             # p = node at position i-1
            p = p.next
        x = p.next.data
        p.next = p.next.next               # bypass the node
        self.count -= 1
        return x

    def search(self, x):                   # returns the node (a reference) or None
        p = self.head
        while p is not None:
            if p.data == x:
                return p
            p = p.next
        return None

def main():
    lst = SinglyLinkedList()
    while True:
        print("\n--- Singly Linked List ---")
        print("1. Insert at beginning\n2. Insert at position i\n3. Remove from beginning")
        print("4. Remove from position i\n5. Search\n6. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            lst.insert_front(int(input("Enter element: ")))
            lst.display()
        elif choice == "2":
            i = int(input("Enter position: "))
            x = int(input("Enter element: "))
            if lst.insert_at(i, x):
                lst.display()
            else:
                print("Invalid position")
        elif choice == "3":
            x = lst.remove_front()
            if x is None:
                print("List is empty")
            else:
                print("Removed", x)
                lst.display()
        elif choice == "4":
            x = lst.remove_at(int(input("Enter position: ")))
            if x is None:
                print("Invalid position")
            else:
                print("Removed", x)
                lst.display()
        elif choice == "5":
            x = int(input("Enter element to search: "))
            node = lst.search(x)
            if node:
                print(x, "found at", hex(id(node)))
            else:
                print(x, "not found")
        elif choice == "6":
            lst.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Setup: node and class**

```python
class Node:
    def __init__(self, data, next=None):
        self.data = data
        self.next = next


class SinglyLinkedList:
    def __init__(self):
        self.head = None
        self.count = 0

    def display(self):
        if self.head is None:
            print("List is empty")
            return
        items = []
        p = self.head
        while p is not None:
            items.append(str(p.data))
            p = p.next
        print("List: " + " -> ".join(items) + " -> None")
```

**(i) Insert an element x at the beginning**

```python
    def insert_front(self, x):
        self.head = Node(x, self.head)     # new node points to the old first node
        self.count += 1
```

**(ii) Insert an element x at ith position**

```python
    def insert_at(self, i, x):             # positions start at 1
        if i < 1 or i > self.count + 1:
            return False
        if i == 1:
            self.insert_front(x)
            return True
        p = self.head
        for _ in range(i - 2):             # p = node at position i-1
            p = p.next
        p.next = Node(x, p.next)
        self.count += 1
        return True
```

**(iii) Remove an element from the beginning**

```python
    def remove_front(self):
        if self.head is None:
            return None
        x = self.head.data
        self.head = self.head.next
        self.count -= 1
        return x
```

**(iv) Remove an element from ith position**

```python
    def remove_at(self, i):
        if i < 1 or i > self.count:
            return None
        if i == 1:
            return self.remove_front()
        p = self.head
        for _ in range(i - 2):             # p = node at position i-1
            p = p.next
        x = p.next.data
        p.next = p.next.next               # bypass the node
        self.count -= 1
        return x
```

**(v) Search for an element x and return its pointer**

```python
    def search(self, x):                   # returns the node (a reference) or None
        p = self.head
        while p is not None:
            if p.data == x:
                return p
            p = p.next
        return None
```

**Main program (menu)**

```python
def main():
    lst = SinglyLinkedList()
    while True:
        print("\n--- Singly Linked List ---")
        print("1. Insert at beginning\n2. Insert at position i\n3. Remove from beginning")
        print("4. Remove from position i\n5. Search\n6. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            lst.insert_front(int(input("Enter element: ")))
            lst.display()
        elif choice == "2":
            i = int(input("Enter position: "))
            x = int(input("Enter element: "))
            if lst.insert_at(i, x):
                lst.display()
            else:
                print("Invalid position")
        elif choice == "3":
            x = lst.remove_front()
            if x is None:
                print("List is empty")
            else:
                print("Removed", x)
                lst.display()
        elif choice == "4":
            x = lst.remove_at(int(input("Enter position: ")))
            if x is None:
                print("Invalid position")
            else:
                print("Removed", x)
                lst.display()
        elif choice == "5":
            x = int(input("Enter element to search: "))
            node = lst.search(x)
            if node:
                print(x, "found at", hex(id(node)))
            else:
                print(x, "not found")
        elif choice == "6":
            lst.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)

---

## Question 2

**Write a program to implement doubly linked list as an ADT that supports the following operations:**

- (i) Insert an element x at the beginning of the doubly linked list
- (ii) Insert an element x at the end of the doubly linked list
- (iii) Remove an element from the beginning of the doubly linked list
- (iv) Remove an element from the end of the doubly linked list

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```cpp
#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int d = 0) : data(d), prev(NULL), next(NULL) {}
};

// header and trailer are sentinel nodes that hold no data,
// so the ends never need special cases.
class DoublyLinkedList {
    DNode* header;
    DNode* trailer;

    void add(DNode* v, int x) {            // insert x just before node v
        DNode* u = new DNode(x);
        u->prev = v->prev;
        u->next = v;
        v->prev->next = u;
        v->prev = u;
    }
    int remove(DNode* v) {                 // unlink node v and return its value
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
        int t;
        while (removeFront(t)) {}
        delete header;
        delete trailer;
    }
    bool empty() const { return header->next == trailer; }

    void insertFront(int x);               // (i)
    void insertBack(int x);                // (ii)
    bool removeFront(int& removed);        // (iii)
    bool removeBack(int& removed);         // (iv)
    void display() const;
};

void DoublyLinkedList::display() const {
    if (empty()) { cout << "List is empty\n"; return; }
    cout << "Forward : NULL <-> ";
    for (DNode* p = header->next; p != trailer; p = p->next) cout << p->data << " <-> ";
    cout << "NULL\nBackward: NULL <-> ";
    for (DNode* p = trailer->prev; p != header; p = p->prev) cout << p->data << " <-> ";
    cout << "NULL\n";
}

void DoublyLinkedList::insertFront(int x) {
    add(header->next, x);                  // just after the header
}

void DoublyLinkedList::insertBack(int x) {
    add(trailer, x);                       // just before the trailer
}

bool DoublyLinkedList::removeFront(int& removed) {
    if (empty()) return false;
    removed = remove(header->next);
    return true;
}

bool DoublyLinkedList::removeBack(int& removed) {
    if (empty()) return false;
    removed = remove(trailer->prev);
    return true;
}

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
            list.insertFront(x); list.display();
            break;
        case 2:
            cout << "Enter element: "; cin >> x;
            list.insertBack(x); list.display();
            break;
        case 3:
            if (list.removeFront(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 4:
            if (list.removeBack(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 5: list.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Setup: header files, node structure and class**

```cpp
#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int d = 0) : data(d), prev(NULL), next(NULL) {}
};

// header and trailer are sentinel nodes that hold no data,
// so the ends never need special cases.
class DoublyLinkedList {
    DNode* header;
    DNode* trailer;

    void add(DNode* v, int x) {            // insert x just before node v
        DNode* u = new DNode(x);
        u->prev = v->prev;
        u->next = v;
        v->prev->next = u;
        v->prev = u;
    }
    int remove(DNode* v) {                 // unlink node v and return its value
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
        int t;
        while (removeFront(t)) {}
        delete header;
        delete trailer;
    }
    bool empty() const { return header->next == trailer; }

    void insertFront(int x);               // (i)
    void insertBack(int x);                // (ii)
    bool removeFront(int& removed);        // (iii)
    bool removeBack(int& removed);         // (iv)
    void display() const;
};

void DoublyLinkedList::display() const {
    if (empty()) { cout << "List is empty\n"; return; }
    cout << "Forward : NULL <-> ";
    for (DNode* p = header->next; p != trailer; p = p->next) cout << p->data << " <-> ";
    cout << "NULL\nBackward: NULL <-> ";
    for (DNode* p = trailer->prev; p != header; p = p->prev) cout << p->data << " <-> ";
    cout << "NULL\n";
}
```

**(i) Insert an element x at the beginning**

```cpp
void DoublyLinkedList::insertFront(int x) {
    add(header->next, x);                  // just after the header
}
```

**(ii) Insert an element x at the end**

```cpp
void DoublyLinkedList::insertBack(int x) {
    add(trailer, x);                       // just before the trailer
}
```

**(iii) Remove an element from the beginning**

```cpp
bool DoublyLinkedList::removeFront(int& removed) {
    if (empty()) return false;
    removed = remove(header->next);
    return true;
}
```

**(iv) Remove an element from the end**

```cpp
bool DoublyLinkedList::removeBack(int& removed) {
    if (empty()) return false;
    removed = remove(trailer->prev);
    return true;
}
```

**Main program (menu)**

```cpp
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
            list.insertFront(x); list.display();
            break;
        case 2:
            cout << "Enter element: "; cin >> x;
            list.insertBack(x); list.display();
            break;
        case 3:
            if (list.removeFront(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 4:
            if (list.removeBack(x)) { cout << "Removed " << x << "\n"; list.display(); }
            else cout << "List is empty\n";
            break;
        case 5: list.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class DNode:
    def __init__(self, data=None):
        self.data = data
        self.prev = None
        self.next = None


class DoublyLinkedList:
    def __init__(self):
        # header and trailer are sentinel nodes that hold no data
        self.header = DNode()
        self.trailer = DNode()
        self.header.next = self.trailer
        self.trailer.prev = self.header

    def is_empty(self):
        return self.header.next is self.trailer

    def _add(self, v, x):                  # insert x just before node v
        u = DNode(x)
        u.prev = v.prev
        u.next = v
        v.prev.next = u
        v.prev = u

    def _remove(self, v):                  # unlink node v and return its value
        v.prev.next = v.next
        v.next.prev = v.prev
        return v.data

    def display(self):
        if self.is_empty():
            print("List is empty")
            return
        fwd, back = [], []
        p = self.header.next
        while p is not self.trailer:
            fwd.append(str(p.data))
            p = p.next
        p = self.trailer.prev
        while p is not self.header:
            back.append(str(p.data))
            p = p.prev
        print("Forward : None <-> " + " <-> ".join(fwd) + " <-> None")
        print("Backward: None <-> " + " <-> ".join(back) + " <-> None")

    def insert_front(self, x):
        self._add(self.header.next, x)     # just after the header

    def insert_back(self, x):
        self._add(self.trailer, x)         # just before the trailer

    def remove_front(self):
        if self.is_empty():
            return None
        return self._remove(self.header.next)

    def remove_back(self):
        if self.is_empty():
            return None
        return self._remove(self.trailer.prev)

def main():
    lst = DoublyLinkedList()
    while True:
        print("\n--- Doubly Linked List ---")
        print("1. Insert at beginning\n2. Insert at end\n3. Remove from beginning")
        print("4. Remove from end\n5. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            lst.insert_front(int(input("Enter element: ")))
            lst.display()
        elif choice == "2":
            lst.insert_back(int(input("Enter element: ")))
            lst.display()
        elif choice in ("3", "4"):
            x = lst.remove_front() if choice == "3" else lst.remove_back()
            if x is None:
                print("List is empty")
            else:
                print("Removed", x)
                lst.display()
        elif choice == "5":
            lst.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Setup: node and class**

```python
class DNode:
    def __init__(self, data=None):
        self.data = data
        self.prev = None
        self.next = None


class DoublyLinkedList:
    def __init__(self):
        # header and trailer are sentinel nodes that hold no data
        self.header = DNode()
        self.trailer = DNode()
        self.header.next = self.trailer
        self.trailer.prev = self.header

    def is_empty(self):
        return self.header.next is self.trailer

    def _add(self, v, x):                  # insert x just before node v
        u = DNode(x)
        u.prev = v.prev
        u.next = v
        v.prev.next = u
        v.prev = u

    def _remove(self, v):                  # unlink node v and return its value
        v.prev.next = v.next
        v.next.prev = v.prev
        return v.data

    def display(self):
        if self.is_empty():
            print("List is empty")
            return
        fwd, back = [], []
        p = self.header.next
        while p is not self.trailer:
            fwd.append(str(p.data))
            p = p.next
        p = self.trailer.prev
        while p is not self.header:
            back.append(str(p.data))
            p = p.prev
        print("Forward : None <-> " + " <-> ".join(fwd) + " <-> None")
        print("Backward: None <-> " + " <-> ".join(back) + " <-> None")
```

**(i) Insert an element x at the beginning**

```python
    def insert_front(self, x):
        self._add(self.header.next, x)     # just after the header
```

**(ii) Insert an element x at the end**

```python
    def insert_back(self, x):
        self._add(self.trailer, x)         # just before the trailer
```

**(iii) Remove an element from the beginning**

```python
    def remove_front(self):
        if self.is_empty():
            return None
        return self._remove(self.header.next)
```

**(iv) Remove an element from the end**

```python
    def remove_back(self):
        if self.is_empty():
            return None
        return self._remove(self.trailer.prev)
```

**Main program (menu)**

```python
def main():
    lst = DoublyLinkedList()
    while True:
        print("\n--- Doubly Linked List ---")
        print("1. Insert at beginning\n2. Insert at end\n3. Remove from beginning")
        print("4. Remove from end\n5. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            lst.insert_front(int(input("Enter element: ")))
            lst.display()
        elif choice == "2":
            lst.insert_back(int(input("Enter element: ")))
            lst.display()
        elif choice in ("3", "4"):
            x = lst.remove_front() if choice == "3" else lst.remove_back()
            if x is None:
                print("List is empty")
            else:
                print("Removed", x)
                lst.display()
        elif choice == "5":
            lst.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)

---

## Question 3

**Write a program to implement circular linked list as an ADT which supports the following operations:**

- (i) Insert an element x in the list
- (ii) Remove an element from the list
- (iii) Search for an element x in the list and return its pointer

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```cpp
#include <iostream>
using namespace std;

struct CNode {
    int data;
    CNode* next;
    CNode(int d) : data(d), next(NULL) {}
};

// Only a tail pointer is kept: tail->next is the first node.
class CircularLinkedList {
    CNode* tail;

public:
    CircularLinkedList() : tail(NULL) {}
    ~CircularLinkedList() { while (tail != NULL) remove(tail->data); }

    void insert(int x);                    // (i)
    bool remove(int x);                    // (ii)
    CNode* search(int x) const;            // (iii)
    void display() const;
};

void CircularLinkedList::display() const {
    if (tail == NULL) { cout << "List is empty\n"; return; }
    cout << "List: ";
    CNode* p = tail->next;
    do { cout << p->data << " -> "; p = p->next; } while (p != tail->next);
    cout << "(back to " << tail->next->data << ")\n";
}

// inserts x at the end of the list
void CircularLinkedList::insert(int x) {
    CNode* v = new CNode(x);
    if (tail == NULL) {
        v->next = v;                       // a single node points to itself
    } else {
        v->next = tail->next;              // new node points to the first node
        tail->next = v;
    }
    tail = v;
}

// removes the first occurrence of x
bool CircularLinkedList::remove(int x) {
    if (tail == NULL) return false;
    CNode* prev = tail;
    do {
        CNode* cur = prev->next;
        if (cur->data == x) {
            if (cur == prev) tail = NULL;              // it was the only node
            else {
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

CNode* CircularLinkedList::search(int x) const {
    if (tail == NULL) return NULL;
    CNode* p = tail->next;
    do {
        if (p->data == x) return p;
        p = p->next;
    } while (p != tail->next);             // stop when back at the first node
    return NULL;
}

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
            list.insert(x); list.display();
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
        case 4: list.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Setup: header files, node structure and class**

```cpp
#include <iostream>
using namespace std;

struct CNode {
    int data;
    CNode* next;
    CNode(int d) : data(d), next(NULL) {}
};

// Only a tail pointer is kept: tail->next is the first node.
class CircularLinkedList {
    CNode* tail;

public:
    CircularLinkedList() : tail(NULL) {}
    ~CircularLinkedList() { while (tail != NULL) remove(tail->data); }

    void insert(int x);                    // (i)
    bool remove(int x);                    // (ii)
    CNode* search(int x) const;            // (iii)
    void display() const;
};

void CircularLinkedList::display() const {
    if (tail == NULL) { cout << "List is empty\n"; return; }
    cout << "List: ";
    CNode* p = tail->next;
    do { cout << p->data << " -> "; p = p->next; } while (p != tail->next);
    cout << "(back to " << tail->next->data << ")\n";
}
```

**(i) Insert an element x in the list**

```cpp
// inserts x at the end of the list
void CircularLinkedList::insert(int x) {
    CNode* v = new CNode(x);
    if (tail == NULL) {
        v->next = v;                       // a single node points to itself
    } else {
        v->next = tail->next;              // new node points to the first node
        tail->next = v;
    }
    tail = v;
}
```

**(ii) Remove an element from the list**

```cpp
// removes the first occurrence of x
bool CircularLinkedList::remove(int x) {
    if (tail == NULL) return false;
    CNode* prev = tail;
    do {
        CNode* cur = prev->next;
        if (cur->data == x) {
            if (cur == prev) tail = NULL;              // it was the only node
            else {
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
```

**(iii) Search for an element x and return its pointer**

```cpp
CNode* CircularLinkedList::search(int x) const {
    if (tail == NULL) return NULL;
    CNode* p = tail->next;
    do {
        if (p->data == x) return p;
        p = p->next;
    } while (p != tail->next);             // stop when back at the first node
    return NULL;
}
```

**Main program (menu)**

```cpp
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
            list.insert(x); list.display();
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
        case 4: list.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class CNode:
    def __init__(self, data):
        self.data = data
        self.next = None


class CircularLinkedList:
    def __init__(self):
        self.tail = None                   # tail.next is the first node

    def display(self):
        if self.tail is None:
            print("List is empty")
            return
        items = []
        p = self.tail.next
        while True:
            items.append(str(p.data))
            p = p.next
            if p is self.tail.next:
                break
        print("List: " + " -> ".join(items) + " -> (back to " + items[0] + ")")

    def insert(self, x):                   # inserts x at the end
        v = CNode(x)
        if self.tail is None:
            v.next = v                     # a single node points to itself
        else:
            v.next = self.tail.next        # new node points to the first node
            self.tail.next = v
        self.tail = v

    def remove(self, x):                   # removes the first occurrence of x
        if self.tail is None:
            return False
        prev = self.tail
        while True:
            cur = prev.next
            if cur.data == x:
                if cur is prev:            # it was the only node
                    self.tail = None
                else:
                    prev.next = cur.next
                    if cur is self.tail:
                        self.tail = prev
                return True
            prev = cur
            if prev is self.tail:
                return False

    def search(self, x):                   # returns the node (a reference) or None
        if self.tail is None:
            return None
        p = self.tail.next
        while True:
            if p.data == x:
                return p
            p = p.next
            if p is self.tail.next:        # back at the first node
                return None

def main():
    lst = CircularLinkedList()
    while True:
        print("\n--- Circular Linked List ---")
        print("1. Insert\n2. Remove\n3. Search\n4. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            lst.insert(int(input("Enter element: ")))
            lst.display()
        elif choice == "2":
            x = int(input("Enter element to remove: "))
            if lst.remove(x):
                print("Removed", x)
                lst.display()
            else:
                print(x, "not found")
        elif choice == "3":
            x = int(input("Enter element to search: "))
            node = lst.search(x)
            if node:
                print(x, "found at", hex(id(node)))
            else:
                print(x, "not found")
        elif choice == "4":
            lst.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Setup: node and class**

```python
class CNode:
    def __init__(self, data):
        self.data = data
        self.next = None


class CircularLinkedList:
    def __init__(self):
        self.tail = None                   # tail.next is the first node

    def display(self):
        if self.tail is None:
            print("List is empty")
            return
        items = []
        p = self.tail.next
        while True:
            items.append(str(p.data))
            p = p.next
            if p is self.tail.next:
                break
        print("List: " + " -> ".join(items) + " -> (back to " + items[0] + ")")
```

**(i) Insert an element x in the list**

```python
    def insert(self, x):                   # inserts x at the end
        v = CNode(x)
        if self.tail is None:
            v.next = v                     # a single node points to itself
        else:
            v.next = self.tail.next        # new node points to the first node
            self.tail.next = v
        self.tail = v
```

**(ii) Remove an element from the list**

```python
    def remove(self, x):                   # removes the first occurrence of x
        if self.tail is None:
            return False
        prev = self.tail
        while True:
            cur = prev.next
            if cur.data == x:
                if cur is prev:            # it was the only node
                    self.tail = None
                else:
                    prev.next = cur.next
                    if cur is self.tail:
                        self.tail = prev
                return True
            prev = cur
            if prev is self.tail:
                return False
```

**(iii) Search for an element x and return its pointer**

```python
    def search(self, x):                   # returns the node (a reference) or None
        if self.tail is None:
            return None
        p = self.tail.next
        while True:
            if p.data == x:
                return p
            p = p.next
            if p is self.tail.next:        # back at the first node
                return None
```

**Main program (menu)**

```python
def main():
    lst = CircularLinkedList()
    while True:
        print("\n--- Circular Linked List ---")
        print("1. Insert\n2. Remove\n3. Search\n4. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            lst.insert(int(input("Enter element: ")))
            lst.display()
        elif choice == "2":
            x = int(input("Enter element to remove: "))
            if lst.remove(x):
                print("Removed", x)
                lst.display()
            else:
                print(x, "not found")
        elif choice == "3":
            x = int(input("Enter element to search: "))
            node = lst.search(x)
            if node:
                print(x, "found at", hex(id(node)))
            else:
                print(x, "not found")
        elif choice == "4":
            lst.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)

---

## Question 4

**Implement Stack as an ADT and use it to evaluate a prefix/postfix expression.**

Type expressions with spaces between tokens, e.g. postfix `6 2 3 + - 3 8 2 / + *` (result 7) or prefix `- * 2 3 / 8 4` (result 4).

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```cpp
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

template <typename T>
class Stack {                              // top of the stack = head of a linked list
    struct Node { T data; Node* next; };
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
        if (empty()) throw string("Invalid expression");     // stack underflow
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
    double r = 1;                          // "^" : integer power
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

// scan left to right; the first value popped is the RIGHT operand
double evaluatePostfix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (size_t i = 0; i < tokens.size(); i++) {
        if (isOperator(tokens[i])) {
            double b = st.pop();
            double a = st.pop();
            st.push(apply(a, b, tokens[i]));
        } else {
            st.push(atof(tokens[i].c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}

// scan right to left; the first value popped is the LEFT operand
double evaluatePrefix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (int i = (int)tokens.size() - 1; i >= 0; i--) {
        if (isOperator(tokens[i])) {
            double a = st.pop();
            double b = st.pop();
            st.push(apply(a, b, tokens[i]));
        } else {
            st.push(atof(tokens[i].c_str()));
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
                cout << "Error: " << e << "\n";
            }
        } else if (choice != 0) {
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Stack ADT (linked list) and helper functions**

```cpp
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

template <typename T>
class Stack {                              // top of the stack = head of a linked list
    struct Node { T data; Node* next; };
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
        if (empty()) throw string("Invalid expression");     // stack underflow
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
    double r = 1;                          // "^" : integer power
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
```

**Evaluate a postfix expression**

```cpp
// scan left to right; the first value popped is the RIGHT operand
double evaluatePostfix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (size_t i = 0; i < tokens.size(); i++) {
        if (isOperator(tokens[i])) {
            double b = st.pop();
            double a = st.pop();
            st.push(apply(a, b, tokens[i]));
        } else {
            st.push(atof(tokens[i].c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}
```

**Evaluate a prefix expression**

```cpp
// scan right to left; the first value popped is the LEFT operand
double evaluatePrefix(const string& expr) {
    Stack<double> st;
    vector<string> tokens = tokenize(expr);
    for (int i = (int)tokens.size() - 1; i >= 0; i--) {
        if (isOperator(tokens[i])) {
            double a = st.pop();
            double b = st.pop();
            st.push(apply(a, b, tokens[i]));
        } else {
            st.push(atof(tokens[i].c_str()));
        }
    }
    double result = st.pop();
    if (!st.empty()) throw string("Invalid expression");
    return result;
}
```

**Main program (menu)**

```cpp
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
                cout << "Error: " << e << "\n";
            }
        } else if (choice != 0) {
            cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class Stack:                               # top of the stack = head of a linked list
    class _Node:
        def __init__(self, data, next):
            self.data = data
            self.next = next

    def __init__(self):
        self._top = None
        self._count = 0

    def is_empty(self):
        return self._top is None

    def size(self):
        return self._count

    def push(self, x):
        self._top = Stack._Node(x, self._top)
        self._count += 1

    def pop(self):
        if self.is_empty():
            raise ValueError("Invalid expression")       # stack underflow
        x = self._top.data
        self._top = self._top.next
        self._count -= 1
        return x

    def top(self):
        if self.is_empty():
            raise ValueError("Stack is empty")
        return self._top.data


OPERATORS = {"+", "-", "*", "/", "^"}


def apply(a, b, op):
    if op == "+":
        return a + b
    if op == "-":
        return a - b
    if op == "*":
        return a * b
    if op == "/":
        if b == 0:
            raise ValueError("Division by zero")
        return a / b
    return a ** b                          # "^"

def evaluate_postfix(expr):
    # scan left to right; the first value popped is the RIGHT operand
    st = Stack()
    for t in expr.split():
        if t in OPERATORS:
            b = st.pop()
            a = st.pop()
            st.push(apply(a, b, t))
        else:
            st.push(float(t))
    result = st.pop()
    if not st.is_empty():
        raise ValueError("Invalid expression")
    return result

def evaluate_prefix(expr):
    # scan right to left; the first value popped is the LEFT operand
    st = Stack()
    for t in reversed(expr.split()):
        if t in OPERATORS:
            a = st.pop()
            b = st.pop()
            st.push(apply(a, b, t))
        else:
            st.push(float(t))
    result = st.pop()
    if not st.is_empty():
        raise ValueError("Invalid expression")
    return result

def main():
    while True:
        print("\n--- Stack: Expression Evaluation ---")
        print("1. Evaluate postfix expression\n2. Evaluate prefix expression\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice in ("1", "2"):
            expr = input("Enter expression (tokens separated by spaces): ")
            try:
                r = evaluate_postfix(expr) if choice == "1" else evaluate_prefix(expr)
                print(f"Result = {r:g}")
            except ValueError as e:
                print("Error:", e)
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Stack ADT (linked list) and helper functions**

```python
class Stack:                               # top of the stack = head of a linked list
    class _Node:
        def __init__(self, data, next):
            self.data = data
            self.next = next

    def __init__(self):
        self._top = None
        self._count = 0

    def is_empty(self):
        return self._top is None

    def size(self):
        return self._count

    def push(self, x):
        self._top = Stack._Node(x, self._top)
        self._count += 1

    def pop(self):
        if self.is_empty():
            raise ValueError("Invalid expression")       # stack underflow
        x = self._top.data
        self._top = self._top.next
        self._count -= 1
        return x

    def top(self):
        if self.is_empty():
            raise ValueError("Stack is empty")
        return self._top.data


OPERATORS = {"+", "-", "*", "/", "^"}


def apply(a, b, op):
    if op == "+":
        return a + b
    if op == "-":
        return a - b
    if op == "*":
        return a * b
    if op == "/":
        if b == 0:
            raise ValueError("Division by zero")
        return a / b
    return a ** b                          # "^"
```

**Evaluate a postfix expression**

```python
def evaluate_postfix(expr):
    # scan left to right; the first value popped is the RIGHT operand
    st = Stack()
    for t in expr.split():
        if t in OPERATORS:
            b = st.pop()
            a = st.pop()
            st.push(apply(a, b, t))
        else:
            st.push(float(t))
    result = st.pop()
    if not st.is_empty():
        raise ValueError("Invalid expression")
    return result
```

**Evaluate a prefix expression**

```python
def evaluate_prefix(expr):
    # scan right to left; the first value popped is the LEFT operand
    st = Stack()
    for t in reversed(expr.split()):
        if t in OPERATORS:
            a = st.pop()
            b = st.pop()
            st.push(apply(a, b, t))
        else:
            st.push(float(t))
    result = st.pop()
    if not st.is_empty():
        raise ValueError("Invalid expression")
    return result
```

**Main program (menu)**

```python
def main():
    while True:
        print("\n--- Stack: Expression Evaluation ---")
        print("1. Evaluate postfix expression\n2. Evaluate prefix expression\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice in ("1", "2"):
            expr = input("Enter expression (tokens separated by spaces): ")
            try:
                r = evaluate_postfix(expr) if choice == "1" else evaluate_prefix(expr)
                print(f"Result = {r:g}")
            except ValueError as e:
                print("Error:", e)
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)

---

## Question 5

**Implement Queue as an ADT.**

The queue is stored in a circular array of capacity 5, so freed slots at the front are reused.

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```cpp
#include <iostream>
using namespace std;

class Queue {
    static const int CAPACITY = 5;
    int Q[CAPACITY];
    int f;                                 // index of the front element
    int n;                                 // number of elements

public:
    Queue() : f(0), n(0) {}
    bool empty() const { return n == 0; }
    bool full() const { return n == CAPACITY; }
    int size() const { return n; }

    bool enqueue(int x);
    bool dequeue(int& removed);
    bool front(int& x) const;
    void display() const;
};

bool Queue::enqueue(int x) {
    if (full()) return false;              // overflow
    Q[(f + n) % CAPACITY] = x;             // rear slot, wrapping round
    n++;
    return true;
}

bool Queue::dequeue(int& removed) {
    if (empty()) return false;             // underflow
    removed = Q[f];
    f = (f + 1) % CAPACITY;                // front moves forward, wrapping round
    n--;
    return true;
}

bool Queue::front(int& x) const {
    if (empty()) return false;
    x = Q[f];
    return true;
}

void Queue::display() const {
    if (empty()) { cout << "Queue is empty\n"; return; }
    cout << "Front -> ";
    for (int k = 0; k < n; k++) cout << Q[(f + k) % CAPACITY] << " ";
    cout << "<- Rear   (front index = " << f << ", rear index = "
         << (f + n - 1) % CAPACITY << ", size = " << n << ")\n";
}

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
            if (q.enqueue(x)) q.display(); else cout << "Queue overflow: queue is full\n";
            break;
        case 2:
            if (q.dequeue(x)) { cout << "Dequeued " << x << "\n"; q.display(); }
            else cout << "Queue underflow: queue is empty\n";
            break;
        case 3:
            if (q.front(x)) cout << "Front element: " << x << "\n"; else cout << "Queue is empty\n";
            break;
        case 4: cout << "Size: " << q.size() << "\n"; break;
        case 5: q.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Setup: header files and class**

```cpp
#include <iostream>
using namespace std;

class Queue {
    static const int CAPACITY = 5;
    int Q[CAPACITY];
    int f;                                 // index of the front element
    int n;                                 // number of elements

public:
    Queue() : f(0), n(0) {}
    bool empty() const { return n == 0; }
    bool full() const { return n == CAPACITY; }
    int size() const { return n; }

    bool enqueue(int x);
    bool dequeue(int& removed);
    bool front(int& x) const;
    void display() const;
};
```

**Enqueue (insert at the rear)**

```cpp
bool Queue::enqueue(int x) {
    if (full()) return false;              // overflow
    Q[(f + n) % CAPACITY] = x;             // rear slot, wrapping round
    n++;
    return true;
}
```

**Dequeue (remove from the front)**

```cpp
bool Queue::dequeue(int& removed) {
    if (empty()) return false;             // underflow
    removed = Q[f];
    f = (f + 1) % CAPACITY;                // front moves forward, wrapping round
    n--;
    return true;
}
```

**Front and display**

```cpp
bool Queue::front(int& x) const {
    if (empty()) return false;
    x = Q[f];
    return true;
}

void Queue::display() const {
    if (empty()) { cout << "Queue is empty\n"; return; }
    cout << "Front -> ";
    for (int k = 0; k < n; k++) cout << Q[(f + k) % CAPACITY] << " ";
    cout << "<- Rear   (front index = " << f << ", rear index = "
         << (f + n - 1) % CAPACITY << ", size = " << n << ")\n";
}
```

**Main program (menu)**

```cpp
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
            if (q.enqueue(x)) q.display(); else cout << "Queue overflow: queue is full\n";
            break;
        case 2:
            if (q.dequeue(x)) { cout << "Dequeued " << x << "\n"; q.display(); }
            else cout << "Queue underflow: queue is empty\n";
            break;
        case 3:
            if (q.front(x)) cout << "Front element: " << x << "\n"; else cout << "Queue is empty\n";
            break;
        case 4: cout << "Size: " << q.size() << "\n"; break;
        case 5: q.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class Queue:
    CAPACITY = 5

    def __init__(self):
        self.Q = [None] * Queue.CAPACITY
        self.f = 0                         # index of the front element
        self.n = 0                         # number of elements

    def is_empty(self):
        return self.n == 0

    def is_full(self):
        return self.n == Queue.CAPACITY

    def size(self):
        return self.n

    def enqueue(self, x):
        if self.is_full():
            return False                   # overflow
        self.Q[(self.f + self.n) % Queue.CAPACITY] = x     # rear slot, wrapping round
        self.n += 1
        return True

    def dequeue(self):
        if self.is_empty():
            return None                    # underflow
        x = self.Q[self.f]
        self.Q[self.f] = None
        self.f = (self.f + 1) % Queue.CAPACITY             # front moves forward
        self.n -= 1
        return x

    def front(self):
        return None if self.is_empty() else self.Q[self.f]

    def display(self):
        if self.is_empty():
            print("Queue is empty")
            return
        items = [str(self.Q[(self.f + k) % Queue.CAPACITY]) for k in range(self.n)]
        rear = (self.f + self.n - 1) % Queue.CAPACITY
        print("Front -> " + " ".join(items) + " <- Rear   "
              f"(front index = {self.f}, rear index = {rear}, size = {self.n})")

def main():
    q = Queue()
    while True:
        print("\n--- Queue (circular array, capacity 5) ---")
        print("1. Enqueue\n2. Dequeue\n3. Front\n4. Size\n5. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            if q.enqueue(int(input("Enter element: "))):
                q.display()
            else:
                print("Queue overflow: queue is full")
        elif choice == "2":
            x = q.dequeue()
            if x is None:
                print("Queue underflow: queue is empty")
            else:
                print("Dequeued", x)
                q.display()
        elif choice == "3":
            x = q.front()
            print("Queue is empty" if x is None else f"Front element: {x}")
        elif choice == "4":
            print("Size:", q.size())
        elif choice == "5":
            q.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Setup: class**

```python
class Queue:
    CAPACITY = 5

    def __init__(self):
        self.Q = [None] * Queue.CAPACITY
        self.f = 0                         # index of the front element
        self.n = 0                         # number of elements

    def is_empty(self):
        return self.n == 0

    def is_full(self):
        return self.n == Queue.CAPACITY

    def size(self):
        return self.n
```

**Enqueue (insert at the rear)**

```python
    def enqueue(self, x):
        if self.is_full():
            return False                   # overflow
        self.Q[(self.f + self.n) % Queue.CAPACITY] = x     # rear slot, wrapping round
        self.n += 1
        return True
```

**Dequeue (remove from the front)**

```python
    def dequeue(self):
        if self.is_empty():
            return None                    # underflow
        x = self.Q[self.f]
        self.Q[self.f] = None
        self.f = (self.f + 1) % Queue.CAPACITY             # front moves forward
        self.n -= 1
        return x
```

**Front and display**

```python
    def front(self):
        return None if self.is_empty() else self.Q[self.f]

    def display(self):
        if self.is_empty():
            print("Queue is empty")
            return
        items = [str(self.Q[(self.f + k) % Queue.CAPACITY]) for k in range(self.n)]
        rear = (self.f + self.n - 1) % Queue.CAPACITY
        print("Front -> " + " ".join(items) + " <- Rear   "
              f"(front index = {self.f}, rear index = {rear}, size = {self.n})")
```

**Main program (menu)**

```python
def main():
    q = Queue()
    while True:
        print("\n--- Queue (circular array, capacity 5) ---")
        print("1. Enqueue\n2. Dequeue\n3. Front\n4. Size\n5. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            if q.enqueue(int(input("Enter element: "))):
                q.display()
            else:
                print("Queue overflow: queue is full")
        elif choice == "2":
            x = q.dequeue()
            if x is None:
                print("Queue underflow: queue is empty")
            else:
                print("Dequeued", x)
                q.display()
        elif choice == "3":
            x = q.front()
            print("Queue is empty" if x is None else f"Front element: {x}")
        elif choice == "4":
            print("Size:", q.size())
        elif choice == "5":
            q.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)

---

## Question 6

**Write a program to implement Binary Search Tree as an ADT which supports the following operations:**

- (i) Insert an element x
- (ii) Delete an element x
- (iii) Search for an element x in the BST
- (iv) Display the elements of the BST in preorder, inorder, and postorder traversal

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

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

    Node* insert(Node* v, int x, bool& added);
    Node* remove(Node* v, int x, bool& removed);
    void preorder(Node* v) const;
    void inorder(Node* v) const;
    void postorder(Node* v) const;
    void destroy(Node* v) {
        if (v == NULL) return;
        destroy(v->left); destroy(v->right); delete v;
    }

public:
    BST() : root(NULL) {}
    ~BST() { destroy(root); }

    bool insert(int x);                    // (i)
    bool remove(int x);                    // (ii)
    Node* search(int x) const;             // (iii)
    void display() const;                  // (iv)
};

Node* BST::insert(Node* v, int x, bool& added) {
    if (v == NULL) { added = true; return new Node(x); }
    if (x < v->key) v->left = insert(v->left, x, added);
    else if (x > v->key) v->right = insert(v->right, x, added);
    return v;                              // equal key: duplicate, not inserted
}

bool BST::insert(int x) {
    bool added = false;
    root = insert(root, x, added);
    return added;
}

// Deletion by copying: a node with two children takes the key of its
// inorder successor (smallest key in its right subtree).
Node* BST::remove(Node* v, int x, bool& removed) {
    if (v == NULL) return NULL;
    if (x < v->key) v->left = remove(v->left, x, removed);
    else if (x > v->key) v->right = remove(v->right, x, removed);
    else {
        removed = true;
        if (v->left == NULL)  { Node* r = v->right; delete v; return r; }  // leaf or one child
        if (v->right == NULL) { Node* l = v->left;  delete v; return l; }  // one child
        Node* s = v->right;                                                // two children
        while (s->left != NULL) s = s->left;
        v->key = s->key;
        v->right = remove(v->right, s->key, removed);
    }
    return v;
}

bool BST::remove(int x) {
    bool removed = false;
    root = remove(root, x, removed);
    return removed;
}

Node* BST::search(int x) const {
    Node* v = root;
    while (v != NULL && v->key != x)
        v = (x < v->key) ? v->left : v->right;
    return v;                              // NULL if not found
}

void BST::preorder(Node* v) const {        // Node, Left, Right
    if (v == NULL) return;
    cout << v->key << " ";
    preorder(v->left);
    preorder(v->right);
}
void BST::inorder(Node* v) const {         // Left, Node, Right
    if (v == NULL) return;
    inorder(v->left);
    cout << v->key << " ";
    inorder(v->right);
}
void BST::postorder(Node* v) const {       // Left, Right, Node
    if (v == NULL) return;
    postorder(v->left);
    postorder(v->right);
    cout << v->key << " ";
}

void BST::display() const {
    if (root == NULL) { cout << "Tree is empty\n"; return; }
    cout << "Preorder : "; preorder(root); cout << "\n";
    cout << "Inorder  : "; inorder(root); cout << "\n";
    cout << "Postorder: "; postorder(root); cout << "\n";
}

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
            cout << x << (tree.search(x) ? " found\n" : " not found\n");
            break;
        case 4: tree.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Setup: header files, node structure and class**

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

    Node* insert(Node* v, int x, bool& added);
    Node* remove(Node* v, int x, bool& removed);
    void preorder(Node* v) const;
    void inorder(Node* v) const;
    void postorder(Node* v) const;
    void destroy(Node* v) {
        if (v == NULL) return;
        destroy(v->left); destroy(v->right); delete v;
    }

public:
    BST() : root(NULL) {}
    ~BST() { destroy(root); }

    bool insert(int x);                    // (i)
    bool remove(int x);                    // (ii)
    Node* search(int x) const;             // (iii)
    void display() const;                  // (iv)
};
```

**(i) Insert an element x**

```cpp
Node* BST::insert(Node* v, int x, bool& added) {
    if (v == NULL) { added = true; return new Node(x); }
    if (x < v->key) v->left = insert(v->left, x, added);
    else if (x > v->key) v->right = insert(v->right, x, added);
    return v;                              // equal key: duplicate, not inserted
}

bool BST::insert(int x) {
    bool added = false;
    root = insert(root, x, added);
    return added;
}
```

**(ii) Delete an element x**

```cpp
// Deletion by copying: a node with two children takes the key of its
// inorder successor (smallest key in its right subtree).
Node* BST::remove(Node* v, int x, bool& removed) {
    if (v == NULL) return NULL;
    if (x < v->key) v->left = remove(v->left, x, removed);
    else if (x > v->key) v->right = remove(v->right, x, removed);
    else {
        removed = true;
        if (v->left == NULL)  { Node* r = v->right; delete v; return r; }  // leaf or one child
        if (v->right == NULL) { Node* l = v->left;  delete v; return l; }  // one child
        Node* s = v->right;                                                // two children
        while (s->left != NULL) s = s->left;
        v->key = s->key;
        v->right = remove(v->right, s->key, removed);
    }
    return v;
}

bool BST::remove(int x) {
    bool removed = false;
    root = remove(root, x, removed);
    return removed;
}
```

**(iii) Search for an element x in the BST**

```cpp
Node* BST::search(int x) const {
    Node* v = root;
    while (v != NULL && v->key != x)
        v = (x < v->key) ? v->left : v->right;
    return v;                              // NULL if not found
}
```

**(iv) Display in preorder, inorder and postorder**

```cpp
void BST::preorder(Node* v) const {        // Node, Left, Right
    if (v == NULL) return;
    cout << v->key << " ";
    preorder(v->left);
    preorder(v->right);
}
void BST::inorder(Node* v) const {         // Left, Node, Right
    if (v == NULL) return;
    inorder(v->left);
    cout << v->key << " ";
    inorder(v->right);
}
void BST::postorder(Node* v) const {       // Left, Right, Node
    if (v == NULL) return;
    postorder(v->left);
    postorder(v->right);
    cout << v->key << " ";
}

void BST::display() const {
    if (root == NULL) { cout << "Tree is empty\n"; return; }
    cout << "Preorder : "; preorder(root); cout << "\n";
    cout << "Inorder  : "; inorder(root); cout << "\n";
    cout << "Postorder: "; postorder(root); cout << "\n";
}
```

**Main program (menu)**

```cpp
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
            cout << x << (tree.search(x) ? " found\n" : " not found\n");
            break;
        case 4: tree.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class Node:
    def __init__(self, key):
        self.key = key
        self.left = None
        self.right = None


class BST:
    def __init__(self):
        self.root = None

    def insert(self, x):
        if self.root is None:
            self.root = Node(x)
            return True
        v = self.root
        while True:
            if x == v.key:
                return False               # duplicate, not inserted
            if x < v.key:
                if v.left is None:
                    v.left = Node(x)
                    return True
                v = v.left
            else:
                if v.right is None:
                    v.right = Node(x)
                    return True
                v = v.right

    def delete(self, x):
        self._removed = False
        self.root = self._delete(self.root, x)
        return self._removed

    def _delete(self, v, x):
        # Deletion by copying: a node with two children takes the key of its
        # inorder successor (smallest key in its right subtree).
        if v is None:
            return None
        if x < v.key:
            v.left = self._delete(v.left, x)
        elif x > v.key:
            v.right = self._delete(v.right, x)
        else:
            self._removed = True
            if v.left is None:             # leaf or one child
                return v.right
            if v.right is None:            # one child
                return v.left
            s = v.right                    # two children
            while s.left is not None:
                s = s.left
            v.key = s.key
            v.right = self._delete(v.right, s.key)
        return v

    def search(self, x):
        v = self.root
        while v is not None and v.key != x:
            v = v.left if x < v.key else v.right
        return v                           # None if not found

    def preorder(self, v, out):            # Node, Left, Right
        if v:
            out.append(v.key)
            self.preorder(v.left, out)
            self.preorder(v.right, out)
        return out

    def inorder(self, v, out):             # Left, Node, Right
        if v:
            self.inorder(v.left, out)
            out.append(v.key)
            self.inorder(v.right, out)
        return out

    def postorder(self, v, out):           # Left, Right, Node
        if v:
            self.postorder(v.left, out)
            self.postorder(v.right, out)
            out.append(v.key)
        return out

    def display(self):
        if self.root is None:
            print("Tree is empty")
            return
        print("Preorder :", *self.preorder(self.root, []))
        print("Inorder  :", *self.inorder(self.root, []))
        print("Postorder:", *self.postorder(self.root, []))

def main():
    tree = BST()
    while True:
        print("\n--- Binary Search Tree ---")
        print("1. Insert\n2. Delete\n3. Search\n4. Display traversals\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            x = int(input("Enter element: "))
            print(x, "inserted" if tree.insert(x) else "is already in the tree")
        elif choice == "2":
            x = int(input("Enter element to delete: "))
            if tree.delete(x):
                print(x, "deleted")
                tree.display()
            else:
                print(x, "not found")
        elif choice == "3":
            x = int(input("Enter element to search: "))
            print(x, "found" if tree.search(x) else "not found")
        elif choice == "4":
            tree.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Setup: node and class**

```python
class Node:
    def __init__(self, key):
        self.key = key
        self.left = None
        self.right = None


class BST:
    def __init__(self):
        self.root = None
```

**(i) Insert an element x**

```python
    def insert(self, x):
        if self.root is None:
            self.root = Node(x)
            return True
        v = self.root
        while True:
            if x == v.key:
                return False               # duplicate, not inserted
            if x < v.key:
                if v.left is None:
                    v.left = Node(x)
                    return True
                v = v.left
            else:
                if v.right is None:
                    v.right = Node(x)
                    return True
                v = v.right
```

**(ii) Delete an element x**

```python
    def delete(self, x):
        self._removed = False
        self.root = self._delete(self.root, x)
        return self._removed

    def _delete(self, v, x):
        # Deletion by copying: a node with two children takes the key of its
        # inorder successor (smallest key in its right subtree).
        if v is None:
            return None
        if x < v.key:
            v.left = self._delete(v.left, x)
        elif x > v.key:
            v.right = self._delete(v.right, x)
        else:
            self._removed = True
            if v.left is None:             # leaf or one child
                return v.right
            if v.right is None:            # one child
                return v.left
            s = v.right                    # two children
            while s.left is not None:
                s = s.left
            v.key = s.key
            v.right = self._delete(v.right, s.key)
        return v
```

**(iii) Search for an element x in the BST**

```python
    def search(self, x):
        v = self.root
        while v is not None and v.key != x:
            v = v.left if x < v.key else v.right
        return v                           # None if not found
```

**(iv) Display in preorder, inorder and postorder**

```python
    def preorder(self, v, out):            # Node, Left, Right
        if v:
            out.append(v.key)
            self.preorder(v.left, out)
            self.preorder(v.right, out)
        return out

    def inorder(self, v, out):             # Left, Node, Right
        if v:
            self.inorder(v.left, out)
            out.append(v.key)
            self.inorder(v.right, out)
        return out

    def postorder(self, v, out):           # Left, Right, Node
        if v:
            self.postorder(v.left, out)
            self.postorder(v.right, out)
            out.append(v.key)
        return out

    def display(self):
        if self.root is None:
            print("Tree is empty")
            return
        print("Preorder :", *self.preorder(self.root, []))
        print("Inorder  :", *self.inorder(self.root, []))
        print("Postorder:", *self.postorder(self.root, []))
```

**Main program (menu)**

```python
def main():
    tree = BST()
    while True:
        print("\n--- Binary Search Tree ---")
        print("1. Insert\n2. Delete\n3. Search\n4. Display traversals\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            x = int(input("Enter element: "))
            print(x, "inserted" if tree.insert(x) else "is already in the tree")
        elif choice == "2":
            x = int(input("Enter element to delete: "))
            if tree.delete(x):
                print(x, "deleted")
                tree.display()
            else:
                print(x, "not found")
        elif choice == "3":
            x = int(input("Enter element to search: "))
            print(x, "found" if tree.search(x) else "not found")
        elif choice == "4":
            tree.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)

---

## Question 7

**Write a program to implement insert and search operation in AVL trees.**

### C++ code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```cpp
#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;                            // height of a leaf = 0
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
    static Node* rotateRight(Node* z) {    // z's left child y becomes the root
        Node* y = z->left;
        z->left = y->right;
        y->right = z;
        update(z); update(y);
        return y;
    }
    static Node* rotateLeft(Node* z) {     // z's right child y becomes the root
        Node* y = z->right;
        z->right = y->left;
        y->left = z;
        update(z); update(y);
        return y;
    }
    Node* insert(Node* n, int x, bool& added);
    void inorder(Node* n) const;
    void preorder(Node* n) const;
    void printTree(Node* n, int depth) const;
    void destroy(Node* n) {
        if (n == NULL) return;
        destroy(n->left); destroy(n->right); delete n;
    }

public:
    AVLTree() : root(NULL) {}
    ~AVLTree() { destroy(root); }

    bool insert(int x);
    Node* search(int x) const;
    void display() const;
};

Node* AVLTree::insert(Node* n, int x, bool& added) {
    if (n == NULL) { added = true; return new Node(x); }
    if (x < n->key) n->left = insert(n->left, x, added);
    else if (x > n->key) n->right = insert(n->right, x, added);
    else return n;                         // duplicate, not inserted

    update(n);
    int bf = balanceFactor(n);
    if (bf > 1 && x < n->left->key) {                      // LL case
        cout << "  LL imbalance at " << n->key << ": right rotation\n";
        return rotateRight(n);
    }
    if (bf < -1 && x > n->right->key) {                    // RR case
        cout << "  RR imbalance at " << n->key << ": left rotation\n";
        return rotateLeft(n);
    }
    if (bf > 1) {                                          // LR case
        cout << "  LR imbalance at " << n->key << ": left-right rotation\n";
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1) {                                         // RL case
        cout << "  RL imbalance at " << n->key << ": right-left rotation\n";
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

bool AVLTree::insert(int x) {
    bool added = false;
    root = insert(root, x, added);
    return added;
}

Node* AVLTree::search(int x) const {
    Node* n = root;
    while (n != NULL && n->key != x)
        n = (x < n->key) ? n->left : n->right;
    return n;                              // NULL if not found
}

void AVLTree::inorder(Node* n) const {
    if (n == NULL) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}
void AVLTree::preorder(Node* n) const {    // shows each node's balance factor
    if (n == NULL) return;
    cout << n->key << "(bf " << balanceFactor(n) << ") ";
    preorder(n->left);
    preorder(n->right);
}
void AVLTree::printTree(Node* n, int depth) const {   // sideways: root on the left
    if (n == NULL) return;
    printTree(n->right, depth + 1);
    for (int i = 0; i < depth; i++) cout << "      ";
    cout << n->key << "\n";
    printTree(n->left, depth + 1);
}

void AVLTree::display() const {
    if (root == NULL) { cout << "Tree is empty\n"; return; }
    cout << "Inorder : "; inorder(root); cout << "\n";
    cout << "Preorder: "; preorder(root); cout << "\n";
    cout << "Tree (rotated 90 degrees, root on the left):\n";
    printTree(root, 0);
}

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
            cout << x << (tree.search(x) ? " found\n" : " not found\n");
            break;
        case 3: tree.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

</details>

The same program, split into parts:

**Setup: header files, node structure, class and rotations**

```cpp
#include <iostream>
using namespace std;

struct Node {
    int key;
    int height;                            // height of a leaf = 0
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
    static Node* rotateRight(Node* z) {    // z's left child y becomes the root
        Node* y = z->left;
        z->left = y->right;
        y->right = z;
        update(z); update(y);
        return y;
    }
    static Node* rotateLeft(Node* z) {     // z's right child y becomes the root
        Node* y = z->right;
        z->right = y->left;
        y->left = z;
        update(z); update(y);
        return y;
    }
    Node* insert(Node* n, int x, bool& added);
    void inorder(Node* n) const;
    void preorder(Node* n) const;
    void printTree(Node* n, int depth) const;
    void destroy(Node* n) {
        if (n == NULL) return;
        destroy(n->left); destroy(n->right); delete n;
    }

public:
    AVLTree() : root(NULL) {}
    ~AVLTree() { destroy(root); }

    bool insert(int x);
    Node* search(int x) const;
    void display() const;
};
```

**Insert (with LL, RR, LR and RL rotations)**

```cpp
Node* AVLTree::insert(Node* n, int x, bool& added) {
    if (n == NULL) { added = true; return new Node(x); }
    if (x < n->key) n->left = insert(n->left, x, added);
    else if (x > n->key) n->right = insert(n->right, x, added);
    else return n;                         // duplicate, not inserted

    update(n);
    int bf = balanceFactor(n);
    if (bf > 1 && x < n->left->key) {                      // LL case
        cout << "  LL imbalance at " << n->key << ": right rotation\n";
        return rotateRight(n);
    }
    if (bf < -1 && x > n->right->key) {                    // RR case
        cout << "  RR imbalance at " << n->key << ": left rotation\n";
        return rotateLeft(n);
    }
    if (bf > 1) {                                          // LR case
        cout << "  LR imbalance at " << n->key << ": left-right rotation\n";
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    if (bf < -1) {                                         // RL case
        cout << "  RL imbalance at " << n->key << ": right-left rotation\n";
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

bool AVLTree::insert(int x) {
    bool added = false;
    root = insert(root, x, added);
    return added;
}
```

**Search**

```cpp
Node* AVLTree::search(int x) const {
    Node* n = root;
    while (n != NULL && n->key != x)
        n = (x < n->key) ? n->left : n->right;
    return n;                              // NULL if not found
}
```

**Display**

```cpp
void AVLTree::inorder(Node* n) const {
    if (n == NULL) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}
void AVLTree::preorder(Node* n) const {    // shows each node's balance factor
    if (n == NULL) return;
    cout << n->key << "(bf " << balanceFactor(n) << ") ";
    preorder(n->left);
    preorder(n->right);
}
void AVLTree::printTree(Node* n, int depth) const {   // sideways: root on the left
    if (n == NULL) return;
    printTree(n->right, depth + 1);
    for (int i = 0; i < depth; i++) cout << "      ";
    cout << n->key << "\n";
    printTree(n->left, depth + 1);
}

void AVLTree::display() const {
    if (root == NULL) { cout << "Tree is empty\n"; return; }
    cout << "Inorder : "; inorder(root); cout << "\n";
    cout << "Preorder: "; preorder(root); cout << "\n";
    cout << "Tree (rotated 90 degrees, root on the left):\n";
    printTree(root, 0);
}
```

**Main program (menu)**

```cpp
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
            cout << x << (tree.search(x) ? " found\n" : " not found\n");
            break;
        case 3: tree.display(); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}
```

### Python code

<details>
<summary><b>Full program (click to open, then copy this one block to run)</b></summary>

```python
class Node:
    def __init__(self, key):
        self.key = key
        self.height = 0                    # height of a leaf = 0
        self.left = None
        self.right = None


def height(n):
    return n.height if n else -1


def balance_factor(n):
    return height(n.left) - height(n.right)


def update(n):
    n.height = 1 + max(height(n.left), height(n.right))


def rotate_right(z):                       # z's left child y becomes the root
    y = z.left
    z.left = y.right
    y.right = z
    update(z)
    update(y)
    return y


def rotate_left(z):                        # z's right child y becomes the root
    y = z.right
    z.right = y.left
    y.left = z
    update(z)
    update(y)
    return y


class AVLTree:
    def __init__(self):
        self.root = None

    def insert(self, x):
        self._added = False
        self.root = self._insert(self.root, x)
        return self._added

    def _insert(self, n, x):
        if n is None:
            self._added = True
            return Node(x)
        if x < n.key:
            n.left = self._insert(n.left, x)
        elif x > n.key:
            n.right = self._insert(n.right, x)
        else:
            return n                       # duplicate, not inserted

        update(n)
        bf = balance_factor(n)
        if bf > 1 and x < n.left.key:                      # LL case
            print(f"  LL imbalance at {n.key}: right rotation")
            return rotate_right(n)
        if bf < -1 and x > n.right.key:                    # RR case
            print(f"  RR imbalance at {n.key}: left rotation")
            return rotate_left(n)
        if bf > 1:                                         # LR case
            print(f"  LR imbalance at {n.key}: left-right rotation")
            n.left = rotate_left(n.left)
            return rotate_right(n)
        if bf < -1:                                        # RL case
            print(f"  RL imbalance at {n.key}: right-left rotation")
            n.right = rotate_right(n.right)
            return rotate_left(n)
        return n

    def search(self, x):
        n = self.root
        while n is not None and n.key != x:
            n = n.left if x < n.key else n.right
        return n                           # None if not found

    def _inorder(self, n, out):
        if n:
            self._inorder(n.left, out)
            out.append(str(n.key))
            self._inorder(n.right, out)
        return out

    def _preorder(self, n, out):           # shows each node's balance factor
        if n:
            out.append(f"{n.key}(bf {balance_factor(n)})")
            self._preorder(n.left, out)
            self._preorder(n.right, out)
        return out

    def _print_tree(self, n, depth):       # sideways: root on the left
        if n:
            self._print_tree(n.right, depth + 1)
            print("      " * depth + str(n.key))
            self._print_tree(n.left, depth + 1)

    def display(self):
        if self.root is None:
            print("Tree is empty")
            return
        print("Inorder :", " ".join(self._inorder(self.root, [])))
        print("Preorder:", " ".join(self._preorder(self.root, [])))
        print("Tree (rotated 90 degrees, root on the left):")
        self._print_tree(self.root, 0)

def main():
    tree = AVLTree()
    while True:
        print("\n--- AVL Tree ---")
        print("1. Insert\n2. Search\n3. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            x = int(input("Enter element: "))
            if tree.insert(x):
                print(x, "inserted")
                tree.display()
            else:
                print(x, "is already in the tree")
        elif choice == "2":
            x = int(input("Enter element to search: "))
            print(x, "found" if tree.search(x) else "not found")
        elif choice == "3":
            tree.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

</details>

The same program, split into parts:

**Setup: node, class and rotations**

```python
class Node:
    def __init__(self, key):
        self.key = key
        self.height = 0                    # height of a leaf = 0
        self.left = None
        self.right = None


def height(n):
    return n.height if n else -1


def balance_factor(n):
    return height(n.left) - height(n.right)


def update(n):
    n.height = 1 + max(height(n.left), height(n.right))


def rotate_right(z):                       # z's left child y becomes the root
    y = z.left
    z.left = y.right
    y.right = z
    update(z)
    update(y)
    return y


def rotate_left(z):                        # z's right child y becomes the root
    y = z.right
    z.right = y.left
    y.left = z
    update(z)
    update(y)
    return y


class AVLTree:
    def __init__(self):
        self.root = None
```

**Insert (with LL, RR, LR and RL rotations)**

```python
    def insert(self, x):
        self._added = False
        self.root = self._insert(self.root, x)
        return self._added

    def _insert(self, n, x):
        if n is None:
            self._added = True
            return Node(x)
        if x < n.key:
            n.left = self._insert(n.left, x)
        elif x > n.key:
            n.right = self._insert(n.right, x)
        else:
            return n                       # duplicate, not inserted

        update(n)
        bf = balance_factor(n)
        if bf > 1 and x < n.left.key:                      # LL case
            print(f"  LL imbalance at {n.key}: right rotation")
            return rotate_right(n)
        if bf < -1 and x > n.right.key:                    # RR case
            print(f"  RR imbalance at {n.key}: left rotation")
            return rotate_left(n)
        if bf > 1:                                         # LR case
            print(f"  LR imbalance at {n.key}: left-right rotation")
            n.left = rotate_left(n.left)
            return rotate_right(n)
        if bf < -1:                                        # RL case
            print(f"  RL imbalance at {n.key}: right-left rotation")
            n.right = rotate_right(n.right)
            return rotate_left(n)
        return n
```

**Search**

```python
    def search(self, x):
        n = self.root
        while n is not None and n.key != x:
            n = n.left if x < n.key else n.right
        return n                           # None if not found
```

**Display**

```python
    def _inorder(self, n, out):
        if n:
            self._inorder(n.left, out)
            out.append(str(n.key))
            self._inorder(n.right, out)
        return out

    def _preorder(self, n, out):           # shows each node's balance factor
        if n:
            out.append(f"{n.key}(bf {balance_factor(n)})")
            self._preorder(n.left, out)
            self._preorder(n.right, out)
        return out

    def _print_tree(self, n, depth):       # sideways: root on the left
        if n:
            self._print_tree(n.right, depth + 1)
            print("      " * depth + str(n.key))
            self._print_tree(n.left, depth + 1)

    def display(self):
        if self.root is None:
            print("Tree is empty")
            return
        print("Inorder :", " ".join(self._inorder(self.root, [])))
        print("Preorder:", " ".join(self._preorder(self.root, [])))
        print("Tree (rotated 90 degrees, root on the left):")
        self._print_tree(self.root, 0)
```

**Main program (menu)**

```python
def main():
    tree = AVLTree()
    while True:
        print("\n--- AVL Tree ---")
        print("1. Insert\n2. Search\n3. Display\n0. Exit")
        choice = input("Enter choice: ").strip()
        if choice == "1":
            x = int(input("Enter element: "))
            if tree.insert(x):
                print(x, "inserted")
                tree.display()
            else:
                print(x, "is already in the tree")
        elif choice == "2":
            x = int(input("Enter element to search: "))
            print(x, "found" if tree.search(x) else "not found")
        elif choice == "3":
            tree.display()
        elif choice == "0":
            break
        else:
            print("Invalid choice")


if __name__ == "__main__":
    main()
```

[Back to index](#index)
