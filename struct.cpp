#include <string>
using namespace std;

// 1. Node Linked List Master Menu (Modul Admin & Kasir)
struct MenuNode {
    string kodeMenu;
    string namaMenu;
    string kategori;
    double harga;
    MenuNode* next;
};

// 2. Node Stack Keranjang Sementara (Modul Kasir)
struct CartItem {
    string kodeMenu;
    string namaMenu;
    double hargaSatuan;
    int qty;
    double subtotal;
};

// 3. Node Queue Antrean Dapur & Linked List Riwayat (Modul Kasir & Dapur)
struct OrderNode {
    int noAntrean;
    string namaPelanggan;
    string detailPesanan;
    double totalBayar;
    OrderNode* next;
};

// 4. Node Linked List Riwayat (Modul Kasir & Dapur)
struct HistoryNode {
    int noAntrean;
    string namaPelanggan;
    string detailPesanan;
    double totalBayar;
    HistoryNode* next;
};