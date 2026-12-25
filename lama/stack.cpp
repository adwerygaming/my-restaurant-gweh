#pragma once

#include <iostream>
#include "models/cart.cpp"

using namespace std;

#define STACK_MAX 32

struct Stack {
  int top;
  Cart data[STACK_MAX];
};

void initStack(Stack &s) {
  s.top = -1; 
}

bool isEmpty(Stack &s) { return s.top == -1; }

bool isFull(Stack &s) { return s.top == STACK_MAX - 1; }

void push(Stack &s, Cart nilai) {
  if (isFull(s)) {
    cout << "[Stack] Overflow! Tumpukan Penuh.\n";
  } else {
    s.top++;
    s.data[s.top] = nilai;
    cout << "[Stack] Push: " << nilai.menu.name << " (x" << nilai.qty << ") berhasil.\n";
  }
}

void pop(Stack &s) {
  if (isEmpty(s)) {
    cout << "[Stack] Underflow! Tumpukan Kosong.\n";
  } else {
    cout << "[Stack] Pop: " << s.data[s.top].menu.name << " (x" << s.data[s.top].qty << ") dikeluarkan.\n";
    s.top--;
  }
}
