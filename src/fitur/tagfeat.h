#ifndef TAGFEAT_H
#define TAGFEAT_H
#include <stdbool.h>
#include "jurnal.h"

void CMDTagAdd(Jurnal *J);
void CMDTagDelete(Jurnal *J);
void CMDTagList(Jurnal *J);
void CMDTag(Jurnal *J);
void CMDUntag(Jurnal *J);
void CMDPageTags(Jurnal *J);
void CMDTagPages(Jurnal *J);
bool TagTambahHalaman(Jurnal *J, int idHalaman); // tambah halaman baru ke multilist halaman 
void TagHapusHalaman(Jurnal *J, int idHalaman);  //hapus semua tag halaman dan hapus halaman dari multilist

#endif