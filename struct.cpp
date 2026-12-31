#pragma once

#include <string>
using namespace std;

// 1. Node Stack Keranjang Sementara (Modul Kasir)
// Stack
struct CartItem {
    string kodeMenu;
    string namaMenu;
    double hargaSatuan;
    int qty;
    double subtotal;
};

// 2. Node Linked List Master Menu (Modul Admin & Kasir)
// Linked List
struct MenuNode {
    CartItem data;
    MenuNode* next;
};

// 3. Node Queue Antrean Dapur & Linked List Riwayat (Modul Kasir & Dapur)
// Queue
struct OrderItem {
    int noAntrean;
    string namaPelanggan;
    string detailPesanan;
    double totalBayar;
};

// 4. Node Linked List Riwayat (Modul Kasir & Dapur)
// Linked List
struct HistoryNode {
    int noAntrean;
    string namaPelanggan;
    string detailPesanan;
    double totalBayar;
    HistoryNode* next;
};