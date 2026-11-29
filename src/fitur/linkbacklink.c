#include <stdio.h>
#include <stdlib.h>
#include "linkbacklink.h"
#include "input.h"
#include "queue.h"

static bool TanyaHalamanLink(Jurnal *j, const char *pertanyaan, int *id) {
    if (TanyaID(pertanyaan, 'P', id) != InputOK) return false;
    if (*id == 0) {
        printf("P0 (Workspace) bukan halaman, tidak dapat dipakai pada link.\n");
        return false;
    }
    if (CariHalamanJurnal(j, *id) == NULL || SearchVertexIdx(&j->linkKeluar, *id) == INVALID_IDX) {
        printf("Halaman P%d tidak ditemukan.\n", *id);
        return false;
    }
    return true;
}

static void CetakJudulHalaman(Jurnal *j, int id) {
    AddressPage h = CariHalamanJurnal(j, id);
    printf("P%d %s", id, h != NULL ? h->title.tab : "(tidak ditemukan)");
}

static void CetakDaftarHalaman(Jurnal *j, AddresslistPage p, const char *kosong) {
    if (p == NULL) {
        printf("%s\n", kosong);
        return;
    }
    for (; p != NULL; p = p->next) {   // sudah terurut menurut ID
        AddressPage h = CariHalamanJurnal(j, p->info);
        printf("[P%d] %s\n", p->info, h != NULL ? h->title.tab : "(tidak ditemukan)");
    }
}

bool LinkTambahHalaman(Jurnal *j, int idHalaman) {
    if (!insertVertex(&j->linkKeluar, idHalaman)) return false;
    if (!insertVertex(&j->linkMasuk, idHalaman)) {
        deleteVertex(&j->linkKeluar, idHalaman);
        return false;
    }
    return true;
}

void LinkHapusHalaman(Jurnal *j, int idHalaman) {
    deleteVertex(&j->linkKeluar, idHalaman);
    deleteVertex(&j->linkMasuk, idHalaman);
}

void CMDLink(Jurnal *j) {
    int a, b;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman sumber:", &a)) return;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman tujuan:", &b)) return;
    if (a == b) {
        printf("Halaman tidak dapat menautkan dirinya sendiri.\n");
        return;
    }
    if (isEdge(&j->linkKeluar, a, b)) {
        printf("Link P%d -> P%d sudah ada.\n", a, b);
        return;
    }
    if (!addEdge(&j->linkKeluar, a, b)) {
        printf("Memori tidak cukup.\n");
        return;
    }
    if (!addEdge(&j->linkMasuk, b, a)) {
        deleteEdge(&j->linkKeluar, a, b);
        printf("Memori tidak cukup.\n");
        return;
    }
    TandaiUbah(j);
    printf("Link berhasil ditambahkan.\n");
}

void CMDUnlink(Jurnal *j) {
    int a, b;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman sumber:", &a)) return;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman tujuan:", &b)) return;
    if (!isEdge(&j->linkKeluar, a, b)) {
        printf("Link P%d -> P%d tidak ditemukan.\n", a, b);
        return;
    }
    deleteEdge(&j->linkKeluar, a, b);
    deleteEdge(&j->linkMasuk, b, a);
    TandaiUbah(j);
    printf("Link berhasil dihapus.\n");
}

void CMDLinks(Jurnal *j) {
    int id;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman:", &id)) return;
    CetakDaftarHalaman(j, j->linkKeluar.node[SearchVertexIdx(&j->linkKeluar, id)].Edge,
                       "Belum ada halaman yang dirujuk.");
}

void CMDBacklinks(Jurnal *j) {
    int id;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman:", &id)) return;
    CetakDaftarHalaman(j, j->linkMasuk.node[SearchVertexIdx(&j->linkMasuk, id)].Edge,
                       "Belum ada halaman yang merujuk.");
}

static int CariJalurTerpendek(const Graph *g, int iSumber, int iTujuan, int *parent, bool *dikunjungi) {
    Queue q;
    int cur, i;
    int hasil = 0;
    AddresslistPage p;
    for (i = 0; i < g->length_vertex; i++) {
        dikunjungi[i] = false;
        parent[i] = INVALID_IDX;
    }
    CreateQueue(&q);
    dikunjungi[iSumber] = true;
    if (iSumber == iTujuan) return 1;
    if (!Enqueue(&q, iSumber)) return -1;
    while (hasil == 0 && Dequeue(&q, &cur)) {
        for (p = g->node[cur].Edge; p != NULL && hasil == 0; p = p->next) {
            int n = SearchVertexIdx(g, p->info);
            if (n == INVALID_IDX || dikunjungi[n]) continue;
            dikunjungi[n] = true;
            parent[n] = cur;
            if (n == iTujuan) {
                hasil = 1;
            } else if (!Enqueue(&q, n)) {
                hasil = -1;
            }
        }
    }
    DeleteAllQueue(&q);
    return hasil;
}

void CMDLinkPath(Jurnal *j) {
    const Graph *g = &j->linkKeluar;
    int sumber, tujuan, iSumber, iTujuan, n, status, panjang, k, cur;
    int *parent;
    int *jalur;
    bool *dikunjungi;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman sumber:", &sumber)) return;
    if (!TanyaHalamanLink(j, "Masukkan ID halaman tujuan:", &tujuan)) return;
    iSumber = SearchVertexIdx(g, sumber);
    iTujuan = SearchVertexIdx(g, tujuan);
    n = g->length_vertex;
    parent = (int *) malloc(sizeof(int) * n);
    jalur = (int *) malloc(sizeof(int) * n);
    dikunjungi = (bool *) malloc(sizeof(bool) * n);
    if (parent == NULL || jalur == NULL || dikunjungi == NULL) {
        printf("Memori tidak cukup.\n");
        free(parent);
        free(jalur);
        free(dikunjungi);
        return;
    }
    status = CariJalurTerpendek(g, iSumber, iTujuan, parent, dikunjungi);
    if (status < 0) {
        printf("Memori tidak cukup.\n");
    } else if (status == 0) {
        printf("Tidak ada jalur dari P%d ke P%d.\n", sumber, tujuan);
    } else {
        panjang = 0;
        for (cur = iTujuan; cur != INVALID_IDX; cur = parent[cur]) {
            jalur[panjang++] = cur;
        }
        for (k = panjang - 1; k >= 0; k--) {
            CetakJudulHalaman(j, g->node[jalur[k]].info);
            if (k > 0) printf(" -> ");
        }
        printf("\nPanjang: %d link\n", panjang - 1);
    }
    free(parent);
    free(jalur);
    free(dikunjungi);
}