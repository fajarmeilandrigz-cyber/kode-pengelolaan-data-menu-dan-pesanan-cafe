#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;


struct infoParent {          
    string namaPelanggan;
    int    nomorMeja;
    int    totalBayar;       
};

struct infoChild {           
    string namaMenu;
    string kategoriMenu;     
    int    harga;
};

struct infoRelasi {          
    int jumlah;
    int subtotal;
    string catatan;
};


typedef struct elmParent *adrParent;
typedef struct elmChild  *adrChild;
typedef struct elmRelasi *adrRelasi;

struct elmChild {
    infoChild info;
    adrChild  next;
};

struct elmRelasi {
    infoRelasi info;
    adrChild   child;        
    adrRelasi  next;
};

struct elmParent {
    infoParent info;
    adrRelasi  firstRelasi;  
    adrParent  next;
};

struct ListParent { adrParent first; };
struct ListChild  { adrChild  first; };


void createListParent(ListParent &LP);
void createListChild(ListChild &LC);


bool insertLastParent(ListParent &LP, string nama, int meja);
bool insertLastChild(ListChild &LC, string nama, string kategori, int harga);
bool insertRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                    string namaMenu, int jumlah, string catatan = "");


adrParent findParent(ListParent LP, string nama);
adrChild  findChild(ListChild LC, string nama);
adrRelasi findRelation(adrParent P, adrChild C);


void showAllParent(ListParent LP);
void showAllChild(ListChild LC);


bool hapusRelasi(adrParent P, adrChild C);   
bool deleteParent(ListParent &LP, string nama);
bool deleteChild(ListParent &LP, ListChild &LC, string namaMenu);
bool deleteRelation(ListParent &LP, ListChild &LC, string namaPelanggan, string namaMenu);


void showChildOfParent(ListParent LP, string nama);
void showAllParentWithChild(ListParent LP);
void showParentOfChild(ListParent LP, ListChild LC, string namaMenu);


void countRelasiPerParent(ListParent LP);
int  countParentOfChild(ListParent LP, ListChild LC, string namaMenu);   


void showAllChildWithParent(ListChild LC, ListParent LP);


int  countChildTanpaRelasi(ListParent LP, ListChild LC);


bool editRelation(ListParent &LP, ListChild &LC, string namaPelanggan,
                  string menuLama, string menuBaru);

void dealokasiSemua(ListParent &LP, ListChild &LC);

#endif
