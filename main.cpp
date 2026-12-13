#include <iostream>
#include <string>
#include "kost.h"
using namespace std;

int inputInt(string prompt) {
    string input;
    while (1) {
        cout << prompt;
        getline(cin, input);

        int valid = 1;
        if (input.length() == 0) {
            valid = 0;
        } else {
            for (int i = 0; i < (int)input.length(); i++) {
                if (input[i] < '0' || input[i] > '9') {
                    valid = 0;
                    break;
                }
            }
        }

        if (valid == 1) {
            int nilai = 0;
            for (int i = 0; i < (int)input.length(); i++) {
                nilai = nilai * 10 + (input[i] - '0');
            }
            return nilai;
        } else {
            cout << "[Error] Input harus berupa angka (tanpa huruf/spasi). Coba lagi.\n";
        }
    }
}

string inputIdKos(string prompt) {
    string id;
    while (1) {
        cout << prompt;
        getline(cin, id);

        if (id == "0") {
            return "0";
        }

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
            cout << "[Error] Format ID Kos tidak valid! Gunakan 1 huruf kapital diikuti tepat 3 angka (contoh: K001) atau ketik 0 untuk batal.\n";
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
    cout << "15. Urutkan Kamar Berdasarkan Nama Penyewa (A-Z)\n";
    cout << "16. Cari Kamar Berdasarkan Nama Penyewa\n";
    cout << "0. Keluar\n";
    cout << "---------------------\n";
}

int main() {
    ListKos L;
    createList(L);
    loadDataDummy(L);

    int pilihan;
    string idKos, namaKos, alamat, nomorKamar, namaPenyewa, statusKamar;
    int jumlahLantai, lantai, hargaSewa, pilStatus;

    do {
        tampilkanMenu();
        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1: {
                cout << "\n--- Tambah Gedung Kos (Ketik 0 untuk batal) ---\n";
                idKos = inputIdKos("ID Kos (misal K001) : ");
                if (idKos == "0") {
                    cout << "[Batal] Kembali ke menu utama.\n";
                    break;
                }

                cout << "Nama Kos            : ";
                getline(cin, namaKos);
                if (namaKos == "0") {
                    cout << "[Batal] Kembali ke menu utama.\n";
                    break;
                }

                cout << "Alamat              : ";
                getline(cin, alamat);
                if (alamat == "0") {
                    cout << "[Batal] Kembali ke menu utama.\n";
                    break;
                }

                jumlahLantai = inputInt("Jumlah Lantai       : ");
                if (jumlahLantai == 0) {
                    cout << "[Batal] Kembali ke menu utama.\n";
                    break;
                }

                adrParent P = createParent(idKos, namaKos, alamat, jumlahLantai);
                insertParent(L, P);
                break;
            }
            case 2: {
                cout << "\n--- Cari Gedung Kos ---\n";
                cout << "Masukkan ID Kos: ";
                getline(cin, idKos);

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
                getline(cin, idKos);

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
                getline(cin, idKos);

                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Gagal] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Menambahkan kamar ke: " << P->info.namaKos
                         << " (1 s.d. " << P->info.jumlahLantai << " lantai)\n";
                    cout << "Nomor Kamar   : ";
                    getline(cin, nomorKamar);
                    lantai = inputInt("Lantai Kamar  : ");
                    hargaSewa = inputInt("Harga Sewa    : ");
                    pilStatus = inputInt("Status (1 = Kosong, 2 = Terisi): ");

                    if (pilStatus == 1) {
                        statusKamar = "Kosong";
                        namaPenyewa = "-";
                    } else if (pilStatus == 2) {
                        statusKamar = "Terisi";
                        cout << "Nama Penyewa  : ";
                        getline(cin, namaPenyewa);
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
                getline(cin, idKos);

                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar: ";
                    getline(cin, nomorKamar);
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
                getline(cin, idKos);

                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar yang akan dihapus: ";
                    getline(cin, nomorKamar);
                    deleteChild(P, nomorKamar);
                }
                break;
            }
            case 8: {
                cout << "\n--- Tampilkan Kamar per Gedung ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                getline(cin, idKos);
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
                getline(cin, idKos);
                searchKamarKosong(findParent(L, idKos));
                break;
            }
            case 11: {
                cout << "\n--- Cari Kamar Terisi ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                getline(cin, idKos);
                searchKamarTerisi(findParent(L, idKos));
                break;
            }
            case 12: {
                cout << "\n--- Filter Kamar Berdasarkan Lantai ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                getline(cin, idKos);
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
                getline(cin, idKos);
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
                getline(cin, idKos);
                adrParent P = findParent(L, idKos);
                if (P == nullptr) {
                    cout << "[Info] Gedung kos tidak ditemukan.\n";
                } else {
                    cout << "Masukkan Nomor Kamar: ";
                    getline(cin, nomorKamar);

                    if (findChild(P, nomorKamar) == nullptr) {
                        cout << "[Info] Kamar '" << nomorKamar << "' tidak ditemukan di " << P->info.namaKos << ".\n";
                    } else {
                        pilStatus = inputInt("Status Baru (1 = Kosong / Penyewa Keluar, 2 = Terisi / Penyewa Masuk): ");

                        if (pilStatus == 1) {
                            statusKamar = "Kosong";
                            namaPenyewa = "-";
                        } else if (pilStatus == 2) {
                            statusKamar = "Terisi";
                            cout << "Nama Penyewa Baru: ";
                            getline(cin, namaPenyewa);
                        } else {
                            statusKamar = "Invalid";
                            namaPenyewa = "-";
                        }

                        updateStatusKamar(P, nomorKamar, statusKamar, namaPenyewa);
                    }
                }
                break;
            }
            case 15: {
                cout << "\n--- Urutkan Kamar Berdasarkan Nama Penyewa ---\n";
                cout << "Masukkan ID Gedung Kos: ";
                getline(cin, idKos);
                sortKamarByNamaPenyewa(findParent(L, idKos));
                break;
            }
            case 16: {
                cout << "\n--- Cari Berdasarkan Nama Penyewa ---\n";
                cout << "Masukkan Nama Penyewa: ";
                getline(cin, namaPenyewa);
                searchByNamaPenyewa(L, namaPenyewa);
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
