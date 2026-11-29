#ifndef TREE_H
#define TREE_H
#include <stdbool.h>
#include "kata.h"
#include "block.h"

typedef struct TreeNode *AddressPage;
typedef struct TreeNode {
    Kata pageId;       
    Kata title;
    AddressPage parent; // NULL untuk P0
    AddressPage firstChild;
    AddressPage nextSibling;
    ListBlok blocks;
} TreeNode;

AddressPage createPage(Kata id, Kata title);// NULL jika alokasi gagal
void deallocatePage(AddressPage p); // bebaskan satu halaman dengan bloknya
AddressPage findPage(AddressPage root, Kata targetId);  // cari di root dan kebawahnya juga, NULL kalo tidak ada
AddressPage findLastSibling(AddressPage firstChild); // node terakhir dari firstChild
AddressPage findPrevSibling(AddressPage firstChild, AddressPage target); // node persis sebelum target, NULL jika target pertama atau tidak ada
bool isSubtree(AddressPage parent, AddressPage target);// true jika target adalah parent sendiri atau keturunannya
int countPages(AddressPage root); // jumlah halaman pada subtree, root ikut dihitung
int getDepth(AddressPage root); // kedalaman di bawah root 
int countBlocks(AddressPage target); // jumlah blok pada subtree
int countChecklists(AddressPage target); // jumlah blok CHECK pada subtree
int countChecklistsDone(AddressPage target);// jumlah blok CHECK DONE pada subtree
void printTree(AddressPage root, int level); // print indentasi
void deleteSubtree(AddressPage root);  // hapus root dan seluruh keturunannya 

#endif