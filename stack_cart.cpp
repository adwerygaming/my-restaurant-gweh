#pragma once

#include <iostream>

#include "struct.cpp"
#include "master_data.cpp"

using namespace std;

StackCart &s = stackCart;

void initStack() {
  s.top = -1; 
}

bool isStackEmpty() {
    bool res = (s.top == -1);
    return res; 
}

bool isStackFull() { 
  return s.top == STACK_MAX - 1;
}

void push(CartItem nilai) {
  if (isStackFull()) {
    cout << "[Stack] Overflow! Tumpukan Penuh.\n";
  } else {
    s.top++;
    s.data[s.top] = nilai;
    cout << "[Stack] Push: " << nilai.namaMenu << " (x" << nilai.qty << ") berhasil.\n";
  }
}

void popStack() {
  if (isStackEmpty()) {
    cout << "[Stack] Underflow! Tumpukan Kosong.\n";
  } else {
    cout << "[Stack] Pop: " << s.data[s.top].namaMenu << " (x" << s.data[s.top].qty << ") dikeluarkan.\n";
    s.top--;
  }
}

void resetStack() {
  s.top = -1;

  for (int i = 0; i <= s.top; i++) {
    s.data[i] = CartItem();
  }
  
  cout << "[Stack] Stack direset.\n";
}
