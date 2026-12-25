#pragma once
#include <iostream>
#include "struct.cpp"

using namespace std;

#define QUEUE_MAX 16

struct QueueDapur {
    int front, rear;
    OrderItem data[QUEUE_MAX];
};

void initQueue(QueueDapur &q) {
    q.front = -1;
    q.rear = -1;
}

bool isQueueEmpty(QueueDapur q) {
    return q.front == -1;
}

bool isQueueFull(QueueDapur q) {
    return q.rear == QUEUE_MAX - 1;
}

void enqueue(QueueDapur &q, OrderItem order) {
    if (isQueueFull(q)) {
        cout << "[Queue] Antrian Penuh!";
        return;
    }

    if (q.front == -1) q.front = 0;

    q.rear++;
    q.data[q.rear] = order;

    cout << "[Queue] Order " << order.noAntrean << " masuk ke antrian di indeks " << q.rear << endl;
}

void dequeue(QueueDapur &q) {
    q.front++; // only increment the front not deleing the data. and yes it has leftover
    
    if (q.front > q.rear) {
        q.front = -1;
        q.rear = -1; // Reset queue
    }
}