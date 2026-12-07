// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Antony Bitar
// CruzID: 2075471
//
// Implement every function declared in queue.h: a queue stored in a circular
// buffer (Section 3). You may add your own helper functions, but mark them static.
#include "queue.h"

// ---------------------------------------------------------------------------
// The queue (Section 3)
// ---------------------------------------------------------------------------

void enqueue(Queue& q, int value) {
    int capacity = static_cast<int>(q.data.size());

    if (q.count == capacity) {
        int newCapacity = capacity == 0 ? 8 : capacity * 2;
        std::vector<int> newData(newCapacity);
        
        for (int i = 0; i < q.count; i++) {
            newData[i] = q.data[(q.front + i) % capacity];
        }

        q.data.swap(newData);
        q.front = 0;
        capacity = newCapacity;
       }
    int back = (q.front + q.count) % capacity;
    q.data[back] = value;
    q.count++;
}

int dequeue(Queue& q) {
    int value = q.data[q.front];
    int capacity = static_cast<int>(q.data.size());
    q.front = (q.front + 1) % capacity;
    q.count--;
    return value;
}

bool isEmpty(const Queue& q) {
    
    return q.count == 0;
}

void clearQueue(Queue& q) {
    q.front = 0;
    q.count = 0;
}

