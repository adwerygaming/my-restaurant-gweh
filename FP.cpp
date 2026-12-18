#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ============================================================
// 1. STRUCT & POINTER (FONDASI BERSAMA UNTUK SEMUA MODUL)
// ============================================================

// Node Linked List Master Menu (Dipakai di Modul Admin & Kasir)
struct MenuNode {
    string kodeMenu;
    string namaMenu;
    string kategori;
    double harga;
    MenuNode* next;
};

// Node Stack Keranjang Sementara (Dipakai di Modul Kasir - Tim Stack)
struct CartItem {
    string kodeMenu;
    string namaMenu;
    double hargaSatuan;
    int qty;
    double subtotal;
    CartItem* next;
};

// Node Queue Antrean Dapur & Linked List Riwayat (Dipakai di Modul Kasir & Dapur)
struct OrderNode {
    int noAntrean;
    string namaPelanggan;
    string detailPesanan; // Gabungan daftar item dari Stack saat konfirmasi
    double totalBayar;
    OrderNode* next;
};

// --- POINTER UTAMA (GLOBAL) ---
MenuNode* headMenu     = nullptr; // Head Linked List Master Menu
CartItem* topCart      = nullptr; // Top Stack Keranjang Kasir
OrderNode* frontQueue  = nullptr; // Front Queue Antrean Dapur
OrderNode* rearQueue   = nullptr; // Rear Queue Antrean Dapur
OrderNode* headRiwayat = nullptr; // Head Linked List Riwayat Transaksi Selesai
int counterAntrean     = 1;       // Nomor antrean otomatis untuk Queue

// ============================================================
// 2. IMPLEMENTASI LINKED LIST (BAGIANMU - SUDAH LENGKAP)
// ============================================================

// Helper cek duplikasi kode menu
bool cekKodeAda(string kode) {
    MenuNode* curr = headMenu;
    while (curr != nullptr) {
        if (curr->kodeMenu == kode) return true;
        curr = curr->next;
    }
    return false;
}

// Tambah Menu ke Linked List (Insert Last)
void tambahMenu(string kode, string nama, string kategori, double harga) {
    if (cekKodeAda(kode)) {
        cout << "[GAGAL] Kode menu '" << kode << "' sudah terdaftar!\n";
        return;
    }

    MenuNode* nodeBaru = new MenuNode;
    nodeBaru->kodeMenu = kode;
    nodeBaru->namaMenu = nama;
    nodeBaru->kategori = kategori;
    nodeBaru->harga    = harga;
    nodeBaru->next     = nullptr;

    if (headMenu == nullptr) {
        headMenu = nodeBaru;
    } else {
        MenuNode* curr = headMenu;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = nodeBaru;
    }
    cout << "[SUKSES] Menu '" << nama << "' berhasil ditambahkan.\n";
}

// Tampilkan Seluruh Menu dari Linked List (Dipakai di Admin & Kasir)
void tampilkanMenu() {
    if (headMenu == nullptr) {
        cout << "\n[INFO] Daftar menu masih kosong.\n";
        return;
    }

    cout << "\n===================================================================\n";
    cout << left << setw(10) << "KODE"
         << setw(25) << "NAMA MENU"
         << setw(15) << "KATEGORI"
         << right << setw(15) << "HARGA (Rp)" << "\n";
    cout << "-------------------------------------------------------------------\n";

    MenuNode* curr = headMenu;
    while (curr != nullptr) {
        cout << left << setw(10) << curr->kodeMenu
             << setw(25) << curr->namaMenu
             << setw(15) << curr->kategori
             << right << setw(15) << fixed << setprecision(0) << curr->harga << "\n";
        curr = curr->next;
    }
    cout << "===================================================================\n";
}

// Ubah Harga Menu pada Node Linked List
void ubahHargaMenu(string kode, double hargaBaru) {
    MenuNode* curr = headMenu;
    while (curr != nullptr) {
        if (curr->kodeMenu == kode) {
            double hargaLama = curr->harga;
            curr->harga = hargaBaru;
            cout << "[SUKSES] Harga '" << curr->namaMenu << "' diubah dari Rp"
                 << fixed << setprecision(0) << hargaLama
                 << " menjadi Rp" << hargaBaru << ".\n";
            return;
        }
        curr = curr->next;
    }
    cout << "[GAGAL] Menu dengan kode '" << kode << "' tidak ditemukan.\n";
}

