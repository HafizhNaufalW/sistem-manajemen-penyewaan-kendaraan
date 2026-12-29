#include <iostream>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

// ===================== STRUKTUR DATA (MLL TIPE A) =====================
struct Kendaraan {
    string merek;
    string platNomor;
    double tarifPerHari;
    string status;
};

struct Pelanggan {
    string idMember;
    string nama;
    string noTelepon;
    int jumlahSewa;
};

struct Penyewaan {
    string tanggalPinjam;
    string tanggalKembali;
    double totalBiaya;
};

struct ElmChild;
struct ElmRelasi;

struct ElmParent {
    Kendaraan info;
    ElmParent* next;
    ElmRelasi* firstRelasi;
};

struct ElmChild {
    Pelanggan info;
    ElmChild* next;
};

struct ElmRelasi {
    Penyewaan info;
    ElmRelasi* next;
    ElmChild* childPtr;
};

struct ListParent {
    ElmParent* first;
};

struct ListChild {
    ElmChild* first;
};

// ===================== INISIALISASI =====================
void createListParent(ListParent &LP) {
    LP.first = nullptr;
}

void createListChild(ListChild &LC) {
    LC.first = nullptr;
}

ElmParent* alokasiParent(Kendaraan x) {
    ElmParent* P = new ElmParent;
    P->info = x;
    P->next = nullptr;
    P->firstRelasi = nullptr;
    return P;
}

ElmChild* alokasiChild(Pelanggan x) {
    ElmChild* C = new ElmChild;
    C->info = x;
    C->next = nullptr;
    return C;
}

ElmRelasi* alokasiRelasi(Penyewaan x, ElmChild* targetChild) {
    ElmRelasi* R = new ElmRelasi;
    R->info = x;
    R->next = nullptr;
    R->childPtr = targetChild;
    return R;
}

