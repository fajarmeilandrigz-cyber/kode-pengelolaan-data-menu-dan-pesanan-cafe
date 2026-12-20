#include "mll.h"
#include <limits>

string bacaString(string label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

int bacaInt(string label) {
    int x;
    cout << label;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Harus angka. " << label;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

void hasil(bool ok) {
    if (ok) cout << "[OK] Berhasil.\n";
    else    cout << "[GAGAL] Data tidak valid / nama sudah ada / data tidak ditemukan.\n";
}

void menuInsertParent(ListParent &LP) {
    string nama = bacaString("Nama pelanggan : ");
    int meja    = bacaInt("Nomor meja     : ");
    hasil(insertLastParent(LP, nama, meja));
}

void menuInsertChild(ListChild &LC) {
    string nama = bacaString("Nama menu : ");
    int k = bacaInt("Kategori (1=Makanan, 2=Minuman, 3=Dessert) : ");
    string kategori = "";
    if (k == 1) kategori = "Makanan";
    else if (k == 2) kategori = "Minuman";
    else if (k == 3) kategori = "Dessert";
    int harga = bacaInt("Harga : ");
    hasil(insertLastChild(LC, nama, kategori, harga));
}

void menuInsertRelation(ListParent &LP, ListChild &LC) {
    string p = bacaString("Nama pelanggan : ");
    string m = bacaString("Nama menu      : ");
    int jml  = bacaInt("Jumlah         : ");
    string catatan = bacaString("Catatan (boleh dikosongkan) : ");
    hasil(insertRelation(LP, LC, p, m, jml, catatan));
}

void menuFindParent(ListParent LP) {
    adrParent P = findParent(LP, bacaString("Nama pelanggan dicari : "));
    if (P == NULL) cout << "Pelanggan tidak ditemukan.\n";
    else cout << "Ditemukan: " << P->info.namaPelanggan << " | Meja "
              << P->info.nomorMeja << " | Total Rp" << P->info.totalBayar << "\n";
}

void menuFindChild(ListChild LC) {
    adrChild C = findChild(LC, bacaString("Nama menu dicari : "));
    if (C == NULL) cout << "Menu tidak ditemukan.\n";
    else cout << "Ditemukan: " << C->info.namaMenu << " | "
              << C->info.kategoriMenu << " | Rp" << C->info.harga << "\n";
}

void menuFindRelation(ListParent LP, ListChild LC) {
    adrParent P = findParent(LP, bacaString("Nama pelanggan : "));
    adrChild  C = findChild(LC, bacaString("Nama menu      : "));
    if (P == NULL || C == NULL) { cout << "Pelanggan atau menu tidak ditemukan.\n"; return; }
    adrRelasi R = findRelation(P, C);
    if (R == NULL)
        cout << P->info.namaPelanggan << " TIDAK memesan " << C->info.namaMenu << ".\n";
    else
        cout << P->info.namaPelanggan << " memesan " << C->info.namaMenu
             << " x" << R->info.jumlah << " (Rp" << R->info.subtotal << ")"
             << " | Catatan: " << (R->info.catatan.empty() ? "-" : R->info.catatan) << "\n";
}

void menuDeleteParent(ListParent &LP) {
    hasil(deleteParent(LP, bacaString("Nama pelanggan yang dihapus : ")));
}

void menuDeleteChild(ListParent &LP, ListChild &LC) {
    hasil(deleteChild(LP, LC, bacaString("Nama menu yang dihapus : ")));
}

void menuDeleteRelation(ListParent &LP, ListChild &LC) {
    string p = bacaString("Nama pelanggan : ");
    string m = bacaString("Nama menu yang dibatalkan : ");
    hasil(deleteRelation(LP, LC, p, m));
}

void menuCountParentOfChild(ListParent LP, ListChild LC) {
    string m = bacaString("Nama menu : ");
    int n = countParentOfChild(LP, LC, m);
    if (n < 0) cout << "Menu tidak ditemukan.\n";
    else cout << m << " dipesan oleh " << n << " pelanggan.\n";
}

void menuCountChildTanpaRelasi(ListParent LP, ListChild LC) {
    cout << "Menu yang belum pernah dipesan:\n";
    int n = countChildTanpaRelasi(LP, LC);
    if (n == 0) cout << "   (semua menu sudah pernah dipesan)\n";
    cout << "Jumlah: " << n << " menu\n";
}

void menuEditRelation(ListParent &LP, ListChild &LC) {
    string p = bacaString("Nama pelanggan : ");
    string lama = bacaString("Menu yang diganti : ");
    string baru = bacaString("Diganti dengan   : ");
    hasil(editRelation(LP, LC, p, lama, baru));
}

void isiDataContoh(ListParent &LP, ListChild &LC) {
    if (LP.first != NULL || LC.first != NULL) {
        cout << "Data contoh hanya dapat dimuat saat data masih kosong.\n";
        return;
    }

    
    insertLastChild(LC, "Americano", "Minuman", 22000);
    insertLastChild(LC, "Teh Tarik", "Minuman", 18000);
    insertLastChild(LC, "Air Mineral", "Minuman", 8000);
    insertLastChild(LC, "Nasi Goreng", "Makanan", 28000);
    insertLastChild(LC, "Ketoprak", "Makanan", 20000);
    insertLastChild(LC, "Ikan Bakar", "Makanan", 35000);
    insertLastChild(LC, "Es Krim", "Dessert", 15000);
    insertLastChild(LC, "Puding", "Dessert", 12000);
    insertLastChild(LC, "Brownies", "Dessert", 18000);

    
    insertLastParent(LP, "Rina", 3);
    insertLastParent(LP, "Budi", 5);
    insertLastParent(LP, "Sinta", 1);
    insertLastParent(LP, "Andi", 2);

    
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
    do {
        cout << "\n===== PENGELOLAAN MENU & PESANAN CAFE =====\n"
             << " 1. Insert Pelanggan (Parent)\n"
             << " 2. Insert Menu (Child)\n"
             << " 3. Insert Relasi (Pelanggan memesan Menu)\n"
             << " 4. Find Pelanggan\n"
             << " 5. Find Menu\n"
             << " 6. Find Relasi\n"
             << " 7. Show All Pelanggan\n"
             << " 8. Show All Menu\n"
             << " 9. Muat Data Contoh\n"
             << "10. Delete Pelanggan\n"
             << "11. Delete Menu\n"
             << "12. Delete Relasi (batalkan pesanan menu)\n"
             << "13. Show Menu yang dipesan 1 Pelanggan\n"
             << "14. Show Semua Pelanggan beserta Menunya\n"
             << "15. Show Pelanggan yang memesan 1 Menu\n"
             << "16. Hitung jumlah menu tiap Pelanggan\n"
             << "17. Hitung pelanggan pemesan 1 Menu\n"
             << "18. Show Semua Menu beserta Pelanggannya\n"
             << "19. Hitung Menu yang belum pernah dipesan\n"
             << "20. Edit Relasi (ganti menu pesanan pelanggan)\n"
             << " 0. Keluar\n";
        pilihan = bacaInt("Pilihan : ");
        switch (pilihan) {
            case 1: menuInsertParent(LP);       break;
            case 2: menuInsertChild(LC);        break;
            case 3: menuInsertRelation(LP, LC); break;
            case 4: menuFindParent(LP);         break;
            case 5: menuFindChild(LC);          break;
            case 6: menuFindRelation(LP, LC);   break;
            case 7: showAllParent(LP);          break;
            case 8: showAllChild(LC);           break;
            case 9: isiDataContoh(LP, LC);      break;
            case 10: menuDeleteParent(LP);      break;
            case 11: menuDeleteChild(LP, LC);   break;
            case 12: menuDeleteRelation(LP, LC); break;
            case 13: showChildOfParent(LP, bacaString("Nama pelanggan : ")); break;
            case 14: showAllParentWithChild(LP); break;
            case 15: showParentOfChild(LP, LC, bacaString("Nama menu : ")); break;
            case 16: countRelasiPerParent(LP);  break;
            case 17: menuCountParentOfChild(LP, LC); break;
            case 18: showAllChildWithParent(LC, LP); break;
            case 19: menuCountChildTanpaRelasi(LP, LC); break;
            case 20: menuEditRelation(LP, LC);  break;
            case 0: cout << "Terima kasih.\n";  break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    dealokasiSemua(LP, LC);
    return 0;
}
