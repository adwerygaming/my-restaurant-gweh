#pragma once

#include <iostream>
#include "struct.cpp"

using namespace std;

// Memakai MenuNode langsung dari struct.cpp
struct ListMenu
{
    MenuNode *head;
    int counter;
};

void initListMenu(ListMenu &list)
{
    list.head = nullptr;
    list.counter = 1;
}

bool isMenuEmpty(const ListMenu &list)
{
    return list.head == nullptr;
}

string generateMenuCode(ListMenu &list)
{
    string angka = to_string(list.counter++); 
    while (angka.length() < 3)
    {
        angka = "0" + angka;
    }
    return "MN" + angka; // MN001, MN002, MN003, ...
}

void insertMenu(ListMenu &list, const string &kodeMenu, const string &namaMenu,
                double hargaSatuan)
{
    // qty & subtotal di-set 0 karena node ini menyimpan master menu, bukan item keranjang
    CartItem item = {kodeMenu, namaMenu, hargaSatuan, 0, 0.0};
    MenuNode *newNode = new MenuNode{item, nullptr};

    if (isMenuEmpty(list))
    {
        list.head = newNode;
    }
    else
    {
        MenuNode *curr = list.head;
        while (curr->next != nullptr)
        {
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

MenuNode *findMenuByCode(const ListMenu &list, const string &kodeMenu)
{
    MenuNode *curr = list.head;
    while (curr != nullptr)
    {
        if (curr->data.kodeMenu == kodeMenu)
        {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

bool deleteMenu(ListMenu &list, const string &kodeMenu)
{
    if (isMenuEmpty(list))
    {
        return false;
    }

    if (list.head->data.kodeMenu == kodeMenu)
    {
        MenuNode *target = list.head;
        list.head = list.head->next;
        delete target;
        return true;
    }

    MenuNode *prev = list.head;
    MenuNode *curr = list.head->next;
    while (curr != nullptr)
    {
        if (curr->data.kodeMenu == kodeMenu)
        {
            prev->next = curr->next;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

void clearListMenu(ListMenu &list)
{
    while (list.head != nullptr)
    {
        MenuNode *temp = list.head;
        list.head = list.head->next;
        delete temp;
    }
}