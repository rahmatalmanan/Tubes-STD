#ifndef KOS_H_INCLUDED
#define KOS_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Tipe data informasi Parent (Gedung Kos)
struct infotypeParent {
    string idKos;
    string namaKos;
    string alamat;
    int jumlahLantai;
};

// Tipe data informasi Child (Kamar)
struct infotypeChild {
    string nomorKamar;
    string namaPenyewa;
    int lantai;
    int hargaSewa;
    string statusKamar; // "Kosong" atau "Terisi"
};

// Pointer untuk elemen Parent dan Child
typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;

// Struktur elemen Child (Kamar)
struct elmChild {
    infotypeChild info;
    adrChild next;
};

// Struktur elemen Parent (Gedung Kos)
struct elmParent {
    infotypeParent info;
    adrParent next;
    adrChild firstChild;
};

// Struktur List Utama (Parent List)
struct ListKos {
    adrParent first;
};

// === INISIALISASI LIST ===
void createList(ListKos &L);

// === OPERASI WAJIB PARENT LIST (GEDUNG KOS) ===
adrParent createParent(string idKos, string namaKos, string alamat, int jumlahLantai);
bool insertParent(ListKos &L, adrParent P);
adrParent findParent(ListKos L, string idKos);
bool deleteParent(ListKos &L, string idKos);
void printParent(ListKos L);

// === OPERASI WAJIB CHILD LIST (KAMAR) ===
adrChild createChild(string nomorKamar, string namaPenyewa, int lantai, int hargaSewa, string statusKamar);
bool insertChild(adrParent P, adrChild C);
adrChild findChild(adrParent P, string nomorKamar);
bool deleteChild(adrParent P, string nomorKamar);
void printChild(adrParent P);

// === OPERASI WAJIB KESELURUHAN ===
void printAll(ListKos L);

// === FITUR TAMBAHAN ===
void cariKamarKosong(adrParent P);
void cariKamarTerisi(adrParent P);
void filterKamarByLantai(adrParent P, int lantai);
int hitungKamarKosong(adrParent P);
int hitungKamarTerisi(adrParent P);
bool updateStatusKamar(adrParent P, string nomorKamar, string statusBaru, string namaPenyewaBaru);

// === DATA UJI OTOMATIS ===
void loadDataDummy(ListKos &L);

#endif // KOS_H_INCLUDED
