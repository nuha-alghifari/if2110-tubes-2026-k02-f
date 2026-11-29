#include <stdlib.h>
#include "multilistTag.h"

void CreateMultiListTag(MultiListTag *l) {
    *l = NULL;
}

AddressMultiListTag newNodeMLTag(Tag x) {
    AddressMultiListTag p = (AddressMultiListTag) malloc(sizeof(NodemlTag));
    if (p != NULL) {
        p->info = x;
        p->next = NULL;
        createListPage(&p->child);
    }
    return p;
}

bool insertLastMLTag(MultiListTag *l, Tag x) {
    AddressMultiListTag baru = newNodeMLTag(x);
    AddressMultiListTag p;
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

bool insertLinkedListTag(MultiListTag *l, Tag x, int y) {
    AddressMultiListTag p = searchMLTag(*l, x);
    if (p == NULL) return false;
    return insertSortedPage(&p->child, y);
}

void deleteLinkedListTag(MultiListTag *l, Tag x, int y) {
    AddressMultiListTag p = searchMLTag(*l, x);
    if (p != NULL) {
        deleteAtPage(&p->child, y);
    }
}

AddressMultiListTag searchMLTag(MultiListTag l, Tag x) {
    while (l != NULL && !isTagSama(l->info, x)) {
        l = l->next;
    }
    return l;
}

AddressMultiListTag searchMLTagByID(MultiListTag l, int id) {
    while (l != NULL && l->info.id != id) {
        l = l->next;
    }
    return l;
}

void deleteAtMLTag(MultiListTag *l, Tag x) {
    AddressMultiListTag prec = NULL;
    AddressMultiListTag p = *l;
    while (p != NULL && !isTagSama(p->info, x)) {
        prec = p;
        p = p->next;
    }
    if (p == NULL) return;

    if (prec == NULL) {
        *l = p->next;
    } else {
        prec->next = p->next;
    }
    deleteAllPage(&p->child);
    free(p);
}

void deleteAllMLTag(MultiListTag *l) {
    AddressMultiListTag p = *l;
    AddressMultiListTag next;
    while (p != NULL) {
        next = p->next;
        deleteAllPage(&p->child);
        free(p);
        p = next;
    }
    *l = NULL;
}