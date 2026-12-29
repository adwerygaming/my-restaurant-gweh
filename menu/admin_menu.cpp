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
            case 1:
                // Implementasi tambah menu
                cout << "[Admin] Fitur Tambah Menu belum diimplementasikan." << endl;
                break;
            case 2:
                // Implementasi hapus menu
                cout << "[Admin] Fitur Hapus Menu belum diimplementasikan." << endl;
                break;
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