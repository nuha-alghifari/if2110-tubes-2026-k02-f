#ifndef PAGE_H
#define PAGE_H
#include <stdbool.h>
#include "tree.h"
#include "kata.h"
#include "jurnal.h"

bool PageAdd(Jurnal *J, Kata parentId, Kata title);
bool PageTitle(Jurnal *J, Kata targetId, Kata newTitle);
void PageView(Jurnal *J, Kata targetId);
void Tree(AddressPage root, Kata targetId);
void Path(AddressPage root, Kata targetId);
void PageStats(AddressPage root, Kata targetId);
bool PageMove(Jurnal *J, Kata targetId, Kata parentId);
bool PageDelete(Jurnal *J, Kata targetId);

#endif