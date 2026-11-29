#include <stdlib.h>
#include "multilistPage.h"

void CreateMultiListPage(MultiListPage *l) {
    *l = NULL;
}

AddressMultiListPage newNodeMLPage(int x) {
    AddressMultiListPage p = (AddressMultiListPage) malloc(sizeof(NodemlPage));
    if (p != NULL) {
        p->info = x;
        p->next = NULL;
        createListTag(&p->child);
    }
    return p;
}

bool insertLastMLPage(MultiListPage *l, int x) {
    AddressMultiListPage baru = newNodeMLPage(x);
    AddressMultiListPage p;
    if (baru == NULL) return false;
    if (*l == NULL) {
        *l = baru;
    } else {
        p = *l;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = baru;
    }
    return true;
}

bool insertLinkedListPage(MultiListPage *l, int x, Tag y) {
    AddressMultiListPage p = searchMLPage(*l, x);
    if (p == NULL) return false;
    return insertSortedTag(&p->child, y);
}

void deleteLinkedListPage(MultiListPage *l, int x, Tag y) {
    AddressMultiListPage p = searchMLPage(*l, x);
    if (p != NULL) {
        deleteAtTag(&p->child, y);
    }
}

AddressMultiListPage searchMLPage(MultiListPage l, int x) {
    while (l != NULL && l->info != x) {
        l = l->next;
    }
    return l;
}

AddressMultiListPage searchMLPageByID(MultiListPage l, int id) {
    return searchMLPage(l, id);
}

void deleteAtMLPage(MultiListPage *l, int x) {
    AddressMultiListPage prec = NULL;
    AddressMultiListPage p = *l;
    while (p != NULL && p->info != x) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return;

    if (prec == NULL) {
        *l = p->next;
    } else {
        prec->next = p->next;
    }
    deleteAllTag(&p->child);
    free(p);
}

void deleteAllMLPage(MultiListPage *l) {
    AddressMultiListPage p = *l;
    AddressMultiListPage next;
    while (p != NULL) {
        next = p->next;
        deleteAllTag(&p->child);
        free(p);
        p = next;
    }
    *l = NULL;
}