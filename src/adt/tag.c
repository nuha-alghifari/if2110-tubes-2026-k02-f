#include "tag.h"

bool isTagValid(Tag t) {
    int i;
    if (t.length <= 0) return false;
    for (i = 0; i < t.length; i++) {
        char c = t.kata[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_';
        if (!ok) return false;
    }
    return true;
}

Tag copyKata(Kata k) {
    Tag t;
    int i;
    for (i = 0; i < k.length; i++) {
        t.kata[i] = k.tab[i];
    }
    t.kata[k.length] = '\0';
    t.length = k.length;
    t.id = 0;
    return t;
}

bool isTagSama(Tag t1, Tag t2) {
    int i;
    if (t1.length != t2.length) return false;
    for (i = 0; i < t1.length; i++) {
        if (t1.kata[i] != t2.kata[i]) return false;
    }
    return true;
}

bool isBeforeTag(Tag t1, Tag t2) {
    int i = 0;
    while (i < t1.length && i < t2.length && t1.kata[i] == t2.kata[i]) {
        i++;
    }
    if (i < t1.length && i < t2.length) {
        return t1.kata[i] < t2.kata[i];
    }
    return t1.length < t2.length;   // salah satu habis: yang lebih pendek duluan
}