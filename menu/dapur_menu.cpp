#pragma once

#include <iostream>

using namespace std;

void dapurMenu() {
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
        case 1: {
            // TODO: Implementasi lihat antrian
            break;
        }

        case 2: {
            // TODO: Implementasi proses pesanan
            break;
        }

        case 3: {
            // TODO: Implementasi laporan
            break;
        }

        case 0: {
            cout << "Kembali ke Menu Utama." << endl;
            break;
        }

        default: {
            cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
            break;
        }
    }
  }
}