#ifndef LINKBACKLINK_H
#define LINKBACKLINK_H
#include <stdbool.h>
#include "jurnal.h"

void CMDLink(Jurnal *j);
void CMDUnlink(Jurnal *j);
void CMDLinks(Jurnal *j);
void CMDBacklinks(Jurnal *j);
void CMDLinkPath(Jurnal *j);
bool LinkTambahHalaman(Jurnal *j, int idHalaman);   // tambah halaman baru ke graph 
void LinkHapusHalaman(Jurnal *j, int idHalaman);    // hapus halaman 

#endif