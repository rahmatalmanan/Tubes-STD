#include "kost.h"


void createList(ListKos &L) {
    L.first = nullptr;
}

bool isEmptyParent(ListKos L) {
    return L.first == nullptr;
}

bool isEmptyChild(adrParent P) {
    return (P == nullptr || P->firstChild == nullptr);
}


adrParent createParent(string idKos, string namaKos, string alamat, int jumlahLantai) {
    adrParent P = new elmParent;
    P->info.idKos = idKos;
    P->info.namaKos = namaKos;
    P->info.alamat = alamat;
    P->info.jumlahLantai = jumlahLantai;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

adrParent findParent(ListKos L, string idKos) {
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->info.idKos == idKos) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void insertParent(ListKos &L, adrParent P) {
    if (P == nullptr) return;

    if (P->info.jumlahLantai < 1) {
        cout << "[Gagal] Jumlah lantai minimal harus 1.\n";
        delete P;
        return;
    }

    if (findParent(L, P->info.idKos) != nullptr) {
        cout << "[Gagal] ID Kos '" << P->info.idKos << "' sudah terdaftar.\n";
        delete P;
        return;
    }

    if (isEmptyParent(L)) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "[Sukses] Gedung kos '" << P->info.namaKos << "' berhasil ditambahkan.\n";
}

void deleteParent(ListKos &L, string idKos) {
    if (isEmptyParent(L)) {
        cout << "[Info] Daftar gedung kos masih kosong.\n";
        return;
    }

    adrParent P = L.first;
    adrParent prev = nullptr;

    while (P != nullptr && P->info.idKos != idKos) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        cout << "[Info] Gedung kos dengan ID '" << idKos << "' tidak ditemukan.\n";
        return;
    }

   adrChild C = P->firstChild;
    while (C != nullptr) {
        adrChild tempChild = C;
        C = C->next;
        delete tempChild;
    }
    P->firstChild = nullptr;

   if (prev == nullptr) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }

    cout << "[Sukses] Gedung kos '" << P->info.namaKos << "' beserta seluruh kamarnya berhasil dihapus.\n";
    delete P;
}

void printParent(ListKos L) {
    if (isEmptyParent(L)) {
        cout << "[Info] Belum ada data gedung kos yang tersimpan.\n";
        return;
    }

    cout << "\n--- DAFTAR GEDUNG KOS ---\n";
    adrParent P = L.first;
    int no = 1;
    while (P != nullptr) {
        cout << no++ << ". ID Kos        : " << P->info.idKos << endl;
        cout << "   Nama Kos      : " << P->info.namaKos << endl;
        cout << "   Alamat        : " << P->info.alamat << endl;
        cout << "   Jumlah Lantai : " << P->info.jumlahLantai << " lantai" << endl;
        cout << "-------------------------\n";
        P = P->next;
    }
}


adrChild createChild(string nomorKamar, string namaPenyewa, int lantai, int hargaSewa, string statusKamar) {
    adrChild C = new elmChild;
    C->info.nomorKamar = nomorKamar;
    C->info.namaPenyewa = namaPenyewa;
    C->info.lantai = lantai;
    C->info.hargaSewa = hargaSewa;
    C->info.statusKamar = statusKamar;
    C->next = nullptr;
    return C;
}

adrChild findChild(adrParent P, string nomorKamar) {
    if (isEmptyChild(P)) return nullptr;

    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.nomorKamar == nomorKamar) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) return;

    if (findChild(P, C->info.nomorKamar) != nullptr) {
        cout << "[Gagal] Kamar '" << C->info.nomorKamar << "' sudah ada di " << P->info.namaKos << ".\n";
        delete C;
        return;
    }

    if (C->info.lantai < 1 || C->info.lantai > P->info.jumlahLantai) {
        cout << "[Gagal] Lantai kamar tidak valid (harus antara 1 s.d. " << P->info.jumlahLantai << ").\n";
        delete C;
        return;
    }

    if (C->info.hargaSewa <= 0) {
        cout << "[Gagal] Harga sewa harus lebih besar dari 0.\n";
        delete C;
        return;
    }

    if (C->info.statusKamar != "Kosong" && C->info.statusKamar != "Terisi") {
        cout << "[Gagal] Status kamar hanya boleh 'Kosong' atau 'Terisi'.\n";
        delete C;
        return;
    }


    if (C->info.statusKamar == "Kosong") {
        C->info.namaPenyewa = "-";
    } else if (C->info.statusKamar == "Terisi" && (C->info.namaPenyewa == "" || C->info.namaPenyewa == "-")) {
        cout << "[Gagal] Kamar berstatus 'Terisi' wajib memiliki nama penyewa.\n";
        delete C;
        return;
    }


    if (isEmptyChild(P)) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
    cout << "[Sukses] Kamar " << C->info.nomorKamar << " berhasil ditambahkan ke " << P->info.namaKos << ".\n";
}