// Hapus Node Menu dari Linked List (Handle Head, Tengah, Tail)
void hapusMenu(string kode) {
    if (headMenu == nullptr) {
        cout << "[INFO] Daftar menu kosong.\n";
        return;
    }

    MenuNode* curr = headMenu;
    MenuNode* prev = nullptr;

    if (curr->kodeMenu == kode) {
        headMenu = curr->next;
        cout << "[SUKSES] Menu '" << curr->namaMenu << "' berhasil dihapus.\n";
        delete curr;
        return;
    }

    while (curr != nullptr && curr->kodeMenu != kode) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[GAGAL] Menu dengan kode '" << kode << "' tidak ditemukan.\n";
        return;
    }

    prev->next = curr->next;
    cout << "[SUKSES] Menu '" << curr->namaMenu << "' berhasil dihapus.\n";
    delete curr;
}

// Linked List Riwayat: Menampung OrderNode yang selesai di-dequeue oleh Dapur
void tambahRiwayat(OrderNode* pesananSelesai) {
    if (pesananSelesai == nullptr) return;
    pesananSelesai->next = nullptr; // Putuskan tautan lama dari Queue

    if (headRiwayat == nullptr) {
        headRiwayat = pesananSelesai;
    } else {
        OrderNode* curr = headRiwayat;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = pesananSelesai;
    }
}

// Tampilkan Linked List Riwayat & Total Pendapatan Harian
void tampilkanRiwayat() {
    if (headRiwayat == nullptr) {
        cout << "\n[INFO] Belum ada transaksi yang selesai.\n";
        return;
    }

    double totalPendapatan = 0;
    OrderNode* curr = headRiwayat;

    cout << "\n==================== LAPORAN PENJUALAN HARIAN =====================\n";
    while (curr != nullptr) {
        cout << "No. Antrean : #" << curr->noAntrean << "\n";
        cout << "Pelanggan   : " << curr->namaPelanggan << "\n";
        cout << "Pesanan     : " << curr->detailPesanan << "\n";
        cout << "Total Bayar : Rp" << fixed << setprecision(0) << curr->totalBayar << "\n";
        cout << "-------------------------------------------------------------------\n";
        totalPendapatan += curr->totalBayar;
        curr = curr->next;
    }
    cout << "TOTAL PENDAPATAN HARIAN : Rp" << fixed << setprecision(0) << totalPendapatan << "\n";
    cout << "===================================================================\n";
}

// Data Awal Menu Restoran Western
void inisialisasiMenuAwal() {
    tambahMenu("M01", "Sirloin Steak", "Main Course", 125000);
    tambahMenu("M02", "Carbonara Pasta", "Pasta", 65000);
    tambahMenu("M03", "Cheese Burger", "Burger", 55000);
    tambahMenu("M04", "Iced Lemon Tea", "Beverage", 22000);
}

// Bersihkan Seluruh Memori Dinamis (Linked List, Stack, Queue)
void bersihkanSemuaMemori() {
    while (headMenu != nullptr) {
        MenuNode* hapus = headMenu;
        headMenu = headMenu->next;
        delete hapus;
    }
    while (topCart != nullptr) {
        CartItem* hapus = topCart;
        topCart = topCart->next;
        delete hapus;
    }
    while (frontQueue != nullptr) {
        OrderNode* hapus = frontQueue;
        frontQueue = frontQueue->next;
        delete hapus;
    }
    rearQueue = nullptr;
    while (headRiwayat != nullptr) {
        OrderNode* hapus = headRiwayat;
        headRiwayat = headRiwayat->next;
        delete hapus;
    }
}

// ============================================================
// 3. KERANGKA FUNGSI TIM LAIN (TINGGAL DIISI ANGGOTA TIM)
// ============================================================

