#include "kost.h"
#include <iostream>

using namespace std;

void createList(ListKos &L) {
    L.first = NULL;
}

// ==========================================
// OPERASI WAJIB PARENT LIST (GEDUNG KOS)
// ==========================================

adrParent createParent(string idKos, string namaKos, string alamat, int jumlahLantai) {
    adrParent P = new elmParent;
    P->info.idKos = idKos;
    P->info.namaKos = namaKos;
    P->info.alamat = alamat;
    P->info.jumlahLantai = jumlahLantai;
    P->next = NULL;
    P->firstChild = NULL;
    return P;
}

adrParent findParent(ListKos L, string idKos) {
    adrParent P = L.first;
    while (P != NULL) {
        if (P->info.idKos == idKos) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

bool insertParent(ListKos &L, adrParent P) {
    if (P == NULL) return false;

    // Validasi 1: jumlahLantai minimal 1
    if (P->info.jumlahLantai < 1) {
        cout << "[Gagal] Jumlah lantai minimal harus 1.\n";
        delete P;
        return false;
    }

    // Validasi 2: idKos tidak boleh duplikat
    if (findParent(L, P->info.idKos) != NULL) {
        cout << "[Gagal] ID Kos '" << P->info.idKos << "' sudah terdaftar.\n";
        delete P;
        return false;
    }

    // Insert Last ke Parent List
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool deleteParent(ListKos &L, string idKos) {
    if (L.first == NULL) {
        cout << "[Info] Daftar gedung kos masih kosong.\n";
        return false;
    }

    adrParent P = L.first;
    adrParent prev = NULL;

    while (P != NULL && P->info.idKos != idKos) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "[Info] Gedung kos dengan ID '" << idKos << "' tidak ditemukan.\n";
        return false;
    }

    // Hapus seluruh Child (Kamar) milik gedung ini terlebih dahulu
    adrChild C = P->firstChild;
    while (C != NULL) {
        adrChild tempChild = C;
        C = C->next;
        delete tempChild;
    }
    P->firstChild = NULL;

    // Lepaskan elemen Parent dari Parent List
    if (prev == NULL) {
        // Elemen pertama
        L.first = P->next;
    } else {
        // Elemen tengah atau terakhir
        prev->next = P->next;
    }

    delete P;
    return true;
}

void printParent(ListKos L) {
    if (L.first == NULL) {
        cout << "[Info] Belum ada data gedung kos yang tersimpan.\n";
        return;
    }

    cout << "\n================ DAFTAR GEDUNG KOS ================\n";
    adrParent P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no++ << ". ID Kos        : " << P->info.idKos << endl;
        cout << "   Nama Kos      : " << P->info.namaKos << endl;
        cout << "   Alamat        : " << P->info.alamat << endl;
        cout << "   Jumlah Lantai : " << P->info.jumlahLantai << " lantai" << endl;
        cout << "---------------------------------------------------\n";
        P = P->next;
    }
}

// ==========================================
// OPERASI WAJIB CHILD LIST (KAMAR)
// ==========================================

adrChild createChild(string nomorKamar, string namaPenyewa, int lantai, int hargaSewa, string statusKamar) {
    adrChild C = new elmChild;
    C->info.nomorKamar = nomorKamar;
    C->info.namaPenyewa = namaPenyewa;
    C->info.lantai = lantai;
    C->info.hargaSewa = hargaSewa;
    C->info.statusKamar = statusKamar;
    C->next = NULL;
    return C;
}

adrChild findChild(adrParent P, string nomorKamar) {
    if (P == NULL) return NULL;

    adrChild C = P->firstChild;
    while (C != NULL) {
        if (C->info.nomorKamar == nomorKamar) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

bool insertChild(adrParent P, adrChild C) {
    if (P == NULL || C == NULL) return false;

    // Validasi 1: nomorKamar tidak boleh duplikat dalam gedung yang sama
    if (findChild(P, C->info.nomorKamar) != NULL) {
        cout << "[Gagal] Kamar '" << C->info.nomorKamar << "' sudah ada di " << P->info.namaKos << ".\n";
        delete C;
        return false;
    }

    // Validasi 2: lantai kamar harus antara 1 s.d. jumlahLantai gedung
    if (C->info.lantai < 1 || C->info.lantai > P->info.jumlahLantai) {
        cout << "[Gagal] Lantai kamar tidak valid (harus antara 1 s.d. " << P->info.jumlahLantai << ").\n";
        delete C;
        return false;
    }

    // Validasi 3: hargaSewa harus > 0
    if (C->info.hargaSewa <= 0) {
        cout << "[Gagal] Harga sewa harus lebih besar dari 0.\n";
        delete C;
        return false;
    }

    // Validasi 4: statusKamar hanya boleh "Kosong" atau "Terisi"
    if (C->info.statusKamar != "Kosong" && C->info.statusKamar != "Terisi") {
        cout << "[Gagal] Status kamar hanya boleh 'Kosong' atau 'Terisi'.\n";
        delete C;
        return false;
    }

    // Validasi 5: konsistensi namaPenyewa dengan statusKamar
    if (C->info.statusKamar == "Kosong") {
        C->info.namaPenyewa = "-";
    } else if (C->info.statusKamar == "Terisi" && (C->info.namaPenyewa == "" || C->info.namaPenyewa == "-")) {
        cout << "[Gagal] Kamar berstatus 'Terisi' wajib memiliki nama penyewa.\n";
        delete C;
        return false;
    }

    // Insert Last ke Child List milik Parent P
    if (P->firstChild == NULL) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = C;
    }
    return true;
}

bool deleteChild(adrParent P, string nomorKamar) {
    if (P == NULL) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return false;
    }
    if (P->firstChild == NULL) {
        cout << "[Info] Belum ada kamar di " << P->info.namaKos << ".\n";
        return false;
    }

    adrChild C = P->firstChild;
    adrChild prev = NULL;

    while (C != NULL && C->info.nomorKamar != nomorKamar) {
        prev = C;
        C = C->next;
    }

    if (C == NULL) {
        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
        return false;
    }

    if (prev == NULL) {
        // Elemen pertama
        P->firstChild = C->next;
    } else {
        // Elemen tengah atau terakhir
        prev->next = C->next;
    }

    delete C;
    return true;
}

void printChild(adrParent P) {
    if (P == NULL) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Daftar Kamar di " << P->info.namaKos << " (" << P->info.idKos << ") ---\n";
    if (P->firstChild == NULL) {
        cout << "  (Belum ada kamar yang terdaftar pada gedung ini)\n";
        return;
    }

    adrChild C = P->firstChild;
    while (C != NULL) {
        cout << "  - Kamar " << C->info.nomorKamar
             << " | Lantai " << C->info.lantai
             << " | Rp" << C->info.hargaSewa
             << " | Status: " << C->info.statusKamar
             << " | Penyewa: " << C->info.namaPenyewa << endl;
        C = C->next;
    }
}

// ==========================================
// OPERASI WAJIB KESELURUHAN (PRINT ALL)
// ==========================================

void printAll(ListKos L) {
    if (L.first == NULL) {
        cout << "\n[Info] Data kos masih kosong.\n";
        return;
    }

    cout << "\n===========================================================\n";
    cout << "            SELURUH DATA GEDUNG KOS & KAMAR                \n";
    cout << "===========================================================\n";

    adrParent P = L.first;
    while (P != NULL) {
        cout << "[GEDUNG] " << P->info.idKos << " - " << P->info.namaKos
             << " | Alamat: " << P->info.alamat
             << " | " << P->info.jumlahLantai << " Lantai\n";

        if (P->firstChild == NULL) {
            cout << "   -> (Belum ada kamar terdaftar)\n";
        } else {
            adrChild C = P->firstChild;
            while (C != NULL) {
                cout << "   -> Kamar " << C->info.nomorKamar
                     << " (Lt." << C->info.lantai << ")"
                     << " | Rp" << C->info.hargaSewa
                     << " | " << C->info.statusKamar
                     << " | Penyewa: " << C->info.namaPenyewa << endl;
                C = C->next;
            }
        }
        cout << "-----------------------------------------------------------\n";
        P = P->next;
    }
}

// ==========================================
// FITUR TAMBAHAN
// ==========================================

void cariKamarKosong(adrParent P) {
    if (P == NULL) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Kamar KOSONG di " << P->info.namaKos << " ---\n";
    adrChild C = P->firstChild;
    bool ditemukan = false;

    while (C != NULL) {
        if (C->info.statusKamar == "Kosong") {
            cout << "  - Kamar " << C->info.nomorKamar
                 << " | Lantai " << C->info.lantai
                 << " | Rp" << C->info.hargaSewa << endl;
            ditemukan = true;
        }
        C = C->next;
    }

    if (!ditemukan) {
        cout << "  (Tidak ada kamar kosong di gedung ini)\n";
    }
}

void cariKamarTerisi(adrParent P) {
    if (P == NULL) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Kamar TERISI di " << P->info.namaKos << " ---\n";
    adrChild C = P->firstChild;
    bool ditemukan = false;

    while (C != NULL) {
        if (C->info.statusKamar == "Terisi") {
            cout << "  - Kamar " << C->info.nomorKamar
                 << " | Lantai " << C->info.lantai
                 << " | Rp" << C->info.hargaSewa
                 << " | Penyewa: " << C->info.namaPenyewa << endl;
            ditemukan = true;
        }
        C = C->next;
    }

    if (!ditemukan) {
        cout << "  (Belum ada kamar yang terisi di gedung ini)\n";
    }
}

void filterKamarByLantai(adrParent P, int lantai) {
    if (P == NULL) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }
    if (lantai < 1 || lantai > P->info.jumlahLantai) {
        cout << "[Gagal] Lantai " << lantai << " tidak tersedia di " << P->info.namaKos
             << " (maksimal lantai " << P->info.jumlahLantai << ").\n";
        return;
    }

    cout << "\n--- Kamar Lantai " << lantai << " di " << P->info.namaKos << " ---\n";
    adrChild C = P->firstChild;
    bool ditemukan = false;

    while (C != NULL) {
        if (C->info.lantai == lantai) {
            cout << "  - Kamar " << C->info.nomorKamar
                 << " | Rp" << C->info.hargaSewa
                 << " | Status: " << C->info.statusKamar
                 << " | Penyewa: " << C->info.namaPenyewa << endl;
            ditemukan = true;
        }
        C = C->next;
    }

    if (!ditemukan) {
        cout << "  (Tidak ada data kamar pada lantai " << lantai << ")\n";
    }
}

