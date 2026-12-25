#pragma once

#include <string>
#include "order_item.cpp"

using namespace std;

struct Order {
    string customer;
    OrderItem* items;
    int itemCount;
    double total;
    Order* next;
};