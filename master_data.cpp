#pragma once

#include "./models/stack_cart.cpp"
#include "./models/queue_dapur.cpp"
#include "./models/list_menu.cpp"
#include "./models/list_riwayat.cpp"

ListMenu listMenu;
StackCart stackCart;
QueueDapur queueDapur;
ListRiwayat listRiwayat;

// Opsional: hanya jika ingin seeding data awal penjualan untuk testing
void insertRiwayat(int noAntrean, const string &namaPelanggan,
                   const string &detailPesanan, double totalBayar);

void initMasterRiwayat() {
  insertRiwayat(1, "Andi", "Nasi Goreng (x2), Es Teh Manis (x1)", 55000);
  insertRiwayat(2, "Budi", "Mie Ayam (x1), Jus Alpukat (x1)", 33000);
  insertRiwayat(3, "Citra", "Sate Ayam (x2), Es Teh Manis (x2)", 70000);
}