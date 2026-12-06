#include "mll.h"

void createListParent(ListParent &LP) {
    LP.first = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

// ---------- (g) findParent ----------
adrParent findParent(ListParent LP, string nama) {
    adrParent P = LP.first;
    while (P != NULL && P->info.namaPelanggan != nama) {
        P = P->next;
    }
    return P;   // NULL kalau tidak ketemu
}

// ---------- (h) findChild ----------
adrChild findChild(ListChild LC, string nama) {
    adrChild C = LC.first;
    while (C != NULL && C->info.namaMenu != nama) {
        C = C->next;
    }
    return C;   // NULL kalau tidak ketemu
}

// ---------- (i) findRelation ----------
adrRelasi findRelation(adrParent P, adrChild C) {
    adrRelasi R = P->firstRelasi;
    while (R != NULL && R->child != C) {
        R = R->next;
    }
    return R;   // NULL kalau tidak ketemu
}

// ---------- (a) insertLastParent ----------
void insertLastParent(ListParent &LP, string nama, int meja) {
    if (meja <= 0) {
        cout << "[GAGAL] Nomor meja harus lebih dari 0.\n";
        return;
    }
    if (findParent(LP, nama) != NULL) {
        cout << "[GAGAL] Nama pelanggan sudah ada.\n";
        return;
    }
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
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "[OK] Pelanggan berhasil ditambahkan.\n";
}

// ---------- (b) insertLastChild ----------
void insertLastChild(ListChild &LC, string nama, string kategori, int harga) {
    if (kategori != "Makanan" && kategori != "Minuman" && kategori != "Dessert") {
        cout << "[GAGAL] Kategori harus Makanan, Minuman, atau Dessert.\n";
        return;
    }
    if (harga <= 0) {
        cout << "[GAGAL] Harga harus lebih dari 0.\n";
        return;
    }
    if (findChild(LC, nama) != NULL) {
        cout << "[GAGAL] Nama menu sudah ada.\n";
        return;
    }
    adrChild C = new elmChild;
    C->info.namaMenu = nama;
    C->info.kategoriMenu = kategori;
    C->info.harga = harga;
    C->next = NULL;

    if (LC.first == NULL) {
        LC.first = C;
    } else {
        adrChild Q = LC.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
    cout << "[OK] Menu berhasil ditambahkan.\n";
}

// ---------- (c) insertRelation ----------
void insertRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                    string namaMenu, int jumlah) {
    adrParent P = findParent(LP, namaPelanggan);
    adrChild C = findChild(LC, namaMenu);

    if (P == NULL || C == NULL) {
        cout << "[GAGAL] Pelanggan atau menu tidak ditemukan.\n";
        return;
    }
    if (jumlah <= 0) {
        cout << "[GAGAL] Jumlah harus lebih dari 0.\n";
        return;
    }

    int tambah = jumlah * C->info.harga;
    adrRelasi R = findRelation(P, C);

    if (R != NULL) {
        // menu sudah pernah dipesan -> jumlah dan subtotal ditambah
        R->info.jumlah = R->info.jumlah + jumlah;
        R->info.subtotal = R->info.subtotal + tambah;
    } else {
        // belum ada -> buat node relasi baru (insert last)
        R = new elmRelasi;
        R->info.jumlah = jumlah;
        R->info.subtotal = tambah;
        R->child = C;
        R->next = NULL;

        if (P->firstRelasi == NULL) {
            P->firstRelasi = R;
        } else {
            adrRelasi Q = P->firstRelasi;
            while (Q->next != NULL) {
                Q = Q->next;
            }
            Q->next = R;
        }
    }
    P->info.totalBayar = P->info.totalBayar + tambah;   // update total bayar
    cout << "[OK] Relasi berhasil ditambahkan.\n";
}

// ---------- (j) showAllParent ----------
void showAllParent(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Data pelanggan masih kosong.\n";
        return;
    }
    adrParent P = LP.first;
    while (P != NULL) {
        cout << P->info.namaPelanggan << " | Meja " << P->info.nomorMeja
             << " | Total Rp" << P->info.totalBayar << "\n";
        P = P->next;
    }
}

// ---------- (k) showAllChild ----------
void showAllChild(ListChild LC) {
    if (LC.first == NULL) {
        cout << "Data menu masih kosong.\n";
        return;
    }
    adrChild C = LC.first;
    while (C != NULL) {
        cout << C->info.namaMenu << " | " << C->info.kategoriMenu
             << " | Rp" << C->info.harga << "\n";
        C = C->next;
    }
}
