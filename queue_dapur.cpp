#pragma once
#include <iostream>

#include "struct.cpp"
#include "master_data.cpp"
#include "models/queue_dapur.cpp"

using namespace std;

QueueDapur &q = queueDapur;

void initQueue() {
    q.front = -1;
    q.rear = -1;
}

bool isQueueEmpty() {
    return q.front == -1;
}

bool isQueueFull() {
    return q.rear == QUEUE_MAX - 1;
}

void enqueue(OrderItem order) {
    if (isQueueFull()) {
        cout << "[Queue] Antrian Penuh!";
        return;
    }

    if (q.front == -1) q.front = 0;

    q.rear++;
    q.data[q.rear] = order;

    cout << "[Queue] Order " << order.noAntrean << " masuk ke antrian di indeks " << q.rear << endl;
}

void dequeue() {
    // only increment the front not deleing the data. and yes it has leftover
    q.front++; 
    
    if (q.front > q.rear) {
        q.front = -1;
        q.rear = -1; // Reset queue
    }
}