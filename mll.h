#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

// ===== Info element =====
struct infoParent {      // Pelanggan / pesanan
    string namaPelanggan;
    int nomorMeja;
    int totalBayar;      // dihitung otomatis dari relasi
};

struct infoChild {       // Menu
    string namaMenu;
    string kategoriMenu;
    int harga;
};

struct infoRelasi {      // Menu yang dipesan pelanggan
    int jumlah;
    int subtotal;
};

// ===== Pointer dan element =====
typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;
typedef struct elmRelasi *adrRelasi;

struct elmChild {
    infoChild info;
    adrChild next;
};

struct elmRelasi {
    infoRelasi info;
    adrChild child;      // menunjuk ke menu
    adrRelasi next;
};

struct elmParent {
    infoParent info;
    adrRelasi firstRelasi;   // list relasi milik parent (Tipe A)
    adrParent next;
};

struct ListParent { adrParent first; };
struct ListChild { adrChild first; };

// ===== Fungsi =====
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);

// (a)(b)(c) Insert
void insertLastParent(ListParent &LP, string nama, int meja);
void insertLastChild(ListChild &LC, string nama, string kategori, int harga);
void insertRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                    string namaMenu, int jumlah);

// (g)(h)(i) Find
adrParent findParent(ListParent LP, string nama);
adrChild findChild(ListChild LC, string nama);
adrRelasi findRelation(adrParent P, adrChild C);

// (j)(k) Show
void showAllParent(ListParent LP);
void showAllChild(ListChild LC);

#endif
