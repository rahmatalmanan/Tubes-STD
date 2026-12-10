#include <iostream>
#include <limits>
#include "kost.h"
using namespace std;

// Fungsi bantu agar input angka aman dari huruf (seperti "1o") dan tidak infinite loop
int inputInt(string prompt) {
    int nilai;
    while (true) {
        cout << prompt;
        cin >> nilai;
        if (cin.fail() || cin.peek() != '\n') {
            cout << "[Error] Input harus berupa angka bulat (tanpa huruf/spasi). Coba lagi.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return nilai;
        }
    }
}

// Fungsi bantu validasi ID Kos: 1 huruf kapital di awal + tepat 3 digit angka (contoh: K001)
string inputIdKos(string prompt) {
    string id;
    while (true) {
        cout << prompt;
        getline(cin, id);

        bool valid = true;
        if (id.length() != 4) {
            valid = false;
        } else if (id[0] < 'A' || id[0] > 'Z') {
            valid = false;
        } else {
            for (int i = 1; i < 4; i++) {
                if (id[i] < '0' || id[i] > '9') {
                    valid = false;
                    break;
                }
            }
        }

        if (valid) {
            return id;
        } else {
            cout << "[Error] Format ID Kos tidak valid! Gunakan 1 huruf kapital di awal diikuti tepat 3 digit angka (contoh: K001).\n";
        }
    }
}

void tampilkanMenu() {
    cout << "\n===================================================\n";
    cout << "      BOARDING HOUSE MANAGEMENT SYSTEM (MLL)       \n";
    cout << "===================================================\n";
    cout << "  1. Tambah Gedung Kos\n";
    cout << "  2. Cari Gedung Kos\n";
    cout << "  3. Hapus Gedung Kos\n";
    cout << "  4. Tampilkan Daftar Gedung Kos\n";
    cout << "  5. Tambah Kamar Gedung\n";
    cout << "  6. Cari Kamar di Gedung\n";
    cout << "  7. Hapus Kamar dari Gedung\n";
    cout << "  8. Tampilkan Kamar per Gedung\n";
    cout << "  9. Tampilkan Semua Data Gedung & Kamar\n";
    cout << " 10. Cari Kamar Kosong di Gedung\n";
    cout << " 11. Cari Kamar Terisi di Gedung\n";
    cout << " 12. Filter Kamar Berdasarkan Lantai\n";
    cout << " 13. Rekapitulasi Jumlah Kamar Kosong & Terisi\n";
    cout << " 14. Update Status Kamar (Masuk / Keluar Penyewa)\n";
    cout << "  0. Keluar\n";
    cout << "===================================================\n";
}

