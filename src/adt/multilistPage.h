#ifndef MULTILISTPAGE_H
#define MULTILISTPAGE_H
#include <stdbool.h>
#include "linkedlistPage.h"
#include "linkedlistTag.h"

typedef struct nodemlPage *AddressMultiListPage;
typedef struct nodemlPage {
    int info;
    LinkedlistTag child;   
    AddressMultiListPage next;
} NodemlPage;
typedef AddressMultiListPage MultiListPage;

void CreateMultiListPage(MultiListPage *l); // buat multilist kosong
AddressMultiListPage newNodeMLPage(int x);// NULL jika alokasi gagal
bool insertLastMLPage(MultiListPage *l, int x);  // tambah node halaman di belakang, false jika alokasi gagal
bool insertLinkedListPage(MultiListPage *l, int x, Tag y); // pasang tag y pada halaman x, false jika x tidak ada atau alokasi gagal
void deleteLinkedListPage(MultiListPage *l, int x, Tag y); // lepas tag y dari halaman x
AddressMultiListPage searchMLPage(MultiListPage l, int x);// NULL jika tidak ada
AddressMultiListPage searchMLPageByID(MultiListPage l, int id);// sama dengan searchMLPage, diberi nama sejajar dengan searchMLTagByID
void deleteAtMLPage(MultiListPage *l, int x); // hapus node halaman beserta list tag-nya
void deleteAllMLPage(MultiListPage *l); // bebaskan seluruh node dan list tag-nya

#endif