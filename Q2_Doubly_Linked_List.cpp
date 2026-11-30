/*
 * Q2. Write a program to implement doubly linked list as an ADT that supports
 *     the following operations:
 *     i.   Insert an element x at the beginning of the doubly linked list
 *     ii.  Insert an element x at the end of the doubly linked list
 *     iii. Remove an element from the beginning of the doubly linked list
 *     iv.  Remove an element from the end of the doubly linked list
 */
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