// --- TODO: TIM SEARCHING ---
MenuNode* cariMenu(string kode) {
    // Nanti diisi Linear Search pada headMenu oleh Tim Searching
    cout << "[TODO] Fungsi cariMenu() belum diimplementasikan Tim Searching.\n";
    return nullptr;
}

// --- TODO: TIM SORTING ---
void urutkanMenuHarga(bool termurah) {
    // Nanti diisi Bubble/Selection Sort pada headMenu oleh Tim Sorting
    cout << "[TODO] Fungsi urutkanMenuHarga() belum diimplementasikan Tim Sorting.\n";
}

void urutkanRiwayatNominal() {
    // Nanti diisi Sorting nominal terbesar pada headRiwayat oleh Tim Sorting
    cout << "[TODO] Fungsi urutkanRiwayatNominal() belum diimplementasikan Tim Sorting.\n";
}

// --- TODO: TIM STACK (KASIR) ---
void pushKeranjang(MenuNode* menu, int qty) {
    // Nanti diisi push ke topCart menggunakan struct CartItem
    cout << "[TODO] Fungsi pushKeranjang() belum diimplementasikan Tim Stack.\n";
}

void popUndoKeranjang() {
    // Nanti diisi pop dari topCart (cek jika kosong dulu)
    cout << "[TODO] Fungsi popUndoKeranjang() belum diimplementasikan Tim Stack.\n";
}

void tampilkanKeranjang() {
    // Nanti diisi tampilkan isi topCart
    cout << "[TODO] Isi keranjang (Stack) belum diimplementasikan Tim Stack.\n";
}

// --- TODO: TIM QUEUE (DAPUR) ---
void konfirmasiKeQueue(string namaPelanggan) {
    // Nanti gabungkan isi topCart jadi OrderNode, kosongkan Stack, lalu enqueue ke frontQueue/rearQueue
    cout << "[TODO] Fungsi konfirmasiKeQueue() belum diimplementasikan Tim Queue.\n";
}

void tampilkanAntreanDapur() {
    // Nanti diisi traversal dari frontQueue ke rearQueue
    cout << "[TODO] Fungsi tampilkanAntreanDapur() belum diimplementasikan Tim Queue.\n";
}

void selesaikanPesananDapur() {
    // Nanti dequeue frontQueue, lalu panggil tambahRiwayat(nodeSelesai);
    cout << "[TODO] Fungsi selesaikanPesananDapur() belum diimplementasikan Tim Queue.\n";
}

// ============================================================
// 4. NAVIGASI 3 MODUL PERAN (ADMIN, KASIR, DAPUR & LAPORAN)
// ============================================================

void menuAdmin() {
    int pilih;
    do {
        cout << "\n================ MODUL A: ADMIN (KELOLA MENU) ================\n";
        cout << "1. Tambah Menu Baru\n";
        cout << "2. Lihat Daftar Menu\n";
        cout << "3. Urutkan Menu Berdasarkan Harga\n";
        cout << "4. Ubah Harga Menu\n";
        cout << "5. Hapus Menu\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih aksi: ";
        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            string kode, nama, kategori;
            double harga;
            cout << "Kode Menu (misal M05) : "; getline(cin, kode);
            cout << "Nama Menu             : "; getline(cin, nama);
            cout << "Kategori              : "; getline(cin, kategori);
            cout << "Harga (Rp)            : "; cin >> harga;
            cin.ignore(1000, '\n');
            tambahMenu(kode, nama, kategori, harga);

        } else if (pilih == 2) {
            tampilkanMenu();

        } else if (pilih == 3) {
            int mode;
            cout << "1. Harga Termurah -> Termahal\n";
            cout << "2. Harga Termahal -> Termurah\n";
            cout << "Pilih urutan: ";
            cin >> mode;
            cin.ignore(1000, '\n');
            urutkanMenuHarga(mode == 1);
            tampilkanMenu();

        } else if (pilih == 4) {
            string kode;
            double hargaBaru;
            tampilkanMenu();
            cout << "Masukkan Kode Menu yang diubah : "; getline(cin, kode);
            cout << "Masukkan Harga Baru (Rp)       : "; cin >> hargaBaru;
            cin.ignore(1000, '\n');
            ubahHargaMenu(kode, hargaBaru);

        } else if (pilih == 5) {
            string kode;
            tampilkanMenu();
            cout << "Masukkan Kode Menu yang dihapus: "; getline(cin, kode);
            hapusMenu(kode);
        }
    } while (pilih != 0);
}

