#ifndef MULTILISTTAG_H
#define MULTILISTTAG_H
#include <stdbool.h>
#include "linkedlistPage.h"
#include "linkedlistTag.h"

typedef struct nodemlTag *AddressMultiListTag;
typedef struct nodemlTag {
    Tag info;
    LinkedlistPage child; 
    AddressMultiListTag next;
} NodemlTag;
typedef AddressMultiListTag MultiListTag;

void CreateMultiListTag(MultiListTag *l); // buat multilist kosong
AddressMultiListTag newNodeMLTag(Tag x); // NULL jika alokasi gagal
bool insertLastMLTag(MultiListTag *l, Tag x);  // tambah node tag di belakang
bool insertLinkedListTag(MultiListTag *l, Tag x, int y);// catat halaman y sebagai pemakai tag x
void deleteLinkedListTag(MultiListTag *l, Tag x, int y); // hapus halaman y dari tag x
AddressMultiListTag searchMLTag(MultiListTag l, Tag x); // mencari dari tag 
AddressMultiListTag searchMLTagByID(MultiListTag l, int id);// mencari dari id
void deleteAtMLTag(MultiListTag *l, Tag x);// hapus node tag beserta list halamannya
void deleteAllMLTag(MultiListTag *l); // hapus seluruh node dan list halamannya

#endif