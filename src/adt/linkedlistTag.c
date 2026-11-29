#include <stdlib.h>
#include "linkedlistTag.h"

void createListTag(LinkedlistTag *l) {
    *l = NULL;
}

int lengthListTag(LinkedlistTag l) {
    int n = 0;
    while (l != NULL) {
        n++;
        l = l->next;
    }
    return n;
}

AddresslistTag newNodeTag(Tag x) {
    AddresslistTag p = (AddresslistTag) malloc(sizeof(Nodetag));
    if (p != NULL) {
        p->info = x;
        p->next = NULL;
    }
    return p;
}

bool insertSortedTag(LinkedlistTag *l, Tag x) {
    AddresslistTag baru = newNodeTag(x);
    AddresslistTag prec = NULL;
    AddresslistTag p = *l;
    if (baru == NULL) return false;
    while (p != NULL && !isBeforeTag(x, p->info)) {
        prec = p;
        p = p->next;
    }
    baru->next = p;
    if (prec == NULL) {
        *l = baru;
    } else {
        prec->next = baru;
    }
    return true;
}

AddresslistTag searchTag(LinkedlistTag l, Tag x) {
    while (l != NULL && !isTagSama(l->info, x)) {
        l = l->next;
    }
    return l;
}

void deleteLastTag(LinkedlistTag *l) {
    AddresslistTag prec = NULL;
    AddresslistTag p = *l;
    if (p == NULL) return;
    while (p->next != NULL) {
        prec = p;
        p = p->next;
    }
    if (prec == NULL) {
        *l = NULL;
    } else {
        prec->next = NULL;
    }
    free(p);
}

void deleteAtTag(LinkedlistTag *l, Tag x) {
    AddresslistTag prec = NULL;
    AddresslistTag p = *l;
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
    free(p);
}

void deleteAllTag(LinkedlistTag *l) {
    AddresslistTag p = *l;
    AddresslistTag next;

    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    *l = NULL;
}