int hitungKamarKosong(adrParent P) {
    if (P == NULL) return 0;
    int jumlah = 0;
    adrChild C = P->firstChild;
    while (C != NULL) {
        if (C->info.statusKamar == "Kosong") {
            jumlah++;
        }
        C = C->next;
    }
    return jumlah;
}

int hitungKamarTerisi(adrParent P) {
    if (P == NULL) return 0;
    int jumlah = 0;
    adrChild C = P->firstChild;
    while (C != NULL) {
        if (C->info.statusKamar == "Terisi") {
            jumlah++;
        }
        C = C->next;
    }
    return jumlah;
}

bool updateStatusKamar(adrParent P, string nomorKamar, string statusBaru, string namaPenyewaBaru) {
    if (P == NULL) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return false;
    }

    adrChild C = findChild(P, nomorKamar);
    if (C == NULL) {
        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
        return false;
    }

    if (statusBaru != "Kosong" && statusBaru != "Terisi") {
        cout << "[Gagal] Status baru harus 'Kosong' atau 'Terisi'.\n";
        return false;
    }

    if (statusBaru == "Terisi" && (namaPenyewaBaru == "" || namaPenyewaBaru == "-")) {
        cout << "[Gagal] Nama penyewa wajib diisi jika status diubah menjadi 'Terisi'.\n";
        return false;
    }

    C->info.statusKamar = statusBaru;
    if (statusBaru == "Kosong") {
        C->info.namaPenyewa = "-";
    } else {
        C->info.namaPenyewa = namaPenyewaBaru;
    }
    return true;
}

// ==========================================
// DATA UJI OTOMATIS (3 PARENT & 6 CHILD)
// ==========================================

void loadDataDummy(ListKos &L) {
    adrParent p1 = createParent("K001", "Kos Melati", "Jl. Sukabirus No. 12, Bandung", 3);
    adrParent p2 = createParent("K002", "Kos Mawar", "Jl. Sukapura No. 8, Bandung", 2);
    adrParent p3 = createParent("K003", "Kos Anggrek", "Jl. Bojongsoang No. 25, Bandung", 4);

    if (insertParent(L, p1)) {
        insertChild(p1, createChild("101", "Budi", 1, 800000, "Terisi"));
        insertChild(p1, createChild("201", "Andi", 2, 850000, "Terisi"));
        insertChild(p1, createChild("202", "-", 2, 850000, "Kosong"));
    }

    if (insertParent(L, p2)) {
        insertChild(p2, createChild("101", "Siti", 1, 750000, "Terisi"));
        insertChild(p2, createChild("201", "-", 2, 800000, "Kosong"));
    }

    if (insertParent(L, p3)) {
        insertChild(p3, createChild("301", "Rina", 3, 950000, "Terisi"));
    }
}