void deleteChild(adrParent P, string nomorKamar) {
    if (P == nullptr) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }
    if (isEmptyChild(P)) {
        cout << "[Info] Belum ada kamar di " << P->info.namaKos << ".\n";
        return;
    }

    adrChild C = P->firstChild;
    adrChild prev = nullptr;

    while (C != nullptr && C->info.nomorKamar != nomorKamar) {
        prev = C;
        C = C->next;
    }

    if (C == nullptr) {
        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
        return;
    }

    if (prev == nullptr) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }

    cout << "[Sukses] Kamar " << C->info.nomorKamar << " berhasil dihapus dari " << P->info.namaKos << ".\n";
    delete C;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Daftar Kamar di " << P->info.namaKos << " (" << P->info.idKos << ") ---\n";
    if (isEmptyChild(P)) {
        cout << "  (Belum ada kamar yang terdaftar pada gedung ini)\n";
        return;
    }

    adrChild C = P->firstChild;
    while (C != nullptr) {
        cout << "  - Kamar " << C->info.nomorKamar
             << " | Lantai " << C->info.lantai
             << " | Rp" << C->info.hargaSewa
             << " | Status: " << C->info.statusKamar
             << " | Penyewa: " << C->info.namaPenyewa << endl;
        C = C->next;
    }
}


void printAll(ListKos L) {
    if (isEmptyParent(L)) {
        cout << "\n[Info] Data kos masih kosong.\n";
        return;
    }

    cout << "\n--- DATA GEDUNG KOS & KAMAR ---\n";

    adrParent P = L.first;
    while (P != nullptr) {
        cout << "[GEDUNG] " << P->info.idKos << " - " << P->info.namaKos
             << " | Alamat: " << P->info.alamat
             << " | " << P->info.jumlahLantai << " Lantai\n";

        if (isEmptyChild(P)) {
            cout << "   -> (Belum ada kamar terdaftar)\n";
        } else {
            adrChild C = P->firstChild;
            while (C != nullptr) {
                cout << "   -> Kamar " << C->info.nomorKamar
                     << " (Lt." << C->info.lantai << ")"
                     << " | Rp" << C->info.hargaSewa
                     << " | " << C->info.statusKamar
                     << " | Penyewa: " << C->info.namaPenyewa << endl;
                C = C->next;
            }
        }
        cout << "-------------------------------\n";
        P = P->next;
    }
}


void searchKamarKosong(adrParent P) {
    if (P == nullptr) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Kamar KOSONG di " << P->info.namaKos << " ---\n";
    adrChild C = P->firstChild;
    int found = 0;

    while (C != nullptr) {
        if (C->info.statusKamar == "Kosong") {
            cout << "  - Kamar " << C->info.nomorKamar
                 << " | Lantai " << C->info.lantai
                 << " | Rp" << C->info.hargaSewa << endl;
            found = 1;
        }
        C = C->next;
    }

    if (found == 0) {
        cout << "  (Tidak ada kamar kosong di gedung ini)\n";
    }
}

void searchKamarTerisi(adrParent P) {
    if (P == nullptr) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    cout << "\n--- Kamar TERISI di " << P->info.namaKos << " ---\n";
    adrChild C = P->firstChild;
    int found = 0;

    while (C != nullptr) {
        if (C->info.statusKamar == "Terisi") {
            cout << "  - Kamar " << C->info.nomorKamar
                 << " | Lantai " << C->info.lantai
                 << " | Rp" << C->info.hargaSewa
                 << " | Penyewa: " << C->info.namaPenyewa << endl;
            found = 1;
        }
        C = C->next;
    }

    if (found == 0) {
        cout << "  (Belum ada kamar yang terisi di gedung ini)\n";
    }
}

void filterKamarLantai(adrParent P, int lantai) {
    if (P == nullptr) {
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
    int found = 0;

    while (C != nullptr) {
        if (C->info.lantai == lantai) {
            cout << "  - Kamar " << C->info.nomorKamar
                 << " | Rp" << C->info.hargaSewa
                 << " | Status: " << C->info.statusKamar
                 << " | Penyewa: " << C->info.namaPenyewa << endl;
            found = 1;
        }
        C = C->next;
    }

    if (found == 0) {
        cout << "  (Tidak ada data kamar pada lantai " << lantai << ")\n";
    }
}

int countKamarKosong(adrParent P) {
    if (isEmptyChild(P)) return 0;
    int count = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.statusKamar == "Kosong") {
            count++;
        }
        C = C->next;
    }
    return count;
}

int countKamarTerisi(adrParent P) {
    if (isEmptyChild(P)) return 0;
    int count = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.statusKamar == "Terisi") {
            count++;
        }
        C = C->next;
    }
    return count;
}

