#include <stdio.h>
#include "page.h"
#include "block_cmd.h"
#include "tagfeat.h"
#include "linkbacklink.h"

static int NomorHalaman(const TreeNode *p) {
    int nomor = 0;

    KataKeID(&p->pageId, 'P', &nomor);
    return nomor;
}

static bool PasangIndeks(Jurnal *J, int nomor, const Kata *judul) {
    if (TagTambahHalaman(J, nomor) && LinkTambahHalaman(J, nomor) &&
        TrieTambah(&J->trieHalaman, judul->tab, nomor)) {
        return true;
    }
    TrieHapus(&J->trieHalaman, judul->tab, nomor); 
    LinkHapusHalaman(J, nomor);
    TagHapusHalaman(J, nomor);
    return false;
}

static void LepasIndeksSubtree(Jurnal *J, AddressPage node) {
    AddressPage anak;

    TrieHapus(&J->trieHalaman, node->title.tab, NomorHalaman(node));
    TagHapusHalaman(J, NomorHalaman(node));
    LinkHapusHalaman(J, NomorHalaman(node));
    for (anak = node->firstChild; anak != NULL; anak = anak->nextSibling) {
        LepasIndeksSubtree(J, anak);
    }
}

static void LepasDariParent(AddressPage target) {
    AddressPage parent = target->parent;
    AddressPage prev;

    if (parent->firstChild == target) {
        parent->firstChild = target->nextSibling;
    } else {
        prev = findPrevSibling(parent->firstChild, target);
        if (prev != NULL) prev->nextSibling = target->nextSibling;
    }
    target->nextSibling = NULL;
}

static void SisipkanKeParent(AddressPage parent, AddressPage target) {
    int nomor = NomorHalaman(target);
    AddressPage cur;
    target->parent = parent;
    if (parent->firstChild == NULL || nomor < NomorHalaman(parent->firstChild)) {
        target->nextSibling = parent->firstChild;
        parent->firstChild = target;
        return;
    }
    cur = parent->firstChild;
    while (cur->nextSibling != NULL && NomorHalaman(cur->nextSibling) < nomor) {
        cur = cur->nextSibling;
    }
    target->nextSibling = cur->nextSibling;
    cur->nextSibling = target;
}

static void printPageTags(Jurnal *J, int nomor) {
    AddressMultiListPage p = searchMLPageByID(J->pageTags, nomor);
    AddresslistTag t;
    if (p == NULL || p->child == NULL) {
        printf("(kosong)");
        return;
    }
    for (t = p->child; t != NULL; t = t->next) {
        printf("%s%s", t->info.kata, t->next != NULL ? ", " : "");
    }
}

static void printLokasi(AddressPage node) {
    if (node == NULL) return;
    if (node->parent != NULL) {
        printLokasi(node->parent);
        printf(" / ");
    }
    printf("%s", node->title.tab);
}

static void printJalur(AddressPage node) {
    if (node == NULL) return;
    if (node->parent != NULL) {
        printJalur(node->parent);
        printf(" / ");
    }
    printf("%s %s", node->pageId.tab, node->title.tab);
}

bool PageAdd(Jurnal *J, Kata parentId, Kata title) {
    AddressPage parent, halaman;
    Kata id;
    char buf[16];
    int nomor;

    if (title.length < 1) {
        printf("Judul halaman minimal 1 karakter.\n");
        return false;
    }
    parent = findPage(J->root, parentId);
    if (parent == NULL) {
        printf("Halaman tidak dapat dibuat: parent %s tidak ditemukan.\n", parentId.tab);
        return false;
    }
    nomor = J->nextPageId;
    snprintf(buf, sizeof(buf), "P%d", nomor);
    KataDariC(&id, buf);
    halaman = createPage(id, title);
    if (halaman == NULL || !PasangIndeks(J, nomor, &title)) {
        deallocatePage(halaman);
        printf("Memori tidak cukup.\n");
        return false;
    }
    AmbilIDHalaman(J);

    // ID baru selalu paling besar, jadi cukup dipasang di ujung daftar anak.
    halaman->parent = parent;
    if (parent->firstChild == NULL) {
        parent->firstChild = halaman;
    } else {
        findLastSibling(parent->firstChild)->nextSibling = halaman;
    }
    TandaiUbah(J);
    printf("Halaman %s berhasil dibuat.\n", id.tab);
    return true;
}

