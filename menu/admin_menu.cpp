#pragma once

#include <iostream>

using namespace std;

void adminMenu() {
  int opt = -1;
  while (opt != 0) {
    cout << "\n=== Menu Admin ===" << endl;
    cout << "1. Tambah Menu" << endl;
    cout << "2. Hapus Menu" << endl;
    cout << "3. Lihat Menu" << endl;
    cout << "0. Kembali ke Menu Utama" << endl;
    cout << "Pilihan: ";
    cin >> opt;

    switch (opt) {
    case 1: {
      // TODO: somehow buat kode nya otomatis, tinggal isi data lain
      cout << "===========================" << endl;
      cout << "Pembuatan Menu Baru" << endl;
      cout << "===========================" << endl;

      cout << "Masukkan Kode Menu: ";
      string kode;
      cin >> kode;

      cout << "Masukkan Nama Menu: ";
      string nama;
      cin.ignore(); // Clear the newline character from the input buffer
      getline(cin, nama);

      cout << "Masukkan Kategori Menu: ";
      string kategori;
      cin.ignore(); // Clear the newline character from the input buffer
      getline(cin, kategori);

      cout << "Masukkan Harga Menu: ";
      double harga;
      cin >> harga;

      // TODO: Menambah ke linked list (@GremYreep)
      break;
    }

    case 2: {
        // TODO: Implementasi 
        break;
    }

    case 3:
      // Implementasi lihat menu
      cout << "[Admin] Fitur Lihat Menu belum diimplementasikan." << endl;
      break;
    case 0:
      cout << "Kembali ke Menu Utama." << endl;
      break;
    default:
      cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
    }
  }
}