void updateStatusKamar(adrParent P, string nomorKamar, string statusBaru, string namaPenyewaBaru) {
    if (P == nullptr) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }

    adrChild C = findChild(P, nomorKamar);
    if (C == nullptr) {
        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
        return;
    }

    if (statusBaru != "Kosong" && statusBaru != "Terisi") {
        cout << "[Gagal] Status baru harus 'Kosong' atau 'Terisi'.\n";
        return;
    }

    if (statusBaru == "Terisi" && (namaPenyewaBaru == "" || namaPenyewaBaru == "-")) {
        cout << "[Gagal] Nama penyewa wajib diisi jika status diubah menjadi 'Terisi'.\n";
        return;
    }

    C->info.statusKamar = statusBaru;
    if (statusBaru == "Kosong") {
        C->info.namaPenyewa = "-";
    } else {
        C->info.namaPenyewa = namaPenyewaBaru;
    }
    cout << "[Sukses] Status kamar " << C->info.nomorKamar << " berhasil diperbarui menjadi '" << statusBaru << "'.\n";
}

void sortKamarByNamaPenyewa(adrParent P) {
    if (P == nullptr) {
        cout << "[Info] Gedung kos tidak ditemukan.\n";
        return;
    }
    if (isEmptyChild(P)) {
        cout << "[Info] Belum ada kamar di " << P->info.namaKos << ".\n";
        return;
    }

    adrChild Q = P->firstChild;
    while (Q != nullptr) {
        adrChild R = Q->next;
        while (R != nullptr) {
            int perluTukar = 0;

            if (Q->info.namaPenyewa == "-" && R->info.namaPenyewa != "-") {
                perluTukar = 1;
            } else if (Q->info.namaPenyewa != "-" && R->info.namaPenyewa != "-" && Q->info.namaPenyewa > R->info.namaPenyewa) {
                perluTukar = 1;
            }

            if (perluTukar == 1) {
                infotypeChild temp = Q->info;
                Q->info = R->info;
                R->info = temp;
            }
            R = R->next;
        }
        Q = Q->next;
    }

    cout << "[Sukses] Kamar di " << P->info.namaKos << " berhasil diurutkan berdasarkan nama penyewa (A-Z).\n";
    printChild(P);
}

string keHurufKecil(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            teks[i] = teks[i] + 32;
        }
    }
    return teks;
}

void searchByNamaPenyewa(ListKos L, string namaPenyewa) {
    if (isEmptyParent(L)) {
        cout << "[Info] Data gedung kos masih kosong.\n";
        return;
    }

    cout << "\n--- Hasil Pencarian Penyewa: " << namaPenyewa << " ---\n";
    string target = keHurufKecil(namaPenyewa);
    adrParent P = L.first;
    int found = 0;

    while (P != nullptr) {
        adrChild C = P->firstChild;
        while (C != nullptr) {
            if (C->info.statusKamar == "Terisi" && keHurufKecil(C->info.namaPenyewa) == target) {
                cout << "  - Gedung Kos  : " << P->info.namaKos << " (" << P->info.idKos << ")\n";
                cout << "    Nomor Kamar : " << C->info.nomorKamar << " (Lantai " << C->info.lantai << ")\n";
                cout << "    Nama Penyewa: " << C->info.namaPenyewa << endl;
                cout << "    Harga Sewa  : Rp" << C->info.hargaSewa << endl;
                cout << "    Status      : " << C->info.statusKamar << endl;
                cout << "  -----------------------------------\n";
                found = 1;
            }
            C = C->next;
        }
        P = P->next;
    }

    if (found == 0) {
        cout << "  [Info] Penyewa dengan nama '" << namaPenyewa << "' tidak ditemukan.\n";
    }
}


void loadDataDummy(ListKos &L) {
    adrParent p1 = createParent("K001", "Kos_Melati", "Jl_Sukabirus_12", 3);
    adrParent p2 = createParent("K002", "Kos_Mawar", "Jl_Sukapura_8", 2);
    adrParent p3 = createParent("K003", "Kos_Anggrek", "Jl_Bojongsoang_25", 4);

    L.first = p1;
    p1->next = p2;
    p2->next = p3;

    adrChild c1 = createChild("101", "Budi", 1, 800000, "Terisi");
    adrChild c2 = createChild("201", "Andi", 2, 850000, "Terisi");
    adrChild c3 = createChild("202", "-", 2, 850000, "Kosong");
    p1->firstChild = c1;
    c1->next = c2;
    c2->next = c3;

    adrChild c4 = createChild("101", "Siti", 1, 750000, "Terisi");
    adrChild c5 = createChild("201", "-", 2, 800000, "Kosong");
    p2->firstChild = c4;
    c4->next = c5;

    adrChild c6 = createChild("301", "Rina", 3, 950000, "Terisi");
    p3->firstChild = c6;
}
