#include "mll.h"

// Membaca angka. Kalau yang diketik bukan angka, minta ulang.
int bacaAngka() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka, coba lagi : ";
    }
    cin.ignore(1000, '\n');
    return x;
}

void isiDataContoh(ListParent &LP, ListChild &LC) {
    if (LP.first != NULL || LC.first != NULL) {
        cout << "Data contoh hanya bisa dimuat saat list kosong.\n";
        return;
    }
    // Data menu
    insertLastChild(LC, "Americano", "Minuman", 22000);
    insertLastChild(LC, "Teh Tarik", "Minuman", 18000);
    insertLastChild(LC, "Air Mineral", "Minuman", 8000);
    insertLastChild(LC, "Nasi Goreng", "Makanan", 28000);
    insertLastChild(LC, "Ketoprak", "Makanan", 20000);
    insertLastChild(LC, "Ikan Bakar", "Makanan", 35000);
    insertLastChild(LC, "Es Krim", "Dessert", 15000);
    insertLastChild(LC, "Puding", "Dessert", 12000);
    insertLastChild(LC, "Brownies", "Dessert", 18000);
    // Data pelanggan
    insertLastParent(LP, "Rina", 3);
    insertLastParent(LP, "Budi", 5);
    insertLastParent(LP, "Sinta", 1);
    insertLastParent(LP, "Andi", 2);
    // Data relasi (pelanggan memesan menu)
    insertRelation(LP, LC, "Rina", "Nasi Goreng", 1);
    insertRelation(LP, LC, "Rina", "Americano", 2);
    insertRelation(LP, LC, "Budi", "Ketoprak", 1);
    insertRelation(LP, LC, "Budi", "Americano", 1);
    insertRelation(LP, LC, "Budi", "Es Krim", 1);
    insertRelation(LP, LC, "Sinta", "Ikan Bakar", 1);
    insertRelation(LP, LC, "Sinta", "Teh Tarik", 1);
    cout << "Data contoh dimuat.\n";
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan;
    string nama, namaMenu, kategori;
    int meja, harga, jumlah;

    do {
        cout << "\n===== PENGELOLAAN MENU & PESANAN CAFE =====\n";
        cout << " 1. Insert Pelanggan (Parent)\n";
        cout << " 2. Insert Menu (Child)\n";
        cout << " 3. Insert Relasi (Pelanggan memesan Menu)\n";
        cout << " 4. Find Pelanggan\n";
        cout << " 5. Find Menu\n";
        cout << " 6. Find Relasi\n";
        cout << " 7. Show All Pelanggan\n";
        cout << " 8. Show All Menu\n";
        cout << " 9. Muat Data Contoh\n";
        cout << " 0. Keluar\n";
        cout << "Pilihan : ";
        pilihan = bacaAngka();

        if (pilihan == 1) {
            cout << "Nama pelanggan : ";
            getline(cin, nama);
            cout << "Nomor meja : ";
            meja = bacaAngka();
            insertLastParent(LP, nama, meja);

        } else if (pilihan == 2) {
            cout << "Nama menu : ";
            getline(cin, namaMenu);
            cout << "Kategori (Makanan/Minuman/Dessert) : ";
            getline(cin, kategori);
            cout << "Harga : ";
            harga = bacaAngka();
            insertLastChild(LC, namaMenu, kategori, harga);

        } else if (pilihan == 3) {
            cout << "Nama pelanggan : ";
            getline(cin, nama);
            cout << "Nama menu : ";
            getline(cin, namaMenu);
            cout << "Jumlah : ";
            jumlah = bacaAngka();
            insertRelation(LP, LC, nama, namaMenu, jumlah);

        } else if (pilihan == 4) {
            cout << "Nama pelanggan dicari : ";
            getline(cin, nama);
            adrParent P = findParent(LP, nama);
            if (P == NULL) {
                cout << "Pelanggan tidak ditemukan.\n";
            } else {
                cout << "Ditemukan: " << P->info.namaPelanggan << " | Meja "
                     << P->info.nomorMeja << " | Total Rp" << P->info.totalBayar << "\n";
            }

        } else if (pilihan == 5) {
            cout << "Nama menu dicari : ";
            getline(cin, namaMenu);
            adrChild C = findChild(LC, namaMenu);
            if (C == NULL) {
                cout << "Menu tidak ditemukan.\n";
            } else {
                cout << "Ditemukan: " << C->info.namaMenu << " | "
                     << C->info.kategoriMenu << " | Rp" << C->info.harga << "\n";
            }

        } else if (pilihan == 6) {
            cout << "Nama pelanggan : ";
            getline(cin, nama);
            cout << "Nama menu : ";
            getline(cin, namaMenu);
            adrParent P = findParent(LP, nama);
            adrChild C = findChild(LC, namaMenu);
            if (P == NULL || C == NULL) {
                cout << "Pelanggan atau menu tidak ditemukan.\n";
            } else {
                adrRelasi R = findRelation(P, C);
                if (R == NULL) {
                    cout << nama << " TIDAK memesan " << namaMenu << ".\n";
                } else {
                    cout << nama << " memesan " << namaMenu << " x" << R->info.jumlah
                         << " (Rp" << R->info.subtotal << ")\n";
                }
            }

        } else if (pilihan == 7) {
            showAllParent(LP);
        } else if (pilihan == 8) {
            showAllChild(LC);
        } else if (pilihan == 9) {
            isiDataContoh(LP, LC);
        } else if (pilihan == 0) {
            cout << "Terima kasih.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }

    } while (pilihan != 0);

    return 0;
}