bool PageTitle(Jurnal *J, Kata targetId, Kata newTitle) {
    AddressPage target;
    Kata lama;
    int nomor;
    if (newTitle.length < 1) {
        printf("Judul halaman minimal 1 karakter.\n");
        return false;
    }
    target = findPage(J->root, targetId);
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return false;
    }
    if (target == J->root) {
        printf("P0 (Workspace) tidak dapat diubah.\n");
        return false;
    }
    lama = target->title;
    nomor = NomorHalaman(target);
    TrieHapus(&J->trieHalaman, lama.tab, nomor);
    if (!TrieTambah(&J->trieHalaman, newTitle.tab, nomor)) {
        TrieTambah(&J->trieHalaman, lama.tab, nomor);
        printf("Memori tidak cukup.\n");
        return false;
    }
    target->title = newTitle;
    TandaiUbah(J);
    printf("Judul halaman %s berhasil diubah.\n", targetId.tab);
    return true;
}

void PageView(Jurnal *J, Kata targetId) {
    AddressPage target = findPage(J->root, targetId);
    AddressPage anak;
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return;
    }
    printf("[%s] %s\n", target->pageId.tab, target->title.tab);
    if (target->parent == NULL) {
        printf("Parent: -\n");
    } else {
        printf("Parent: %s\n", target->parent->pageId.tab);
    }
    printf("Lokasi: ");
    printLokasi(target);
    printf("\n");
    printf("Tag: ");
    printPageTags(J, NomorHalaman(target));
    printf("\n");
    printf("Blok:\n");
    CetakDaftarBlok(&target->blocks);

    if (target->firstChild == NULL) {
        printf("Subhalaman: (kosong)\n");
    } else {
        printf("Subhalaman:\n");
        for (anak = target->firstChild; anak != NULL; anak = anak->nextSibling) {
            printf("- [%s] %s\n", anak->pageId.tab, anak->title.tab);
        }
    }
}

void Tree(AddressPage root, Kata targetId) {
    AddressPage target = findPage(root, targetId);
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return;
    }
    printTree(target, 0);
    printf("\n");
}

void Path(AddressPage root, Kata targetId) {
    AddressPage target = findPage(root, targetId);
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return;
    }
    printJalur(target);
    printf("\n");
}

void PageStats(AddressPage root, Kata targetId) {
    AddressPage target = findPage(root, targetId);
    int jumlahHalaman;
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return;
    }
    jumlahHalaman = countPages(target);
    if (target == root) jumlahHalaman--;   // P0 bukan halaman

    printf("Halaman: %d\n", jumlahHalaman);
    printf("Blok: %d\n", countBlocks(target));
    printf("Checklist: %d; selesai: %d\n", countChecklists(target), countChecklistsDone(target));
    printf("Kedalaman: %d\n", getDepth(target));
}

bool PageMove(Jurnal *J, Kata targetId, Kata parentId) {
    AddressPage target = findPage(J->root, targetId);
    AddressPage newParent;
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return false;
    }
    if (target == J->root) {
        printf("Root tidak bisa dipindah.\n");
        return false;
    }
    newParent = findPage(J->root, parentId);
    if (newParent == NULL) {
        printf("Parent %s tidak dapat ditemukan.\n", parentId.tab);
        return false;
    }
    if (target == newParent) {
        printf("Parent baru tidak boleh sama dengan halaman.\n");
        return false;
    }
    if (isSubtree(target, newParent)) {
        printf("Pemindahan gagal: %s berada di dalam subtree %s.\n", parentId.tab, targetId.tab);
        return false;
    }
    if (target->parent == newParent) {
        printf("Halaman %s sudah berada di bawah %s.\n", targetId.tab, parentId.tab);
        return false;
    }
    LepasDariParent(target);
    SisipkanKeParent(newParent, target);
    TandaiUbah(J);
    printf("Halaman %s berhasil dipindahkan ke %s.\n", targetId.tab, parentId.tab);
    return true;
}

bool PageDelete(Jurnal *J, Kata targetId) {
    AddressPage target = findPage(J->root, targetId);
    int jumlahHalaman, jumlahBlok;
    if (target == NULL) {
        printf("Halaman %s tidak dapat ditemukan.\n", targetId.tab);
        return false;
    }
    if (target == J->root) {
        printf("Root tidak boleh dihapus.\n");
        return false;
    }
    LepasDariParent(target);
    jumlahHalaman = countPages(target);
    jumlahBlok = countBlocks(target);
    LepasIndeksSubtree(J, target);
    deleteSubtree(target);
    TandaiUbah(J);
    printf("%d halaman dan %d blok berhasil dihapus.\n", jumlahHalaman, jumlahBlok);
    return true;
}