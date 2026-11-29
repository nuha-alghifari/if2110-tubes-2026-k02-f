#ifndef LINKEDLISTTAG_H
#define LINKEDLISTTAG_H
#include <stdbool.h>
#include "tag.h"

typedef struct nodetag *AddresslistTag;
typedef struct nodetag {
    Tag info;
    AddresslistTag next;
} Nodetag;
typedef AddresslistTag LinkedlistTag;

void createListTag(LinkedlistTag *l);// buat list kosong
int lengthListTag(LinkedlistTag l); // jumlah elemen
AddresslistTag newNodeTag(Tag x); // NULL jika alokasi gagal
bool insertSortedTag(LinkedlistTag *l, Tag x); // sisip terurut berdasarkan nama, false jika alokasi gagal
AddresslistTag searchTag(LinkedlistTag l, Tag x); // mencari tag 
void deleteLastTag(LinkedlistTag *l); // hapus elemen terakhir
void deleteAtTag(LinkedlistTag *l, Tag x);// hapus elemen x
void deleteAllTag(LinkedlistTag *l); // hapus seluruh elemen

#endif