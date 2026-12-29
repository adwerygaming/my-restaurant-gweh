#pragma once

#include <iostream>
#include "struct.cpp"

using namespace std;

// stack are per customer, reset when customer checkout.
#define STACK_MAX 16

struct StackCart {
  int top;
  CartItem data[STACK_MAX];
};

void initStack(StackCart &s) {
  s.top = -1; 
}

bool isEmpty(StackCart &s) {
    bool res = (s.top == -1);
    return res; 
}

bool isFull(StackCart &s) { 
  return s.top == STACK_MAX - 1;
}

void push(StackCart &s, CartItem nilai) {
  if (isFull(s)) {
    cout << "[Stack] Overflow! Tumpukan Penuh.\n";
  } else {
    s.top++;
    s.data[s.top] = nilai;
    cout << "[Stack] Push: " << nilai.namaMenu << " (x" << nilai.qty << ") berhasil.\n";
  }
}

void pop(StackCart &s) {
  if (isEmpty(s)) {
    cout << "[Stack] Underflow! Tumpukan Kosong.\n";
  } else {
    cout << "[Stack] Pop: " << s.data[s.top].namaMenu << " (x" << s.data[s.top].qty << ") dikeluarkan.\n";
    s.top--;
  }
}

void resetStack(StackCart &s) {
  s.top = -1;

  for (int i = 0; i <= s.top; i++) {
    s.data[i] = CartItem();
  }
  
  cout << "[Stack] Stack direset.\n";
}
