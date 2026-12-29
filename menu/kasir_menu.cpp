#pragma once

#include <iostream>

#include "../stack_cart.cpp"
#include "../queue_dapur.cpp"

using namespace std;

CartItem findItemByCode(string kode) {
  //TODO: Implementasi pencarian item berdasarkan kode dari menu linked list dengan linear search (@gantengbetgas)
  // Return true jika ditemukan, false jika tidak ditemukan
  return CartItem(); 
}

int kasirMenu(StackCart &s, QueueDapur &q) {
  int opt = -1;
  while (opt != 0) {
    cout << endl;
    cout << "=== Menu Kasir ===" << endl;
    cout << "1. Tambah Pesanan" << endl;
    cout << "2. Hapus Pesanan" << endl;
    cout << "3. Lihat Pesanan" << endl;
    cout << "4. Checkout" << endl;
    cout << "0. Kembali ke Menu Utama" << endl;
    cout << "Pilihan: ";
    cin >> opt;

    switch (opt) {
      // Tambah Pesanan
      case 1: {
        cout << "Masukkan Kode Menu: ";
        string kode;
        cin.ignore(); // Clear the newline character from the input buffer
        getline(cin, kode);

        CartItem found = findItemByCode(kode);
        if (found.kodeMenu.empty()) {
          cout << "Kode menu tidak ditemukan. Silakan coba lagi." << endl;
          break;
        }

        cout << "Masukkan Jumlah Pesanan: ";
        int qty;
        cin >> qty;

        //? Individual? or merged to single item w/ qty?
        for (int i = 0; i < qty; i++) {
          push(s, found);
        }

        cout << "Menambahkan " << qty << " " << found.namaMenu << " ke keranjang sebnayak " << qty << "." << endl;
        break;
      }

      // Hapus Pesanan
      case 2: {
        if (isEmpty(s)) {
          cout << "Keranjang kosong. Tidak ada pesanan untuk dihapus." << endl;
        } else {
          CartItem removedItem = s.data[s.top];
          pop(s);
          cout << "Pesanan " << removedItem.namaMenu << " (x" << removedItem.qty << ") telah dihapus dari keranjang." << endl;
        }
        break;
      }

      // lihat pesanan
      case 3: {
        if (isEmpty(s)) {
          cout << "Keranjang kosong. Tidak ada pesanan untuk ditampilkan." << endl;
        } else {
          cout << "Daftar Pesanan di Keranjang:" << endl;
          int max = s.top;
          
          //? not sure about this iteration method
          for (int i = max; i >= 0; i--) {
            cout << "- " << s.data[i].namaMenu << " (x" << s.data[i].qty << ") - Subtotal: " << s.data[i].subtotal << endl;
          }
          break;
        }
      }

      // Implementasi checkout
      case 4:
        if (isEmpty(s)) {
          cout << "Keranjang kosong. Tidak ada pesanan untuk checkout." << endl;
          break;
        }

        //? add confirm? but in the flowchart it dosen't have confirm.
        char confirmChar;
        cout << "Apakah Anda yakin ingin melakukan checkout? (y/N): ";
        cin >> confirmChar;
        if (confirmChar == 'y' || confirmChar == 'Y') {
          // build queue

          string customerName;
          cout << "Masukkan Nama Pelanggan: ";
          cin.ignore(); // Clear the newline character from the input buffer
          getline(cin, customerName);

          string detailPesanan = "";
          double totalBayar = 0.0;

          cout << "Detail Pesanan: " << endl;
          for (int i = 0; i <= s.top; i++) {
            detailPesanan += s.data[i].namaMenu + " (x" + to_string(s.data[i].qty) + "), ";
            totalBayar += s.data[i].subtotal;
            cout << "[" << i + 1 << "] " << s.data[i].namaMenu << " (x" << s.data[i].qty << ")" << endl;
          }

          cout << "Total Bayar: " << totalBayar << endl;

          int orderNumber = q.rear + 1;
          OrderItem finalOrder = {
            .noAntrean =  1,
            .namaPelanggan = customerName,
            .detailPesanan = detailPesanan,
            .totalBayar = totalBayar,
          };

          enqueue(q, finalOrder);
          resetStack(s); // Reset stack after checkout
          cout << "Pesanan telah ditambahkan ke antrean." << endl;
          
          // TODO: Implement "Input Pesanan Pelanggan Lain?" here

        } else {
          cout << "Checkout dibatalkan." << endl;
        }

        break;
      case 0: {
        resetStack(s);
        opt = 0;
        break;
      }

      default: {
        cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
      }
    }
  }

  return 0;
}