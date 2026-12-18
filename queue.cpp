#pragma once
#include <iostream>

using namespace std;

#define QUEUE_MAX 8

struct Queue {
    int front, rear;
    Or data[QUEUE_MAX];
};

void initQueue(Queue &q) {
    q.front = -1;
    q.rear = -1;
}

bool isQueueEmpty(Queue q) {
    return q.front == -1;
}

bool isQueueFull(Queue q) {
    return q.rear == QUEUE_MAX - 1;
}

void enqueue(Queue &q, Customer customer) {
    if (isQueueFull(q)) {
        cout << "[Queue] Antrian Penuh!";
        return;
    }

    if (q.front == -1) q.front = 0;

    q.rear++;
    q.data[q.rear] = customer;

    cout << "[Queue] " << customer.nama << " masuk ke antrian di indeks " << q.rear << endl;
}

void dequeue(Queue &q) {
    q.front++; // only increment the front not deleing the data. and yes it has leftover
    
    if (q.front > q.rear) {
        q.front = -1;
        q.rear = -1; // Reset queue
    }
}