#ifndef KOST_H_INCLUDED
#define KOST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct infotypeParent {
    string idKos;
    string namaKos;
    string alamat;
    int jumlahLantai;
};

struct infotypeChild {
    string nomorKamar;
    string namaPenyewa;
    int lantai;
    int hargaSewa;
    string statusKamar;
};

typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;

struct elmChild {
    infotypeChild info;
    adrChild next;
};

struct elmParent {
    infotypeParent info;
    adrParent next;
    adrChild firstChild;
};

struct ListKos {
    adrParent first;
};

void createList(ListKos &L);
bool isEmptyParent(ListKos L);
bool isEmptyChild(adrParent P);

adrParent createParent(string idKos, string namaKos, string alamat, int jumlahLantai);
void insertParent(ListKos &L, adrParent P);
adrParent findParent(ListKos L, string idKos);
void deleteParent(ListKos &L, string idKos);
void printParent(ListKos L);

adrChild createChild(string nomorKamar, string namaPenyewa, int lantai, int hargaSewa, string statusKamar);
void insertChild(adrParent P, adrChild C);
adrChild findChild(adrParent P, string nomorKamar);
void deleteChild(adrParent P, string nomorKamar);
void printChild(adrParent P);

void printAll(ListKos L);

void searchKamarKosong(adrParent P);
void searchKamarTerisi(adrParent P);
void filterKamarLantai(adrParent P, int lantai);
int countKamarKosong(adrParent P);
int countKamarTerisi(adrParent P);
void updateStatusKamar(adrParent P, string nomorKamar, string statusBaru, string namaPenyewaBaru);
void sortKamarByNamaPenyewa(adrParent P);
void searchByNamaPenyewa(ListKos L, string namaPenyewa);

void loadDataDummy(ListKos &L);

#endif
