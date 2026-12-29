#pragma once

#include <iostream>

#include "../queue_dapur.cpp"

using namespace std;

void printQueue(QueueDapur q) {
    if (isQueueEmpty(q)) {
        cout << "Antrian Kosong!" << endl;
        return;
    }

    cout << "Daftar Antrian:" << endl;
    for (int i = q.front; i <= q.rear; i++) {
        cout << "No. Antrean: " << q.data[i].noAntrean
             << ", Nama Pelanggan: " << q.data[i].namaPelanggan
             << ", Detail Pesanan: " << q.data[i].detailPesanan
             << ", Total Bayar: " << q.data[i].totalBayar
             << endl;
    }
}

void addToHistory() {
    // TODO: Implementasi menambahkan pesanan ke riwayat linked list (@GremYreep)
}

void processOrder(QueueDapur &q) {
    if (isQueueEmpty(q)) {
        cout << "Tidak ada pesanan untuk diproses." << endl;
        return;
    }

    dequeue(q);
    addToHistory();

    OrderItem order = q.data[q.front];
    cout << "Memproses pesanan No. Antrean: " << order.noAntrean
         << ", Nama Pelanggan: " << order.namaPelanggan
         << ", Detail Pesanan: " << order.detailPesanan
         << ", Total Bayar: " << order.totalBayar
         << endl;
}

void processReport() {
    // TODO: Implementasi laporan sorting (@gantengbetgas)
}

void dapurMenu(QueueDapur &q) {
  int opt = -1;

  while (opt != 0) {
    cout << "=== Menu Dapur ===" << endl;
    cout << "1. Lihat Antrian" << endl;
    cout << "2. Proses Pesanan" << endl;
    cout << "3. Laporan" << endl;
    cout << "0. Kembali ke Menu Utama" << endl;
    cout << "Pilihan: ";
    cin >> opt;

    switch (opt) {
        // Lihat antrian
        case 1: {
            printQueue(q);
            break;
        }

        // Proses pesanan
        case 2: {
            processOrder(q);
            break;
        }

        // Implementasi laporan
        case 3: {
            processReport();
            break;
        }

        case 0: {
            cout << "Kembali ke Menu Utama." << endl;
            opt = 0;
            break;
        }

        default: {
            cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
            break;
        }
    }
  }
}