int main() {
    ListKos L;
    createList(L);
    loadDataDummy(L); // Data uji awal otomatis terisi

    int pilihan;
    string idKos, namaKos, alamat, nomorKamar, namaPenyewa, statusKamar;
    int jumlahLantai, lantai, hargaSewa, pilStatus;

    do {
        tampilkanMenu();
        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1: {
                cout << "\n--- Tambah Gedung Kos ---\n";
                idKos = inputIdKos("ID Kos (misal K001) : ");
                cout << "Nama Kos            : ";
                getline(cin >> ws, namaKos);
                cout << "Alamat              : ";
                getline(cin >> ws, alamat);
                jumlahLantai = inputInt("Jumlah Lantai       : ");

                adrParent P = createParent(idKos, namaKos, alamat, jumlahLantai);
                if (insertParent(L, P)) {
                    cout << "[Sukses] Gedung kos berhasil ditambahkan.\n";
                }
                break;
            }
            case 2: {
                cout << "\n--- Cari Gedung Kos ---\n";
                cout << "Masukkan ID Kos: ";
                cin >> idKos;

                adrParent P = findParent(L, idKos);
                if (P != NULL) {
                    cout << "[Ditemukan]\n";
                    cout << "ID Kos        : " << P->info.idKos << endl;
                    cout << "Nama Kos      : " << P->info.namaKos << endl;
                    cout << "Alamat        : " << P->info.alamat << endl;
                    cout << "Jumlah Lantai : " << P->info.jumlahLantai << endl;
                } else {
                    cout << "[Info] Gedung kos dengan ID '" << idKos << "' tidak ditemukan.\n";
                }
                break;
            }
            case 3: {
                cout << "\n--- Hapus Gedung Kos ---\n";
                cout << "Masukkan ID Kos yang akan dihapus: ";
                cin >> idKos;

                if (deleteParent(L, idKos)) {
                    cout << "[Sukses] Gedung kos beserta seluruh kamarnya berhasil dihapus.\n";
                }
                break;
            }
            case 4: {
                printParent(L);
                break;
            }
            case 5: {
                cout << "\n--- Tambah Kamar ---\n";
                cout << "Masukkan ID Gedung Kos tujuan: ";
                cin >> idKos;

                adrParent P = findParent(L, idKos);
                if (P == NULL) {
                    cout << "[Gagal] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Menambahkan kamar ke: " << P->info.namaKos
                         << " (1 s.d. " << P->info.jumlahLantai << " lantai)\n";
                    cout << "Nomor Kamar   : ";
                    cin >> nomorKamar;
                    lantai = inputInt("Lantai Kamar  : ");
                    hargaSewa = inputInt("Harga Sewa    : ");
                    pilStatus = inputInt("Status (1 = Kosong, 2 = Terisi): ");

                    if (pilStatus == 1) {
                        statusKamar = "Kosong";
                        namaPenyewa = "-";
                    } else if (pilStatus == 2) {
                        statusKamar = "Terisi";
                        cout << "Nama Penyewa  : ";
                        getline(cin >> ws, namaPenyewa);
                    } else {
                        statusKamar = "Invalid";
                        namaPenyewa = "-";
                    }

                    adrChild C = createChild(nomorKamar, namaPenyewa, lantai, hargaSewa, statusKamar);
                    if (insertChild(P, C)) {
                        cout << "[Sukses] Kamar berhasil ditambahkan.\n";
                    }
                }
                break;
            }
            case 6: {
                cout << "\n--- Cari Kamar ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;

                adrParent P = findParent(L, idKos);
                if (P == NULL) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar: ";
                    cin >> nomorKamar;
                    adrChild C = findChild(P, nomorKamar);
                    if (C != NULL) {
                        cout << "[Ditemukan di " << P->info.namaKos << "]\n";
                        cout << "Nomor Kamar  : " << C->info.nomorKamar << endl;
                        cout << "Lantai       : " << C->info.lantai << endl;
                        cout << "Harga Sewa   : Rp" << C->info.hargaSewa << endl;
                        cout << "Status Kamar : " << C->info.statusKamar << endl;
                        cout << "Nama Penyewa : " << C->info.namaPenyewa << endl;
                    } else {
                        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
                    }
                }
                break;
            }
            case 7: {
                cout << "\n--- Hapus Kamar ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;

                adrParent P = findParent(L, idKos);
                if (P == NULL) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar yang akan dihapus: ";
                    cin >> nomorKamar;
                    if (deleteChild(P, nomorKamar)) {
                        cout << "[Sukses] Kamar berhasil dihapus dari " << P->info.namaKos << ".\n";
                    }
                }
                break;
            }
            case 8: {
                cout << "\n--- Tampilkan Kamar per Gedung ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                printChild(findParent(L, idKos));
                break;
            }
            case 9: {
                printAll(L);
                break;
            }
            case 10: {
                cout << "\n--- Cari Kamar Kosong ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                cariKamarKosong(findParent(L, idKos));
                break;
            }
            case 11: {
                cout << "\n--- Cari Kamar Terisi ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                cariKamarTerisi(findParent(L, idKos));
                break;
            }
            case 12: {
                cout << "\n--- Filter Kamar Berdasarkan Lantai ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                adrParent P = findParent(L, idKos);
                if (P == NULL) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    lantai = inputInt("Masukkan Nomor Lantai: ");
                    filterKamarByLantai(P, lantai);
                }
                break;
            }
            case 13: {
                cout << "\n--- Rekapitulasi Kamar ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                adrParent P = findParent(L, idKos);
                if (P == NULL) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    int kosong = hitungKamarKosong(P);
                    int terisi = hitungKamarTerisi(P);
                    cout << "\nRekapitulasi " << P->info.namaKos << " (" << P->info.idKos << "):\n";
                    cout << "- Jumlah Kamar Kosong : " << kosong << endl;
                    cout << "- Jumlah Kamar Terisi : " << terisi << endl;
                    cout << "- Total Kamar         : " << (kosong + terisi) << endl;
                }
                break;
            }
            case 14: {
                cout << "\n--- Update Status Kamar ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                adrParent P = findParent(L, idKos);
                if (P == NULL) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar: ";
                    cin >> nomorKamar;
                    pilStatus = inputInt("Status Baru (1 = Kosong / Penyewa Keluar, 2 = Terisi / Penyewa Masuk): ");

                    if (pilStatus == 1) {
                        statusKamar = "Kosong";
                        namaPenyewa = "-";
                    } else if (pilStatus == 2) {
                        statusKamar = "Terisi";
                        cout << "Nama Penyewa Baru: ";
                        getline(cin >> ws, namaPenyewa);
                    } else {
                        statusKamar = "Invalid";
                        namaPenyewa = "-";
                    }

                    if (updateStatusKamar(P, nomorKamar, statusKamar, namaPenyewa)) {
                        cout << "[Sukses] Status kamar berhasil diperbarui.\n";
                    }
                }
                break;
            }

            case 0: {
                cout << "\nTerima kasih telah menggunakan Boarding House Management System.\n";
                break;
            }
            default: {
                cout << "[Error] Pilihan menu tidak valid.\n";
                break;
            }
        }
    } while (pilihan != 0);

    return 0;
}
