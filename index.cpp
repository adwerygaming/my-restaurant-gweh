#include <iostream>

#include "master_data.cpp"
#include "stack_cart.cpp"
#include "queue_dapur.cpp"
#include "list_menu.cpp"

#include "menu/admin_menu.cpp"
#include "menu/kasir_menu.cpp"
#include "menu/dapur_menu.cpp"

using namespace std;

void cleanup()
{
    clearListMenu();
}

//! Menu nya di pisah ke folder `./menu` yaaa

int main()
{
    cout << "==========================================" << endl;
    cout << "Sistem Manajemen Pesanan & Dapur Restoran" << endl;
    cout << "==========================================" << endl;

    initListMenu();
    initStack();
    initQueue();
    initListRiwayat();
    initMasterRiwayat();

    int roleOpt = -1;
    while (roleOpt != 0)
    {
        cout << "\nPilih Peran Anda:" << endl;
        cout << "1. Admin" << endl;
        cout << "2. Kasir" << endl;
        cout << "3. Dapur" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> roleOpt;

        switch (roleOpt)
        {
        case 1:
        {
            adminMenu();
            break;
        }

        case 2:
        {
            kasirMenu(stackCart, queueDapur);
            break;
        }

        case 3:
        {
            dapurMenu(queueDapur);
            break;
        }

        case 0:
        {
            cleanup();
            cout << "Keluar dari sistem." << endl;
            roleOpt = 0;
            break;
        }

        default:
        {
            cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
        }
        }
    }

    return 0;
}