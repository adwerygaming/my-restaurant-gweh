#include <iostream>
#include <string>
using namespace std;

// 1. Node Linked List Master Menu (Modul Admin & Kasir)
// Linked List
struct MenuNode {
    string kodeMenu;
    string namaMenu;
    string kategori;
    double harga;
    MenuNode* next;
};

// 2. Node Stack Keranjang Sementara (Modul Kasir)
// Stack
struct CartItem {
    string kodeMenu;
    string namaMenu;
    double hargaSatuan;
    int qty;
    double subtotal;
};

// 3. Node Queue Antrean Dapur & Linked List Riwayat (Modul Kasir & Dapur)
// Linked List
struct OrderNode {
    int noAntrean;
    string namaPelanggan;
    string detailPesanan;
    double totalBayar;
    OrderNode* next;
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