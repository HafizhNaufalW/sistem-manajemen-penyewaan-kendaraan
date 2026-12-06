 #include <iostream>
#include <string>
using namespace std;

// ===================== STRUKTUR DATA (MLL TIPE A) =====================
struct Kendaraan {
    string merek;
    string platNomor;
    double tarifPerHari;
    string status; // "Tersedia" atau "Disewa"
};

struct Pelanggan {
    string idMember;
    string nama;
    string noTelepon;
    int jumlahSewa; // atribut numerik tambahan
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

// ===================== (g) FIND ELEMENT PARENT =====================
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

// Helper: hapus semua relasi pada satu parent
void hapusSemuaRelasiParent(ElmParent* P) {
    ElmRelasi* curr = P->firstRelasi;
    while (curr != nullptr) {
        ElmRelasi* temp = curr;
        curr = curr->next;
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

// Helper: putuskan semua relasi di seluruh parent yang menunjuk ke child tertentu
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

// ===================== UTILITAS CEK CEPAT =====================
void tampilRingkasan(ListParent LP, ListChild LC) {
    cout << "\n--- Daftar Kendaraan (Parent) ---\n";
    ElmParent* P = LP.first;
    while (P != nullptr) {
        cout << "- [" << P->info.platNomor << "] " << P->info.merek
             << " | Tarif: " << P->info.tarifPerHari
             << " | Status: " << P->info.status << "\n";
        ElmRelasi* R = P->firstRelasi;
        while (R != nullptr) {
            cout << "    -> Relasi ke Member: " << (R->childPtr ? R->childPtr->info.idMember : "-")
                 << " | Pinjam: " << R->info.tanggalPinjam
                 << " s/d " << R->info.tanggalKembali
                 << " | Biaya: " << R->info.totalBiaya << "\n";
            R = R->next;
        }
        P = P->next;
    }

    cout << "\n--- Daftar Pelanggan (Child) ---\n";
    ElmChild* C = LC.first;
    while (C != nullptr) {
        cout << "- [" << C->info.idMember << "] " << C->info.nama
             << " | Telp: " << C->info.noTelepon
             << " | Total Sewa: " << C->info.jumlahSewa << "\n";
        C = C->next;
    }
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan;
    do {
        cout << "\n=== SISTEM RENTAL KENDARAAN (PROGRESS 40%: a-h) ===\n";
        cout << "1. Insert Kendaraan (Parent)\n";
        cout << "2. Insert Pelanggan (Child)\n";
        cout << "3. Insert Relasi Penyewaan\n";
        cout << "4. Delete Kendaraan (Parent)\n";
        cout << "5. Delete Pelanggan (Child)\n";
        cout << "6. Delete Relasi Penyewaan\n";
        cout << "7. Find Kendaraan (Parent)\n";
        cout << "8. Find Pelanggan (Child)\n";
        cout << "9. Lihat Ringkasan Data & Relasi\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            Kendaraan k;
            cout << "Merek: "; getline(cin, k.merek);
            cout << "Plat Nomor: "; getline(cin, k.platNomor);
            cout << "Tarif per Hari: "; cin >> k.tarifPerHari;
            cin.ignore();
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
            cout << "Total Biaya: "; cin >> s.totalBiaya;
            cin.ignore();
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
            string plat;
            cout << "Cari Plat Nomor: "; getline(cin, plat);
            ElmParent* P = findParent(LP, plat);
            if (P != nullptr) {
                cout << "Ketemu: " << P->info.merek << " (" << P->info.platNomor << ") - " << P->info.status << "\n";
            } else {
                cout << "Data kendaraan tidak ditemukan.\n";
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
            tampilRingkasan(LP, LC);
        }
    } while (pilihan != 0);

    return 0;
}
