/*
 * Q3. Write a program to implement circular linked list as an ADT which
 *     supports the following operations:
 *     i.   Insert an element x in the list
 *     ii.  Remove an element from the list
 *     iii. Search for an element x in the list and return its pointer
 */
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
