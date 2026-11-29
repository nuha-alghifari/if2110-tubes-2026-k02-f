#ifndef TAG_H
#define TAG_H
#include <stdbool.h>
#include "kata.h"

typedef struct tag {
    char kata[Max_Kata + 1]; // nama tag
    int length;// panjang nama
    int id; 
} Tag;

bool isTagValid(Tag t);
Tag copyKata(Kata k); //buat tag dari kata
bool isTagSama(Tag t1, Tag t2); // true kalo nama sama persis 
bool isBeforeTag(Tag t1, Tag t2); // true kalo t1 sebelum t2 namanya

#endif