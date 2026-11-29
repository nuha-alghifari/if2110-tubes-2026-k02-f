#include <stdlib.h>
#include "linkedlistPage.h"

void createListPage(LinkedlistPage *l) {
    *l = NULL;
}

int lengthListPage(LinkedlistPage l) {
    int n = 0;
    while (l != NULL) {
        n++;
        l = l->next;
    }
    return n;
}

AddresslistPage newNodePage(int x) {
    AddresslistPage p = (AddresslistPage) malloc(sizeof(Nodepage));
    if (p != NULL) {
        p->info = x;
        p->next = NULL;
    }
    return p;
}

bool insertSortedPage(LinkedlistPage *l, int x) {
    AddresslistPage baru = newNodePage(x);
    AddresslistPage prec = NULL;
    AddresslistPage p = *l;
    if (baru == NULL) return false;
    while (p != NULL && !isBeforePage(x, p->info)) {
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

AddresslistPage searchPage(LinkedlistPage l, int x) {
    while (l != NULL && l->info != x) {
        l = l->next;
    }
    return l;
}

void deleteLastPage(LinkedlistPage *l) {
    AddresslistPage prec = NULL;
    AddresslistPage p = *l;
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

void deleteAtPage(LinkedlistPage *l, int x) {
    AddresslistPage prec = NULL;
    AddresslistPage p = *l;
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
    free(p);
}

void deleteAllPage(LinkedlistPage *l) {
    AddresslistPage p = *l;
    AddresslistPage next;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    *l = NULL;
}

bool isBeforePage(int p1, int p2) {
    return p1 < p2;
}
