#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

/* ===== Info element ===== */
struct infoParent {          // Pelanggan / pesanan
    string namaPelanggan;
    int    nomorMeja;
    int    totalBayar;       // dihitung otomatis dari relasi
};

struct infoChild {           // Menu
    string namaMenu;
    string kategoriMenu;     // Makanan / Minuman / Dessert
    int    harga;
};

struct infoRelasi {          // Menu yang dipesan pelanggan
    int jumlah;
    int subtotal;
};

/* ===== Pointer & element ===== */
typedef struct elmParent *adrParent;
typedef struct elmChild  *adrChild;
typedef struct elmRelasi *adrRelasi;

struct elmChild {
    infoChild info;
    adrChild  next;
};

struct elmRelasi {
    infoRelasi info;
    adrChild   child;        // menunjuk ke menu
    adrRelasi  next;
};

struct elmParent {
    infoParent info;
    adrRelasi  firstRelasi;  // list relasi milik parent (Tipe A)
    adrParent  next;
};

struct ListParent { adrParent first; };
struct ListChild  { adrChild  first; };

/* ===== Fungsi ===== */
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);

// (a)(b)(c) Insert -> return true jika berhasil
bool insertLastParent(ListParent &LP, string nama, int meja);
bool insertLastChild(ListChild &LC, string nama, string kategori, int harga);
bool insertRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                    string namaMenu, int jumlah);

// (g)(h)(i) Find
adrParent findParent(ListParent LP, string nama);
adrChild  findChild(ListChild LC, string nama);
adrRelasi findRelation(adrParent P, adrChild C);

// (j)(k) Show
void showAllParent(ListParent LP);
void showAllChild(ListChild LC);

// (d)(e)(f) Delete -> return true jika ada yang terhapus
bool hapusRelasi(adrParent P, adrChild C);   // pembantu: hapus 1 relasi + kurangi total bayar
bool deleteParent(ListParent &LP, string nama);
bool deleteChild(ListParent &LP, ListChild &LC, string namaMenu);
bool deleteRelation(ListParent &LP, ListChild &LC, string namaPelanggan, string namaMenu);

// (l)(m)(o) Show berdasarkan relasi
void showChildOfParent(ListParent LP, string nama);
void showAllParentWithChild(ListParent LP);
void showParentOfChild(ListParent LP, ListChild LC, string namaMenu);

// (p)(q) Count
void countRelasiPerParent(ListParent LP);
int  countParentOfChild(ListParent LP, ListChild LC, string namaMenu);   // -1 jika menu tidak ada

void dealokasiSemua(ListParent &LP, ListChild &LC);

#endif
