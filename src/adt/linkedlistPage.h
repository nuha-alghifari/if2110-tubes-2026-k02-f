#ifndef LINKEDLISTPAGE_H
#define LINKEDLISTPAGE_H
#include <stdbool.h>

typedef struct nodepage *AddresslistPage;
typedef struct nodepage {
    int info;
    AddresslistPage next;
} Nodepage;
typedef AddresslistPage LinkedlistPage;

void createListPage(LinkedlistPage *l); // buat list kosong
int lengthListPage(LinkedlistPage l); // jumlah elemen
AddresslistPage newNodePage(int x); // NULL jika alokasi gagal
bool insertSortedPage(LinkedlistPage *l, int x); // sisip terurut menaik, false jika alokasi gagal
AddresslistPage searchPage(LinkedlistPage l, int x);// NULL jika tidak ada
void deleteLastPage(LinkedlistPage *l); // hapus elemen terakhir, list kosong dibiarin
void deleteAtPage(LinkedlistPage *l, int x); // hapus elemen bernilai x
void deleteAllPage(LinkedlistPage *l);// bebaskan seluruh elemen
bool isBeforePage(int p1, int p2); // true jika p1 berada di depan p2

#endif