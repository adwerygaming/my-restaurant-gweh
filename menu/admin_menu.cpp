#pragma once

#include <iostream>
#include "../list_menu.cpp"
#include "../list_riwayat.cpp"

using namespace std;

void addMenu()
{
  cout << "===========================" << endl;
  cout << "Pembuatan Menu Baru" << endl;
  cout << "===========================" << endl;

  string kode = generateMenuCode();
  cout << "Kode Menu (Otomatis): " << kode << endl;

  cin.ignore(); // Bersihkan newline setelah 'cin >> opt' (cukup sekali)
  cout << "Masukkan Nama Menu: ";
  string nama;
  getline(cin, nama);

  // TODO: Tunggu hasil diskusi kelompok apakah field 'kategori'
  // akan ditambahkan ke CartItem/MenuNode di struct.cpp atau dihapus.

  cout << "Masukkan Harga Menu: ";
  double harga;
  cin >> harga;

  insertMenu(kode, nama, harga);
  cout << "[Admin] Menu " << nama << " (" << kode
       << ") berhasil ditambahkan." << endl;
}

void removeMenu()
{
  if (isMenuEmpty())
  {
    cout << "Daftar menu kosong. Tidak ada menu untuk dihapus." << endl;
    return;
  }

  cout << "Masukkan Kode Menu yang ingin dihapus: ";
  string kode;
  cin >> kode;

  if (deleteMenu(kode))
  {
    cout << "[Admin] Menu dengan kode " << kode << " berhasil dihapus." << endl;
  }
  else
  {
    cout << "[Admin] Kode menu " << kode << " tidak ditemukan." << endl;
  }
}

void showMenu()
{
  if (isMenuEmpty())
  {
    cout << "Daftar menu kosong. Tidak ada menu untuk ditampilkan." << endl;
    return;
  }

  cout << "Daftar Menu:" << endl;
  MenuNode *curr = list.head;
  while (curr != nullptr)
  {
    cout << "- " << curr->data.kodeMenu << " | " << curr->data.namaMenu
         << " - Rp" << curr->data.hargaSatuan << endl;
    curr = curr->next;
  }
}

void showLaporan()
{
  if (isRiwayatEmpty())
  {
    cout << "Riwayat penjualan masih kosong." << endl;
    return;
  }

  // TODO: Implementasi sorting riwayat berdasarkan totalBayar terbesar (@gantengbetgas)

  cout << "\n=== Laporan Penjualan (" << listRiwayat.count << " transaksi) ===" << endl;
  HistoryNode *curr = listRiwayat.head;
  while (curr != nullptr)
  {
    cout << "- Antrean #" << curr->noAntrean
         << " | " << curr->namaPelanggan
         << " | " << curr->detailPesanan
         << " | Rp" << curr->totalBayar << endl;
    curr = curr->next;
  }
  cout << "Total Pendapatan: Rp" << getTotalPendapatan() << endl;
}

void adminMenu()
{
  int opt = -1;
  while (opt != 0)
  {
    cout << "\n=== Menu Admin ===" << endl;
    cout << "1. Tambah Menu" << endl;
    cout << "2. Hapus Menu" << endl;
    cout << "3. Lihat Menu" << endl;
    cout << "4. Laporan Penjualan" << endl;
    cout << "0. Kembali ke Menu Utama" << endl;
    cout << "Pilihan: ";
    cin >> opt;

    switch (opt)
    {
    case 1:
    {
      addMenu();
      break;
    }

    case 2:
    {
      removeMenu();
      break;
    }

    case 3:
    {
      showMenu();
      break;
    }

    case 4:
    {
      showLaporan();
      break;
    }

    case 0:
    {
      cout << "Kembali ke Menu Utama." << endl;
      break;
    }

    default:
    {
      cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
    }
    }
  }
}