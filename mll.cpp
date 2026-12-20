#include "mll.h"

void createListParent(ListParent &LP) { LP.first = NULL; }
void createListChild(ListChild &LC)   { LC.first = NULL; }


adrParent findParent(ListParent LP, string nama) {
    adrParent P = LP.first;
    while (P != NULL && P->info.namaPelanggan != nama) {
        P = P->next;
    }
    return P;
}


adrChild findChild(ListChild LC, string nama) {
    adrChild C = LC.first;
    while (C != NULL && C->info.namaMenu != nama) {
        C = C->next;
    }
    return C;
}


adrRelasi findRelation(adrParent P, adrChild C) {
    if (P == NULL || C == NULL) return NULL;
    adrRelasi R = P->firstRelasi;
    while (R != NULL && R->child != C) {
        R = R->next;
    }
    return R;
}


bool insertLastParent(ListParent &LP, string nama, int meja) {
    if (nama == "" || meja <= 0) return false;
    if (findParent(LP, nama) != NULL) return false;   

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


bool insertLastChild(ListChild &LC, string nama, string kategori, int harga) {
    if (nama == "" || harga <= 0) return false;
    if (kategori != "Makanan" && kategori != "Minuman" && kategori != "Dessert")
        return false;
    if (findChild(LC, nama) != NULL) return false;    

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


bool insertRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                    string namaMenu, int jumlah, string catatan) {
    adrParent P = findParent(LP, namaPelanggan);
    adrChild  C = findChild(LC, namaMenu);
    if (P == NULL || C == NULL || jumlah <= 0) return false;

    int tambah = jumlah * C->info.harga;
    adrRelasi R = findRelation(P, C);

    if (R != NULL) {                    
        R->info.jumlah += jumlah;
        R->info.subtotal += tambah;
        if (!catatan.empty()) {
            if (R->info.catatan.empty()) R->info.catatan = catatan;
            else if (R->info.catatan != catatan) R->info.catatan += "; " + catatan;
        }
    } else {                            
        R = new elmRelasi;
        R->info.jumlah = jumlah;
        R->info.subtotal = tambah;
        R->info.catatan = catatan;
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
    P->info.totalBayar += tambah;       
    return true;
}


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


bool hapusRelasi(adrParent P, adrChild C) {
    adrRelasi R = P->firstRelasi, prev = NULL;
    while (R != NULL && R->child != C) {
        prev = R;
        R = R->next;
    }
    if (R == NULL) return false;                 

    P->info.totalBayar -= R->info.subtotal;      
    if (prev == NULL) P->firstRelasi = R->next;  
    else prev->next = R->next;
    delete R;
    return true;
}


bool deleteParent(ListParent &LP, string nama) {
    adrParent P = LP.first, prev = NULL;
    while (P != NULL && P->info.namaPelanggan != nama) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;

    while (P->firstRelasi != NULL) {             
        adrRelasi R = P->firstRelasi;
        P->firstRelasi = R->next;
        delete R;
    }
    if (prev == NULL) LP.first = P->next;
    else prev->next = P->next;
    delete P;
    return true;
}


bool deleteChild(ListParent &LP, ListChild &LC, string namaMenu) {
    adrChild C = LC.first, prev = NULL;
    while (C != NULL && C->info.namaMenu != namaMenu) {
        prev = C;
        C = C->next;
    }
    if (C == NULL) return false;

    
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        hapusRelasi(P, C);
    }
    if (prev == NULL) LC.first = C->next;
    else prev->next = C->next;
    delete C;
    return true;
}


bool deleteRelation(ListParent &LP, ListChild &LC, string namaPelanggan, string namaMenu) {
    adrParent P = findParent(LP, namaPelanggan);
    adrChild  C = findChild(LC, namaMenu);
    if (P == NULL || C == NULL) return false;
    return hapusRelasi(P, C);
}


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
             << "Rp" << R->info.subtotal
             << " | Catatan: " << (R->info.catatan.empty() ? "-" : R->info.catatan) << "\n";
    }
    cout << "Total bayar: Rp" << P->info.totalBayar << "\n";
}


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
                 << " = Rp" << R->info.subtotal
                 << " | Catatan: " << (R->info.catatan.empty() ? "-" : R->info.catatan) << "\n";
        }
    }
}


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


int countParentOfChild(ListParent LP, ListChild LC, string namaMenu) {
    adrChild C = findChild(LC, namaMenu);
    if (C == NULL) return -1;
    int n = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        if (findRelation(P, C) != NULL) n++;
    }
    return n;
}


void showAllChildWithParent(ListChild LC, ListParent LP) {
    if (LC.first == NULL) {
        cout << "Data menu masih kosong.\n";
        return;
    }
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        cout << C->info.namaMenu << " (" << C->info.kategoriMenu
             << ") | Rp" << C->info.harga << "\n";
        int n = 0;
        for (adrParent P = LP.first; P != NULL; P = P->next) {
            adrRelasi R = findRelation(P, C);
            if (R != NULL) {
                cout << "   - " << P->info.namaPelanggan << " (meja " << P->info.nomorMeja
                     << ") x" << R->info.jumlah << " = Rp" << R->info.subtotal
                 << " | Catatan: " << (R->info.catatan.empty() ? "-" : R->info.catatan) << "\n";
                n++;
            }
        }
        if (n == 0) cout << "   (belum pernah dipesan)\n";
    }
}


int countChildTanpaRelasi(ListParent LP, ListChild LC) {
    int total = 0;
    for (adrChild C = LC.first; C != NULL; C = C->next) {
        bool dipesan = false;
        for (adrParent P = LP.first; P != NULL && !dipesan; P = P->next) {
            if (findRelation(P, C) != NULL) dipesan = true;
        }
        if (!dipesan) {
            cout << "   - " << C->info.namaMenu << "\n";
            total++;
        }
    }
    return total;
}


bool editRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                  string menuLama, string menuBaru) {
    adrParent P = findParent(LP, namaPelanggan);
    adrChild Clama = findChild(LC, menuLama);
    adrChild Cbaru = findChild(LC, menuBaru);

    if (P == NULL || Clama == NULL || Cbaru == NULL || Clama == Cbaru)
        return false;

    adrRelasi Rlama = findRelation(P, Clama);
    if (Rlama == NULL) return false;

    adrRelasi Rbaru = findRelation(P, Cbaru);
    int jumlahLama = Rlama->info.jumlah;
    int subtotalLama = Rlama->info.subtotal;
    int subtotalBaru = jumlahLama * Cbaru->info.harga;
    string catatanLama = Rlama->info.catatan;

    if (Rbaru != NULL) {
        Rbaru->info.jumlah += jumlahLama;
        Rbaru->info.subtotal += subtotalBaru;
        if (!catatanLama.empty()) {
            if (Rbaru->info.catatan.empty()) Rbaru->info.catatan = catatanLama;
            else if (Rbaru->info.catatan != catatanLama)
                Rbaru->info.catatan += "; " + catatanLama;
        }
        hapusRelasi(P, Clama);
        P->info.totalBayar += subtotalBaru;
    } else {
        Rlama->child = Cbaru;
        Rlama->info.subtotal = subtotalBaru;
        P->info.totalBayar = P->info.totalBayar - subtotalLama + subtotalBaru;
    }
    return true;
}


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

