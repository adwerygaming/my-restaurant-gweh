#pragma once

#include "master_data.cpp"
#include "struct.cpp"

using namespace std;

void initListRiwayat() {
  listRiwayat.head = nullptr;
  listRiwayat.count = 0;
}

bool isRiwayatEmpty() { return listRiwayat.head == nullptr; }

void insertRiwayat(int noAntrean, const string &namaPelanggan,
                   const string &detailPesanan, double totalBayar) {
  HistoryNode *newNode = new HistoryNode{
      noAntrean,
      namaPelanggan,
      detailPesanan,
      totalBayar,
      nullptr
  };

  if (isRiwayatEmpty()) {
    listRiwayat.head = newNode;
  } else {
    HistoryNode *curr = listRiwayat.head;
    while (curr->next != nullptr) {
      curr = curr->next;
    }
    curr->next = newNode;
  }

  listRiwayat.count++;
}

// Overload agar dapur_menu.cpp bisa langsung memasukkan OrderItem
void insertRiwayat(const OrderItem &order) {
  insertRiwayat(order.noAntrean, order.namaPelanggan, order.detailPesanan,
                order.totalBayar);
}

HistoryNode *findRiwayatByAntrean(int noAntrean) {
  HistoryNode *curr = listRiwayat.head;
  while (curr != nullptr) {
    if (curr->noAntrean == noAntrean) {
      return curr;
    }
    curr = curr->next;
  }
  return nullptr;
}

bool deleteRiwayat(int noAntrean) {
  if (isRiwayatEmpty()) {
    return false;
  }

  if (listRiwayat.head->noAntrean == noAntrean) {
    HistoryNode *target = listRiwayat.head;
    listRiwayat.head = listRiwayat.head->next;
    delete target;
    listRiwayat.count--;
    return true;
  }

  HistoryNode *prev = listRiwayat.head;
  HistoryNode *curr = listRiwayat.head->next;
  while (curr != nullptr) {
    if (curr->noAntrean == noAntrean) {
      prev->next = curr->next;
      delete curr;
      listRiwayat.count--;
      return true;
    }
    prev = curr;
    curr = curr->next;
  }

  return false;
}

double getTotalPendapatan() {
  double total = 0.0;
  HistoryNode *curr = listRiwayat.head;
  while (curr != nullptr) {
    total += curr->totalBayar;
    curr = curr->next;
  }
  return total;
}

void clearListRiwayat() {
  while (listRiwayat.head != nullptr) {
    HistoryNode *temp = listRiwayat.head;
    listRiwayat.head = listRiwayat.head->next;
    delete temp;
  }
  listRiwayat.count = 0;
}