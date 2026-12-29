#include <iostream>
#include "stack_cart.cpp"
#include "queue_dapur.cpp"

using namespace std;

void cleanup() {
    
}

int main() {
    cout << "==========================================" << endl;
    cout << "Sistem Manajemen Pesanan & Dapur Restoran" << endl;
    cout << "==========================================" << endl;

    StackCart stackCart;
    initStack(stackCart);

    QueueDapur queueDapur;
    initQueue(queueDapur);

    int roleOpt = -1;
    while (roleOpt != 0) {
        cout << "\nPilih Peran Anda:" << endl;
        cout << "1. Admin" << endl;
        cout << "2. Kasir" << endl;
        cout << "3. Dapur" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> roleOpt;

        switch (roleOpt) {
            case 1: {
                // Admin functionality
                cout << "[Admin] Fitur Admin belum diimplementasikan." << endl;
                break;
            }
            case 2: {
                // Kasir functionality
                cout << "[Kasir] Fitur Kasir belum diimplementasikan." << endl;
                break;
            }
            case 3: {
                // Dapur functionality
                cout << "[Dapur] Fitur Dapur belum diimplementasikan." << endl;
                break;
            }
            case 0: {
                cleanup();
                cout << "Keluar dari sistem." << endl;
                break;
            }
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
        }
    }
    
    return 0;
}