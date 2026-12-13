#include <iostream>
#include <string>
#include "kost.h"
using namespace std;

// Validasi input angka menggunakan string & loop dasar
int inputInt(string prompt) {
    string input;
    while (1) {
        cout << prompt;
        cin >> input;

        int valid = 1;
        for (int i = 0; i < (int)input.length(); i++) {
            if (input[i] < '0' || input[i] > '9') {
                valid = 0;
                break;
            }
        }

        if (valid == 1) {
            int nilai = 0;
            for (int i = 0; i < (int)input.length(); i++) {
                nilai = nilai * 10 + (input[i] - '0');
            }
            return nilai;
        } else {
            cout << "[Error] Input harus berupa angka (tanpa huruf). Coba lagi.\n";
        }
    }
}

// Validasi ID Kos: 1 huruf kapital di awal + tepat 3 digit angka (contoh: K001)
string inputIdKos(string prompt) {
    string id;
    while (1) {
        cout << prompt;
        cin >> id;

        int valid = 1;
        if (id.length() != 4) {
            valid = 0;
        } else if (id[0] < 'A' || id[0] > 'Z') {
            valid = 0;
        } else {
            for (int i = 1; i < 4; i++) {
                if (id[i] < '0' || id[i] > '9') {
                    valid = 0;
                    break;
                }
            }
        }

        if (valid == 1) {
            return id;
        } else {
            cout << "[Error] Format ID Kos tidak valid! Gunakan 1 huruf kapital diikuti tepat 3 angka (contoh: K001).\n";
        }
    }
}

void tampilkanMenu() {
    cout << "\n--- MENU DATA KOS ---\n";
    cout << "1. Tambah Gedung Kos\n";
    cout << "2. Cari Gedung Kos\n";
    cout << "3. Hapus Gedung Kos\n";
    cout << "4. Tampilkan Daftar Gedung Kos\n";
    cout << "5. Tambah Kamar Gedung\n";
    cout << "6. Cari Kamar di Gedung\n";
    cout << "7. Hapus Kamar dari Gedung\n";
    cout << "8. Tampilkan Kamar per Gedung\n";
    cout << "9. Tampilkan Semua Data Gedung & Kamar\n";
    cout << "10. Cari Kamar Kosong di Gedung\n";
    cout << "11. Cari Kamar Terisi di Gedung\n";
    cout << "12. Filter Kamar Berdasarkan Lantai\n";
    cout << "13. Rekapitulasi Jumlah Kamar Kosong & Terisi\n";
    cout << "14. Update Status Kamar (Masuk / Keluar Penyewa)\n";
    cout << "0. Keluar\n";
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
                idKos = inputIdKos("ID Kos (misal K001)             : ");
                cout << "Nama Kos (gunakan _ jika spasi) : ";
                cin >> namaKos;
                cout << "Alamat (gunakan _ jika spasi)   : ";
                cin >> alamat;
                jumlahLantai = inputInt("Jumlah Lantai                   : ");

                adrParent P = createParent(idKos, namaKos, alamat, jumlahLantai);
                insertParent(L, P);
                break;
            }
            case 2: {
                cout << "\n--- Cari Gedung Kos ---\n";
                cout << "Masukkan ID Kos: ";
                cin >> idKos;

                adrParent P = findParent(L, idKos);
                if (P != nullptr) {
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

                deleteParent(L, idKos);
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
                if (P == nullptr) {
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
                        cout << "Nama Penyewa (gunakan _ jika spasi): ";
                        cin >> namaPenyewa;
                    } else {
                        statusKamar = "Invalid";
                        namaPenyewa = "-";
                    }

                    adrChild C = createChild(nomorKamar, namaPenyewa, lantai, hargaSewa, statusKamar);
                    insertChild(P, C);
                }
                break;
            }
            case 6: {
                cout << "\n--- Cari Kamar ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;

                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar: ";
                    cin >> nomorKamar;
                    adrChild C = findChild(P, nomorKamar);
                    if (C != nullptr) {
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
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar yang akan dihapus: ";
                    cin >> nomorKamar;
                    deleteChild(P, nomorKamar);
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
                searchKamarKosong(findParent(L, idKos));
                break;
            }
            case 11: {
                cout << "\n--- Cari Kamar Terisi ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                searchKamarTerisi(findParent(L, idKos));
                break;
            }
            case 12: {
                cout << "\n--- Filter Kamar Berdasarkan Lantai ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    lantai = inputInt("Masukkan Nomor Lantai: ");
                    filterKamarLantai(P, lantai);
                }
                break;
            }
            case 13: {
                cout << "\n--- Rekapitulasi Kamar ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                cin >> idKos;
                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    int kosong = countKamarKosong(P);
                    int terisi = countKamarTerisi(P);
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
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar: ";
                    cin >> nomorKamar;

                    if (findChild(P, nomorKamar) == nullptr) {
                        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
                    } else {
                        pilStatus = inputInt("Status Baru (1 = Kosong / Penyewa Keluar, 2 = Terisi / Penyewa Masuk): ");

                        if (pilStatus == 1) {
                            statusKamar = "Kosong";
                            namaPenyewa = "-";
                        } else if (pilStatus == 2) {
                            statusKamar = "Terisi";
                            cout << "Nama Penyewa Baru (gunakan _ jika spasi): ";
                            cin >> namaPenyewa;
                        } else {
                            statusKamar = "Invalid";
                            namaPenyewa = "-";
                        }

                        updateStatusKamar(P, nomorKamar, statusKamar, namaPenyewa);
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
