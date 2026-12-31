#pragma once

#include "../struct.cpp"

// stack are per customer, reset when customer checkout.
#define STACK_MAX 16

struct StackCart {
  int top;
  CartItem data[STACK_MAX];
};