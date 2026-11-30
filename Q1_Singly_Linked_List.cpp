/*
 * Q1. Write a program to implement singly linked list as an ADT that supports
 *     the following operations:
 *     i.   Insert an element x at the beginning of the singly linked list
 *     ii.  Insert an element x at ith position in the singly linked list
 *     iii. Remove an element from the beginning of the singly linked list
 *     iv.  Remove an element from ith position in the singly linked list
 *     v.   Search for an element x in the singly linked list and return its pointer
 */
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
