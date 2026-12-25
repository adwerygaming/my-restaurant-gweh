#include <iostream>
#include "stack_cart.cpp"
#include "queue_dapur.cpp"

using namespace std;

int main() {
    cout << "==========================================" << endl;
    cout << "Sistem Manajemen Pesanan & Dapur Restoran" << endl;
    cout << "==========================================" << endl;

    StackCart stackCart;
    initStack(stackCart);

    QueueDapur queueDapur;
    initQueue(queueDapur);
    
    return 0;
}