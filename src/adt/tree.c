#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

static bool SamaId(const Kata *a, const Kata *b) {
    int i;
    if (a->length != b->length) return false;
    for (i = 0; i < a->length; i++) {
        if (a->tab[i] != b->tab[i]) return false;
    }
    return true;
}

static void printIndent(int level) {
    int i;
    for (i = 0; i < level; i++) {
        printf("  ");
    }
}

static AddressPage CariDalamDaftar(AddressPage node, const Kata *id) {
    AddressPage hasil = NULL;
    while (node != NULL && hasil == NULL) {
        if (SamaId(&node->pageId, id)) {
            hasil = node;
        } else {
            hasil = CariDalamDaftar(node->firstChild, id);
        }
        node = node->nextSibling;
    }
    return hasil;
}

static bool AdaDalamDaftar(AddressPage node, AddressPage target) {
    while (node != NULL) {
        if (node == target || AdaDalamDaftar(node->firstChild, target)) return true;
        node = node->nextSibling;
    }
    return false;
}

AddressPage findPrevSibling(AddressPage firstChild, AddressPage target) {
    if (target == NULL) return NULL;
    while (firstChild != NULL && firstChild->nextSibling != target) {
        firstChild = firstChild->nextSibling;
    }
    return firstChild;
}

AddressPage findLastSibling(AddressPage firstChild) {
    while (firstChild != NULL && firstChild->nextSibling != NULL) {
        firstChild = firstChild->nextSibling;
    }
    return firstChild;
}

AddressPage createPage(Kata id, Kata title) {
    AddressPage p = (AddressPage) malloc(sizeof(TreeNode));
    if (p != NULL) {
        p->pageId = id;
        p->title = title;
        p->parent = NULL;
        p->firstChild = NULL;
        p->nextSibling = NULL;
        BuatListBlok(&p->blocks);
    }
    return p;
}

void deallocatePage(AddressPage p) {
    if (p != NULL) {
        HapusSemuaBlok(&p->blocks);
        free(p);
    }
}

bool isSubtree(AddressPage parent, AddressPage target) {
    if (parent == NULL || target == NULL) return false;
    if (parent == target) return true;
    return AdaDalamDaftar(parent->firstChild, target);
}

AddressPage findPage(AddressPage root, Kata targetId) {
    if (root == NULL) return NULL;
    if (SamaId(&root->pageId, &targetId)) return root;
    return CariDalamDaftar(root->firstChild, &targetId);
}

int countPages(AddressPage root) {
    AddressPage anak;
    int total = 1;
    if (root == NULL) return 0;
    for (anak = root->firstChild; anak != NULL; anak = anak->nextSibling) {
        total += countPages(anak);
    }
    return total;
}

int getDepth(AddressPage root) {
    AddressPage anak;
    int terdalam = 0;
    if (root == NULL || root->firstChild == NULL) return 0;
    for (anak = root->firstChild; anak != NULL; anak = anak->nextSibling) {
        int d = getDepth(anak);
        if (d > terdalam) terdalam = d;
    }
    return 1 + terdalam;
}

int countBlocks(AddressPage target) {
    AddressPage anak;
    int total;
    if (target == NULL) return 0;
    total = JumlahBlok(&target->blocks);
    for (anak = target->firstChild; anak != NULL; anak = anak->nextSibling) {
        total += countBlocks(anak);
    }
    return total;
}

int countChecklists(AddressPage target) {
    AddressPage anak;
    int total;
    if (target == NULL) return 0;
    total = JumlahChecklist(&target->blocks);
    for (anak = target->firstChild; anak != NULL; anak = anak->nextSibling) {
        total += countChecklists(anak);
    }
    return total;
}

int countChecklistsDone(AddressPage target) {
    AddressPage anak;
    int total;
    if (target == NULL) return 0;
    total = JumlahChecklistSelesai(&target->blocks);
    for (anak = target->firstChild; anak != NULL; anak = anak->nextSibling) {
        total += countChecklistsDone(anak);
    }
    return total;
}

void printTree(AddressPage root, int level) {
    AddressPage anak;
    if (root == NULL) return;
    printIndent(level);
    printf("[%s] %s\n", root->pageId.tab, root->title.tab);
    for (anak = root->firstChild; anak != NULL; anak = anak->nextSibling) {
        printTree(anak, level + 1);
    }
}

void deleteSubtree(AddressPage root) {
    AddressPage anak;
    AddressPage berikut;
    if (root == NULL) return;
    anak = root->firstChild;
    while (anak != NULL) {
        berikut = anak->nextSibling;
        deleteSubtree(anak);
        anak = berikut;
    }
    deallocatePage(root);
}