void menuKasir() {
    string namaPelanggan;
    cout << "\n================ MODUL B: KASIR / PEMESANAN ==================\n";
    cout << "Masukkan Nama Pelanggan: ";
    getline(cin, namaPelanggan);

    int pilih;
    do {
        cout << "\n--- Pesanan a.n. " << namaPelanggan << " ---\n";
        cout << "1. Tambah Item Pesanan (Cari Menu -> Push Stack)\n";
        cout << "2. Lihat Keranjang Sementara (Stack)\n";
        cout << "3. Undo Item Terakhir (Pop Stack)\n";
        cout << "4. Konfirmasi & Kirim ke Dapur (Enqueue Queue)\n";
        cout << "0. Batal & Kembali ke Menu Utama\n";
        cout << "Pilih aksi: ";
        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            tampilkanMenu(); // Menggunakan Linked List Master Menu milikmu
            string kode;
            int qty;
            cout << "Masukkan Kode Menu : "; getline(cin, kode);
            MenuNode* hasil = cariMenu(kode); // Memanggil Tim Searching
            if (hasil != nullptr) {
                cout << "Jumlah (Qty)       : "; cin >> qty;
                cin.ignore(1000, '\n');
                pushKeranjang(hasil, qty);    // Memanggil Tim Stack
            }
        } else if (pilih == 2) {
            tampilkanKeranjang();
        } else if (pilih == 3) {
            popUndoKeranjang();
        } else if (pilih == 4) {
            konfirmasiKeQueue(namaPelanggan); // Memanggil Tim Queue
            break; // Kembali ke menu utama setelah pesanan dikirim ke dapur
        }
    } while (pilih != 0);
}

void menuDapur() {
    int pilih;
    do {
        cout << "\n============= MODUL C: DAPUR & LAPORAN PENJUALAN =============\n";
        cout << "1. Lihat Antrean Dapur (Queue FIFO)\n";
        cout << "2. Proses / Selesaikan Pesanan Terdepan (Dequeue -> Riwayat)\n";
        cout << "3. Laporan Penjualan (Urut Nominal Terbesar)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih aksi: ";
        cin >> pilih;
        cin.ignore(1000, '\n');

        if (pilih == 1) {
            tampilkanAntreanDapur();
        } else if (pilih == 2) {
            selesaikanPesananDapur(); // Nanti memanggil tambahRiwayat() milikmu
        } else if (pilih == 3) {
            urutkanRiwayatNominal();  // Memanggil Tim Sorting
            tampilkanRiwayat();       // Menggunakan Linked List Riwayat milikmu
        }
    } while (pilih != 0);
}

// ============================================================
// 5. MAIN PROGRAM (MENU UTAMA)
// ============================================================

int main() {
    inisialisasiMenuAwal();

    int pilihModul;
    do {
        cout << "\n==============================================================\n";
        cout << "       SISTEM MANAJEMEN PESANAN & DAPUR RESTORAN (C++)\n";
        cout << "==============================================================\n";
        cout << "1. Modul Admin (Kelola Menu)\n";
        cout << "2. Modul Kasir / Pemesanan\n";
        cout << "3. Modul Dapur & Laporan Penjualan\n";
        cout << "0. Keluar Program\n";
        cout << "Pilih modul: ";
        cin >> pilihModul;
        cin.ignore(1000, '\n');

        switch (pilihModul) {
            case 1: menuAdmin(); break;
            case 2: menuKasir(); break;
            case 3: menuDapur(); break;
            case 0: cout << "\nMenutup program dan membersihkan memori...\n"; break;
            default: cout << "\n[!] Pilihan tidak valid, coba lagi.\n";
        }
    } while (pilihModul != 0);

    bersihkanSemuaMemori();
    cout << "Program selesai.\n";
    return 0;
}