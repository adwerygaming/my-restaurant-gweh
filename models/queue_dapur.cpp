#pragma once

#include "../struct.cpp"

// TODO: what if the queue were full? queue size must be bigger than stack size.
#define QUEUE_MAX 32

struct QueueDapur {
    int front, rear;
    OrderItem data[QUEUE_MAX];
};