// ===================== (g) FIND ELEMENT PARENT BY PLAT =====================
ElmParent* findParent(ListParent LP, string platNomor) {
    ElmParent* P = LP.first;
    while (P != nullptr) {
        if (P->info.platNomor == platNomor) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

// ===================== (g2) FIND ELEMENT PARENT BY MEREK =====================
void findParentByMerek(ListParent LP, string merek) {
    string target = merek;
    transform(target.begin(), target.end(), target.begin(), ::tolower);

    ElmParent* P = LP.first;
    int count = 0;
    while (P != nullptr) {
        string currMerek = P->info.merek;
        transform(currMerek.begin(), currMerek.end(), currMerek.begin(), ::tolower);
        if (currMerek.find(target) != string::npos) {
            count++;
            cout << count << ". [" << P->info.platNomor << "] " << P->info.merek
                 << " | Tarif/Hari: Rp" << P->info.tarifPerHari
                 << " | Status: " << P->info.status << "\n";
        }
        P = P->next;
    }
    if (count == 0) {
        cout << "Data kendaraan dengan merek \"" << merek << "\" tidak ditemukan.\n";
    }
}

// ===================== (h) FIND ELEMENT CHILD =====================
ElmChild* findChild(ListChild LC, string idMember) {
    ElmChild* C = LC.first;
    while (C != nullptr) {
        if (C->info.idMember == idMember) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

// ===================== (a) INSERT ELEMENT PARENT =====================
void insertParentLast(ListParent &LP, Kendaraan x) {
    if (findParent(LP, x.platNomor) != nullptr) {
        cout << "[!] Plat nomor sudah terdaftar di List Parent.\n";
        return;
    }
    ElmParent* P = alokasiParent(x);
    if (LP.first == nullptr) {
        LP.first = P;
    } else {
        ElmParent* last = LP.first;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = P;
    }
    cout << "[OK] Data kendaraan berhasil ditambahkan.\n";
}

// ===================== (b) INSERT ELEMENT CHILD =====================
void insertChildLast(ListChild &LC, Pelanggan x) {
    if (findChild(LC, x.idMember) != nullptr) {
        cout << "[!] ID member sudah terdaftar di List Child.\n";
        return;
    }
    ElmChild* C = alokasiChild(x);
    if (LC.first == nullptr) {
        LC.first = C;
    } else {
        ElmChild* last = LC.first;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = C;
    }
    cout << "[OK] Data pelanggan berhasil ditambahkan.\n";
}

// ===================== (c) INSERT ELEMENT RELATION =====================
void insertRelation(ListParent &LP, ListChild LC, string platNomor, string idMember, Penyewaan sewa) {
    ElmParent* P = findParent(LP, platNomor);
    ElmChild* C = findChild(LC, idMember);

    if (P == nullptr) {
        cout << "[!] Kendaraan dengan plat " << platNomor << " tidak ditemukan.\n";
        return;
    }
    if (C == nullptr) {
        cout << "[!] Pelanggan dengan ID " << idMember << " tidak ditemukan.\n";
        return;
    }

    ElmRelasi* R = alokasiRelasi(sewa, C);
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = R;
    } else {
        ElmRelasi* lastR = P->firstRelasi;
        while (lastR->next != nullptr) {
            lastR = lastR->next;
        }
        lastR->next = R;
    }

    P->info.status = "Disewa";
    C->info.jumlahSewa += 1;
    cout << "[OK] Relasi penyewaan berhasil dibuat (" << P->info.platNomor << " <-> " << C->info.idMember << ").\n";
}

// ===================== (f) DELETE ELEMENT RELATION =====================
void deleteRelation(ListParent &LP, string platNomor, string idMember) {
    ElmParent* P = findParent(LP, platNomor);
    if (P == nullptr || P->firstRelasi == nullptr) {
        cout << "[!] Data relasi tidak ditemukan.\n";
        return;
    }

    ElmRelasi* curr = P->firstRelasi;
    ElmRelasi* prev = nullptr;
    bool ketemu = false;

    while (curr != nullptr) {
        if (curr->childPtr != nullptr && curr->childPtr->info.idMember == idMember) {
            ketemu = true;
            if (prev == nullptr) {
                P->firstRelasi = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->childPtr->info.jumlahSewa = max(0, curr->childPtr->info.jumlahSewa - 1);
            delete curr;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    if (!ketemu) {
        cout << "[!] Relasi untuk member " << idMember << " pada kendaraan ini tidak ada.\n";
        return;
    }

    if (P->firstRelasi == nullptr) {
        P->info.status = "Tersedia";
    }
    cout << "[OK] Relasi penyewaan berhasil dihapus.\n";
}

void hapusSemuaRelasiParent(ElmParent* P) {
    ElmRelasi* curr = P->firstRelasi;
    while (curr != nullptr) {
        ElmRelasi* temp = curr;
        curr = curr->next;
        if (temp->childPtr != nullptr) {
            temp->childPtr->info.jumlahSewa = max(0, temp->childPtr->info.jumlahSewa - 1);
        }
        delete temp;
    }
    P->firstRelasi = nullptr;
}

// ===================== (d) DELETE ELEMENT PARENT =====================
void deleteParent(ListParent &LP, string platNomor) {
    if (LP.first == nullptr) {
        cout << "[!] List Parent kosong.\n";
        return;
    }

    ElmParent* curr = LP.first;
    ElmParent* prev = nullptr;

    while (curr != nullptr && curr->info.platNomor != platNomor) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[!] Kendaraan dengan plat " << platNomor << " tidak ditemukan.\n";
        return;
    }

    hapusSemuaRelasiParent(curr);

    if (prev == nullptr) {
        LP.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    cout << "[OK] Data kendaraan beserta relasinya berhasil dihapus.\n";
}

void putuskanRelasiKeChild(ListParent &LP, ElmChild* targetChild) {
    ElmParent* P = LP.first;
    while (P != nullptr) {
        ElmRelasi* curr = P->firstRelasi;
        ElmRelasi* prev = nullptr;

        while (curr != nullptr) {
            if (curr->childPtr == targetChild) {
                ElmRelasi* hapus = curr;
                if (prev == nullptr) {
                    P->firstRelasi = curr->next;
                    curr = P->firstRelasi;
                } else {
                    prev->next = curr->next;
                    curr = curr->next;
                }
                hapus->childPtr->info.jumlahSewa = max(0, hapus->childPtr->info.jumlahSewa - 1);
                delete hapus;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (P->firstRelasi == nullptr) {
            P->info.status = "Tersedia";
        }
        P = P->next;
    }
}

// ===================== (e) DELETE ELEMENT CHILD =====================
void deleteChild(ListParent &LP, ListChild &LC, string idMember) {
    if (LC.first == nullptr) {
        cout << "[!] List Child kosong.\n";
        return;
    }

    ElmChild* curr = LC.first;
    ElmChild* prev = nullptr;

    while (curr != nullptr && curr->info.idMember != idMember) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[!] Pelanggan dengan ID " << idMember << " tidak ditemukan.\n";
        return;
    }

    putuskanRelasiKeChild(LP, curr);

    if (prev == nullptr) {
        LC.first = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    cout << "[OK] Data pelanggan dan relasi terkait berhasil dihapus.\n";
}

// ===================== (i) FIND ELEMENT RELATION =====================
ElmRelasi* findRelation(ListParent LP, string platNomor, string idMember) {
    ElmParent* P = findParent(LP, platNomor);
    if (P == nullptr) {
        return nullptr;
    }
    ElmRelasi* R = P->firstRelasi;
    while (R != nullptr) {
        if (R->childPtr != nullptr && R->childPtr->info.idMember == idMember) {
            return R;
        }
        R = R->next;
    }
    return nullptr;
}

// ===================== (j) SHOW ALL DATA DI LIST PARENT =====================
void showAllParent(ListParent LP) {
    cout << "\n--- Daftar Semua Kendaraan (List Parent) ---\n";
    if (LP.first == nullptr) {
        cout << "(List Parent kosong)\n";
        return;
    }
    ElmParent* P = LP.first;
    int i = 1;
    while (P != nullptr) {
        cout << i++ << ". [" << P->info.platNomor << "] " << P->info.merek
             << " | Tarif/Hari: Rp" << P->info.tarifPerHari
             << " | Status: " << P->info.status << "\n";
        P = P->next;
    }
}

// ===================== (k) SHOW ALL DATA DI LIST CHILD =====================
void showAllChild(ListChild LC) {
    cout << "\n--- Daftar Semua Pelanggan (List Child) ---\n";
    if (LC.first == nullptr) {
        cout << "(List Child kosong)\n";
        return;
    }
    ElmChild* C = LC.first;
    int i = 1;
    while (C != nullptr) {
        cout << i++ << ". [" << C->info.idMember << "] " << C->info.nama
             << " | Telp: " << C->info.noTelepon
             << " | Total Sewa: " << C->info.jumlahSewa << "\n";
        C = C->next;
    }
}

// ===================== (l) SHOW DATA CHILD DARI PARENT TERTENTU =====================
void showChildOfParent(ListParent LP, string platNomor) {
    ElmParent* P = findParent(LP, platNomor);
    if (P == nullptr) {
        cout << "[!] Kendaraan dengan plat " << platNomor << " tidak ditemukan.\n";
        return;
    }
    cout << "\n--- Daftar Pelanggan pada Kendaraan [" << P->info.platNomor << "] " << P->info.merek << " ---\n";
    ElmRelasi* R = P->firstRelasi;
    if (R == nullptr) {
        cout << "(Belum ada pelanggan yang berelasi dengan kendaraan ini)\n";
        return;
    }
    while (R != nullptr) {
        if (R->childPtr != nullptr) {
            cout << "- [" << R->childPtr->info.idMember << "] " << R->childPtr->info.nama
                 << " | Telp: " << R->childPtr->info.noTelepon
                 << " | Pinjam: " << R->info.tanggalPinjam
                 << " s/d " << R->info.tanggalKembali
                 << " | Biaya: Rp" << R->info.totalBiaya << "\n";
        }
        R = R->next;
    }
}

// ===================== (m) SHOW SETIAP PARENT BESERTA CHILD-NYA =====================
void showParentWithChild(ListParent LP) {
    cout << "\n--- Daftar Semua Kendaraan Beserta Pelanggan yang Berelasi ---\n";
    if (LP.first == nullptr) {
        cout << "(List Parent kosong)\n";
        return;
    }
    ElmParent* P = LP.first;
    while (P != nullptr) {
        cout << "\nKendaraan: [" << P->info.platNomor << "] " << P->info.merek
             << " | Tarif: Rp" << P->info.tarifPerHari
             << " | Status: " << P->info.status << "\n";
        ElmRelasi* R = P->firstRelasi;
        if (R == nullptr) {
            cout << "   -> Tidak ada relasi penyewaan.\n";
        } else {
            while (R != nullptr) {
                if (R->childPtr != nullptr) {
                    cout << "   -> [" << R->childPtr->info.idMember << "] " << R->childPtr->info.nama
                         << " (Pinjam: " << R->info.tanggalPinjam
                         << " s/d " << R->info.tanggalKembali
                         << ", Biaya: Rp" << R->info.totalBiaya << ")\n";
                }
                R = R->next;
            }
        }
        P = P->next;
    }
}

// ===================== (n) SHOW SETIAP CHILD BESERTA PARENT YANG DIMILIKI =====================
void showChildWithParent(ListParent LP, ListChild LC) {
    cout << "\n--- Daftar Semua Pelanggan Beserta Kendaraan yang Disewa ---\n";
    if (LC.first == nullptr) {
        cout << "(List Child kosong)\n";
        return;
    }
    ElmChild* C = LC.first;
    while (C != nullptr) {
        cout << "\nPelanggan: [" << C->info.idMember << "] " << C->info.nama
             << " | Telp: " << C->info.noTelepon << "\n";

        bool adaRelasi = false;
        ElmParent* P = LP.first;
        while (P != nullptr) {
            ElmRelasi* R = P->firstRelasi;
            while (R != nullptr) {
                if (R->childPtr == C) {
                    adaRelasi = true;
                    cout << "   -> [" << P->info.platNomor << "] " << P->info.merek
                         << " (Pinjam: " << R->info.tanggalPinjam
                         << " s/d " << R->info.tanggalKembali
                         << ", Biaya: Rp" << R->info.totalBiaya << ")\n";
                }
                R = R->next;
            }
            P = P->next;
        }

        if (!adaRelasi) {
            cout << "   -> Belum memiliki relasi kendaraan.\n";
        }
        C = C->next;
    }
}

// ===================== (o) SHOW PARENT YANG BERELASI DENGAN CHILD TERTENTU =====================
void showParentOfChild(ListParent LP, ListChild LC, string idMember) {
    ElmChild* C = findChild(LC, idMember);
    if (C == nullptr) {
        cout << "[!] Pelanggan dengan ID " << idMember << " tidak ditemukan.\n";
        return;
    }
    cout << "\n--- Daftar Kendaraan yang Berelasi dengan [" << C->info.idMember << "] " << C->info.nama << " ---\n";
    bool adaRelasi = false;
    ElmParent* P = LP.first;
    while (P != nullptr) {
        ElmRelasi* R = P->firstRelasi;
        while (R != nullptr) {
            if (R->childPtr == C) {
                adaRelasi = true;
                cout << "- [" << P->info.platNomor << "] " << P->info.merek
                     << " | Tarif: Rp" << P->info.tarifPerHari
                     << " | Pinjam: " << R->info.tanggalPinjam
                     << " s/d " << R->info.tanggalKembali
                     << " | Biaya: Rp" << R->info.totalBiaya << "\n";
            }
            R = R->next;
        }
        P = P->next;
    }
    if (!adaRelasi) {
        cout << "(Pelanggan ini belum menyewa kendaraan apa pun)\n";
    }
}

// ===================== (p) COUNT RELATION DARI SETIAP PARENT =====================
void countRelationPerParent(ListParent LP) {
    cout << "\n--- Jumlah Relasi per Kendaraan (Parent) ---\n";
    if (LP.first == nullptr) {
        cout << "(List Parent kosong)\n";
        return;
    }
    ElmParent* P = LP.first;
    while (P != nullptr) {
        int count = 0;
        ElmRelasi* R = P->firstRelasi;
        while (R != nullptr) {
            count++;
            R = R->next;
        }
        cout << "- [" << P->info.platNomor << "] " << P->info.merek
             << ": " << count << " relasi\n";
        P = P->next;
    }
}

// ===================== (q) COUNT RELATION MILIK CHILD TERTENTU =====================
int countRelationOfChild(ListParent LP, ListChild LC, string idMember) {
    ElmChild* C = findChild(LC, idMember);
    if (C == nullptr) {
        return -1;
    }
    int count = 0;
    ElmParent* P = LP.first;
    while (P != nullptr) {
        ElmRelasi* R = P->firstRelasi;
        while (R != nullptr) {
            if (R->childPtr == C) {
                count++;
            }
            R = R->next;
        }
        P = P->next;
    }
    return count;
}

// ===================== (r) COUNT CHILD TANPA RELASI =====================
int countChildWithoutRelation(ListParent LP, ListChild LC) {
    int tanpaRelasi = 0;
    ElmChild* C = LC.first;
    while (C != nullptr) {
        bool punyaRelasi = false;
        ElmParent* P = LP.first;
        while (P != nullptr && !punyaRelasi) {
            ElmRelasi* R = P->firstRelasi;
            while (R != nullptr) {
                if (R->childPtr == C) {
                    punyaRelasi = true;
                    break;
                }
                R = R->next;
            }
            P = P->next;
        }
        if (!punyaRelasi) {
            tanpaRelasi++;
        }
        C = C->next;
    }
    return tanpaRelasi;
}

// ===================== (s) EDIT RELASI / MENGGANTI CHILD DARI PARENT TERTENTU =====================
void editRelationChild(ListParent &LP, ListChild LC, string platNomor, string idMemberLama, string idMemberBaru) {
    ElmParent* P = findParent(LP, platNomor);
    if (P == nullptr) {
        cout << "[!] Kendaraan dengan plat " << platNomor << " tidak ditemukan.\n";
        return;
    }
    ElmChild* childBaru = findChild(LC, idMemberBaru);
    if (childBaru == nullptr) {
        cout << "[!] Pelanggan baru dengan ID " << idMemberBaru << " tidak ditemukan.\n";
        return;
    }

    ElmRelasi* R = P->firstRelasi;
    while (R != nullptr) {
        if (R->childPtr != nullptr && R->childPtr->info.idMember == idMemberLama) {
            if (R->childPtr != childBaru) {
                R->childPtr->info.jumlahSewa = max(0, R->childPtr->info.jumlahSewa - 1);
                R->childPtr = childBaru;
                childBaru->info.jumlahSewa += 1;
            }
            cout << "[OK] Relasi pada kendaraan " << platNomor
                 << " berhasil diganti ke member " << idMemberBaru << ".\n";
            return;
        }
        R = R->next;
    }

    cout << "[!] Relasi lama dengan member " << idMemberLama
         << " tidak ditemukan pada kendaraan ini.\n";
}

bool readDoubleInput(const string &prompt, double &val) {
    cout << prompt;
    if (!(cin >> val)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[!] Input harus berupa angka.\n";
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan;
    do {
        cout << "\n=== SISTEM RENTAL KENDARAAN (PROGRESS 3 - 100%: a-s) ===\n";
        cout << "1.  Insert Kendaraan (Parent)\n";
        cout << "2.  Insert Pelanggan (Child)\n";
        cout << "3.  Insert Relasi Penyewaan\n";
        cout << "4.  Delete Kendaraan (Parent)\n";
        cout << "5.  Delete Pelanggan (Child)\n";
        cout << "6.  Delete Relasi Penyewaan\n";
        cout << "7.  Find Kendaraan (Parent - Plat & Merek)\n";
        cout << "8.  Find Pelanggan (Child)\n";
        cout << "9.  Find Relasi (Parent & Child)\n";
        cout << "10. Show All Kendaraan (List Parent)\n";
        cout << "11. Show All Pelanggan (List Child)\n";
        cout << "12. Show Pelanggan dari Kendaraan Tertentu\n";
        cout << "13. Show Semua Kendaraan beserta Pelanggannya\n";
        cout << "14. Show Semua Pelanggan beserta Kendaraannya\n";
        cout << "15. Show Kendaraan dari Pelanggan Tertentu\n";
        cout << "16. Count Relasi per Kendaraan\n";
        cout << "17. Count Relasi Pelanggan Tertentu\n";
        cout << "18. Count Pelanggan Tanpa Relasi\n";
        cout << "19. Edit Relasi / Ganti Pelanggan pada Kendaraan\n";
        cout << "0.  Keluar\n";
        cout << "Pilih menu: ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[!] Input harus berupa angka.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            Kendaraan k;
            cout << "Merek: "; getline(cin, k.merek);
            cout << "Plat Nomor: "; getline(cin, k.platNomor);
            if (!readDoubleInput("Tarif per Hari: ", k.tarifPerHari)) continue;
            k.status = "Tersedia";
            insertParentLast(LP, k);
        } else if (pilihan == 2) {
            Pelanggan m;
            cout << "ID Member: "; getline(cin, m.idMember);
            cout << "Nama: "; getline(cin, m.nama);
            cout << "No. Telepon: "; getline(cin, m.noTelepon);
            m.jumlahSewa = 0;
            insertChildLast(LC, m);
        } else if (pilihan == 3) {
            string plat, id;
            Penyewaan s;
            cout << "Plat Nomor Kendaraan: "; getline(cin, plat);
            cout << "ID Member Pelanggan: "; getline(cin, id);
            cout << "Tanggal Pinjam: "; getline(cin, s.tanggalPinjam);
            cout << "Tanggal Kembali: "; getline(cin, s.tanggalKembali);
            if (!readDoubleInput("Total Biaya: ", s.totalBiaya)) continue;
            insertRelation(LP, LC, plat, id, s);
        } else if (pilihan == 4) {
            string plat;
            cout << "Plat Nomor yang dihapus: "; getline(cin, plat);
            deleteParent(LP, plat);
        } else if (pilihan == 5) {
            string id;
            cout << "ID Member yang dihapus: "; getline(cin, id);
            deleteChild(LP, LC, id);
        } else if (pilihan == 6) {
            string plat, id;
            cout << "Plat Nomor Kendaraan: "; getline(cin, plat);
            cout << "ID Member Pelanggan: "; getline(cin, id);
            deleteRelation(LP, plat, id);
        } else if (pilihan == 7) {
            int mode;
            cout << "Cari berdasarkan:\n";
            cout << "  1. Plat Nomor (detail)\n";
            cout << "  2. Merek Kendaraan (detail)\n";
            cout << "Pilih: ";
            if (!(cin >> mode)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "[!] Input harus berupa angka.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (mode == 1) {
                string plat;
                cout << "Cari Plat Nomor: "; getline(cin, plat);
                ElmParent* P = findParent(LP, plat);
                if (P != nullptr) {
                    int relasiCount = 0;
                    ElmRelasi* R = P->firstRelasi;
                    while (R != nullptr) {
                        relasiCount++;
                        R = R->next;
                    }
                    cout << "\n--- Detail Kendaraan ---\n";
                    cout << "Merek        : " << P->info.merek << "\n";
                    cout << "Plat Nomor   : " << P->info.platNomor << "\n";
                    cout << "Tarif / Hari : Rp" << P->info.tarifPerHari << "\n";
                    cout << "Status       : " << P->info.status << "\n";
                    cout << "Jumlah Relasi: " << relasiCount << "\n";
                } else {
                    cout << "Data kendaraan tidak ditemukan.\n";
                }
            } else if (mode == 2) {
                string merek;
                cout << "Cari Merek Kendaraan: "; getline(cin, merek);
                string target = merek;
                transform(target.begin(), target.end(), target.begin(), ::tolower);

                ElmParent* P = LP.first;
                int ketemu = 0;
                while (P != nullptr) {
                    string currMerek = P->info.merek;
                    transform(currMerek.begin(), currMerek.end(), currMerek.begin(), ::tolower);
                    if (currMerek.find(target) != string::npos) {
                        int relasiCount = 0;
                        ElmRelasi* R = P->firstRelasi;
                        while (R != nullptr) {
                            relasiCount++;
                            R = R->next;
                        }
                        ketemu++;
                        cout << "\n--- Detail Kendaraan #" << ketemu << " ---\n";
                        cout << "Merek        : " << P->info.merek << "\n";
                        cout << "Plat Nomor   : " << P->info.platNomor << "\n";
                        cout << "Tarif / Hari : Rp" << P->info.tarifPerHari << "\n";
                        cout << "Status       : " << P->info.status << "\n";
                        cout << "Jumlah Relasi: " << relasiCount << "\n";
                    }
                    P = P->next;
                }
                if (ketemu == 0) {
                    cout << "Data kendaraan dengan merek \"" << merek << "\" tidak ditemukan.\n";
                }
            } else {
                cout << "[!] Pilihan pencarian tidak valid.\n";
            }
        } else if (pilihan == 8) {
            string id;
            cout << "Cari ID Member: "; getline(cin, id);
            ElmChild* C = findChild(LC, id);
            if (C != nullptr) {
                cout << "Ketemu: " << C->info.nama << " (" << C->info.idMember << ") - " << C->info.noTelepon << "\n";
            } else {
                cout << "Data pelanggan tidak ditemukan.\n";
            }
        } else if (pilihan == 9) {
            string plat, id;
            cout << "Plat Nomor Kendaraan: "; getline(cin, plat);
            cout << "ID Member Pelanggan: "; getline(cin, id);
            ElmRelasi* R = findRelation(LP, plat, id);
            if (R != nullptr) {
                cout << "Relasi Ditemukan! Pinjam: " << R->info.tanggalPinjam
                     << " s/d " << R->info.tanggalKembali
                     << " | Biaya: Rp" << R->info.totalBiaya << "\n";
            } else {
                cout << "Relasi antara kendaraan dan pelanggan tersebut tidak ditemukan.\n";
            }
        } else if (pilihan == 10) {
            showAllParent(LP);
        } else if (pilihan == 11) {
            showAllChild(LC);
        } else if (pilihan == 12) {
            string plat;
            cout << "Masukkan Plat Nomor Kendaraan: "; getline(cin, plat);
            showChildOfParent(LP, plat);
        } else if (pilihan == 13) {
            showParentWithChild(LP);
        } else if (pilihan == 14) {
            showChildWithParent(LP, LC);
        } else if (pilihan == 15) {
            string id;
            cout << "Masukkan ID Member Pelanggan: "; getline(cin, id);
            showParentOfChild(LP, LC, id);
        } else if (pilihan == 16) {
            countRelationPerParent(LP);
        } else if (pilihan == 17) {
            string id;
            cout << "Masukkan ID Member: "; getline(cin, id);
            int total = countRelationOfChild(LP, LC, id);
            if (total == -1) {
                cout << "[!] Pelanggan tidak ditemukan.\n";
            } else {
                cout << "Jumlah relasi member " << id << ": " << total << "\n";
            }
        } else if (pilihan == 18) {
            cout << "Jumlah pelanggan tanpa relasi: " << countChildWithoutRelation(LP, LC) << "\n";
        } else if (pilihan == 19) {
            string plat, idLama, idBaru;
            cout << "Plat Nomor Kendaraan: "; getline(cin, plat);
            cout << "ID Member Lama: "; getline(cin, idLama);
            cout << "ID Member Baru: "; getline(cin, idBaru);
            editRelationChild(LP, LC, plat, idLama, idBaru);
        }
    } while (pilihan != 0);

    return 0;
}
