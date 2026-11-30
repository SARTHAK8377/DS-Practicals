/*
 * Q5. Implement Queue as an ADT.
 *
 * Implemented with a circular array: the front index f and the number of
 * elements n are stored, and the rear slot is (f + n) % CAPACITY.
 */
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
