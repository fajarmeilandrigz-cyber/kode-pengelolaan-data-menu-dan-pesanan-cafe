#include "mll.h"

void createListParent(ListParent &LP) { LP.first = NULL; }
void createListChild(ListChild &LC)   { LC.first = NULL; }

/* ---------- (g) findParent ---------- */
adrParent findParent(ListParent LP, string nama) {
    adrParent P = LP.first;
    while (P != NULL && P->info.namaPelanggan != nama) {
        P = P->next;
    }
    return P;
}

/* ---------- (h) findChild ---------- */
adrChild findChild(ListChild LC, string nama) {
    adrChild C = LC.first;
    while (C != NULL && C->info.namaMenu != nama) {
        C = C->next;
    }
    return C;
}

/* ---------- (i) findRelation ---------- */
adrRelasi findRelation(adrParent P, adrChild C) {
    if (P == NULL || C == NULL) return NULL;
    adrRelasi R = P->firstRelasi;
    while (R != NULL && R->child != C) {
        R = R->next;
    }
    return R;
}

/* ---------- (a) insertLastParent ---------- */
bool insertLastParent(ListParent &LP, string nama, int meja) {
    if (nama == "" || meja <= 0) return false;
    if (findParent(LP, nama) != NULL) return false;   // nama harus unik

    adrParent P = new elmParent;
    P->info.namaPelanggan = nama;
    P->info.nomorMeja = meja;
    P->info.totalBayar = 0;
    P->firstRelasi = NULL;
    P->next = NULL;

    if (LP.first == NULL) {
        LP.first = P;
    } else {
        adrParent Q = LP.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = P;
    }
    return true;
}

/* ---------- (b) insertLastChild ---------- */
bool insertLastChild(ListChild &LC, string nama, string kategori, int harga) {
    if (nama == "" || harga <= 0) return false;
    if (kategori != "Makanan" && kategori != "Minuman" && kategori != "Dessert")
        return false;
    if (findChild(LC, nama) != NULL) return false;    // nama menu harus unik

    adrChild C = new elmChild;
    C->info.namaMenu = nama;
    C->info.kategoriMenu = kategori;
    C->info.harga = harga;
    C->next = NULL;

    if (LC.first == NULL) {
        LC.first = C;
    } else {
        adrChild Q = LC.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = C;
    }
    return true;
}

/* ---------- (c) insertRelation ---------- */
bool insertRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                    string namaMenu, int jumlah) {
    adrParent P = findParent(LP, namaPelanggan);
    adrChild  C = findChild(LC, namaMenu);
    if (P == NULL || C == NULL || jumlah <= 0) return false;

    int tambah = jumlah * C->info.harga;
    adrRelasi R = findRelation(P, C);

    if (R != NULL) {                    // sudah pernah dipesan -> jumlah ditambah
        R->info.jumlah += jumlah;
        R->info.subtotal += tambah;
    } else {                            // belum ada -> buat node relasi baru
        R = new elmRelasi;
        R->info.jumlah = jumlah;
        R->info.subtotal = tambah;
        R->child = C;
        R->next = NULL;
        if (P->firstRelasi == NULL) {
            P->firstRelasi = R;
        } else {
            adrRelasi Q = P->firstRelasi;
            while (Q->next != NULL) Q = Q->next;
            Q->next = R;
        }
    }
    P->info.totalBayar += tambah;       // update total bayar pelanggan
    return true;
}

/* ---------- (j) showAllParent ---------- */
void showAllParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Data pelanggan masih kosong.\n";
        return;
    }
    cout << left << setw(18) << "Nama Pelanggan" << setw(8) << "Meja"
         << "Total Bayar\n";
    cout << string(38, '-') << "\n";
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        cout << left << setw(18) << P->info.namaPelanggan
             << setw(8) << P->info.nomorMeja
             << "Rp" << P->info.totalBayar << "\n";
    }
}

/* ---------- (k) showAllChild ---------- */
void showAllChild(ListChild LC) {
    if (LC.first == NULL) {
        cout << "Data menu masih kosong.\n";
        return;
    }
    cout << left << setw(20) << "Nama Menu" << setw(12) << "Kategori"
         << "Harga\n";
    cout << string(40, '-') << "\n";
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        cout << left << setw(20) << C->info.namaMenu
             << setw(12) << C->info.kategoriMenu
             << "Rp" << C->info.harga << "\n";
    }
}

/* ---------- pembantu: hapus satu relasi ---------- */
bool hapusRelasi(adrParent P, adrChild C) {
    adrRelasi R = P->firstRelasi, prev = NULL;
    while (R != NULL && R->child != C) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) return false;                 // relasi tidak ada

    P->info.totalBayar -= R->info.subtotal;      // total bayar dikurangi
    if (prev == NULL) P->firstRelasi = R->next;  // yang dihapus node pertama
    else prev->next = R->next;
    delete R;
    return true;
}

/* ---------- (d) deleteParent ---------- */
bool deleteParent(ListParent &LP, string nama) {
    adrParent P = LP.first, prev = NULL;
    while (P != NULL && P->info.namaPelanggan != nama) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;

    while (P->firstRelasi != NULL) {             // hapus semua relasi milik pelanggan
        adrRelasi R = P->firstRelasi;
        P->firstRelasi = R->next;
        delete R;
    }
    if (prev == NULL) LP.first = P->next;
    else prev->next = P->next;
    delete P;
    return true;
}

/* ---------- (e) deleteChild ---------- */
bool deleteChild(ListParent &LP, ListChild &LC, string namaMenu) {
    adrChild C = LC.first, prev = NULL;
    while (C != NULL && C->info.namaMenu != namaMenu) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) return false;

    // hapus dulu semua relasi yang menunjuk menu ini (supaya tidak dangling)
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        hapusRelasi(P, C);
    }
    if (prev == NULL) LC.first = C->next;
    else prev->next = C->next;
    delete C;
    return true;
}

/* ---------- (f) deleteRelation ---------- */
bool deleteRelation(ListParent &LP, ListChild &LC, string namaPelanggan, string namaMenu) {
    adrParent P = findParent(LP, namaPelanggan);
    adrChild  C = findChild(LC, namaMenu);
    if (P == NULL || C == NULL) return false;
    return hapusRelasi(P, C);
}

/* ---------- (l) showChildOfParent ---------- */
void showChildOfParent(ListParent LP, string nama) {
    adrParent P = findParent(LP, nama);
    if (P == NULL) {
        cout << "Pelanggan tidak ditemukan.\n";
        return;
    }
    if (P->firstRelasi == NULL) {
        cout << P->info.namaPelanggan << " belum memesan menu apa pun.\n";
        return;
    }
    cout << "Pesanan " << P->info.namaPelanggan << " (meja " << P->info.nomorMeja << ")\n";
    cout << left << setw(18) << "Menu" << setw(10) << "Kategori"
         << setw(10) << "Harga" << setw(8) << "Jumlah" << "Subtotal\n";
    cout << string(56, '-') << "\n";
    for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) {
        cout << left << setw(18) << R->child->info.namaMenu
             << setw(10) << R->child->info.kategoriMenu
             << setw(10) << R->child->info.harga
             << setw(8) << R->info.jumlah
             << "Rp" << R->info.subtotal << "\n";
    }
    cout << "Total bayar: Rp" << P->info.totalBayar << "\n";
}

/* ---------- (m) showAllParentWithChild ---------- */
void showAllParentWithChild(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Data pelanggan masih kosong.\n";
        return;
    }
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        cout << P->info.namaPelanggan << " | Meja " << P->info.nomorMeja
             << " | Total Rp" << P->info.totalBayar << "\n";
        if (P->firstRelasi == NULL) {
            cout << "   (belum memesan)\n";
        }
        for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) {
            cout << "   - " << R->child->info.namaMenu
                 << " (" << R->child->info.kategoriMenu << ") x" << R->info.jumlah
                 << " = Rp" << R->info.subtotal << "\n";
        }
    }
}

/* ---------- (o) showParentOfChild ---------- */
void showParentOfChild(ListParent LP, ListChild LC, string namaMenu) {
    adrChild C = findChild(LC, namaMenu);
    if (C == NULL) {
        cout << "Menu tidak ditemukan.\n";
        return;
    }
    int n = 0;
    cout << "Pelanggan yang memesan " << C->info.namaMenu << ":\n";
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        adrRelasi R = findRelation(P, C);
        if (R != NULL) {
            cout << "   - " << P->info.namaPelanggan << " (meja " << P->info.nomorMeja
                 << ") x" << R->info.jumlah << "\n";
            n++;
        }
    }
    if (n == 0) cout << "   Belum ada yang memesan menu ini.\n";
}

/* ---------- (p) countRelasiPerParent ---------- */
void countRelasiPerParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Data pelanggan masih kosong.\n";
        return;
    }
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        int n = 0;
        for (adrRelasi R = P->firstRelasi; R != NULL; R = R->next) n++;
        cout << left << setw(15) << P->info.namaPelanggan << ": " << n << " jenis menu\n";
    }
}

/* ---------- (q) countParentOfChild ---------- */
int countParentOfChild(ListParent LP, ListChild LC, string namaMenu) {
    adrChild C = findChild(LC, namaMenu);
    if (C == NULL) return -1;
    int n = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        if (findRelation(P, C) != NULL) n++;
    }
    return n;
}

/* ---------- Dealokasi ---------- */
void dealokasiSemua(ListParent &LP, ListChild &LC) {
    while (LP.first != NULL) {
        adrParent P = LP.first;
        LP.first = P->next;
        while (P->firstRelasi != NULL) {
            adrRelasi R = P->firstRelasi;
            P->firstRelasi = R->next;
            delete R;
        }
        delete P;
    }
    while (LC.first != NULL) {
        adrChild C = LC.first;
        LC.first = C->next;
        delete C;
    }
}

