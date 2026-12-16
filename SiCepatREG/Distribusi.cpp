#include "Distribusi.h"

// Fungsionalitas Khusus Topik 5 pada MLL
bool ubahStatusPaketMLL(listinduk &L, string noResi, string statusBaru, bool &terhapusDariKurir) {
    /* I.S. L, noResi, statusBaru terdefinisi; terhapusDariKurir sembarang
       F.S. mengubah status paket; jika statusBaru == "diterima", paket dihapus dari daftar kurir */
    bool berhasil = false;
    terhapusDariKurir = false;
    address P = findKurirDariPaket(L, noResi);
    if (P != nullptr) {
        infotypeanak cariPaket;
        cariPaket.noResi = noResi;
        address_anak C = findElm(P->lanak, cariPaket);
        if (C != nullptr) {
            C->info.status = statusBaru;
            if (statusBaru == "diterima") {
                delPAnak(P->lanak, cariPaket);
                terhapusDariKurir = true;
            }
            berhasil = true;
        }
    }
    return berhasil;
}

int alihkanSemuaPaket(listinduk &L, string idAsal, string idTujuan) {
    /* I.S. L, idAsal, dan idTujuan terdefinisi
       F.S. memindahkan seluruh paket dari kurir asal ke kurir tujuan di wilayah yang sama */
    int hasil = 0;
    infotypeinduk cariAsal;
    cariAsal.id = idAsal;
    infotypeinduk cariTujuan;
    cariTujuan.id = idTujuan;

    address pAsal = findElm(L, cariAsal);
    address pTujuan = findElm(L, cariTujuan);

    if (pAsal == nullptr || pTujuan == nullptr) {
        hasil = -1;
    } else if (pAsal == pTujuan) {
        hasil = -2;
    } else if (pAsal->info.wilayah != pTujuan->info.wilayah) {
        hasil = -3;
    } else {
        address_anak C = nullptr;
        while (!ListEmptyAnak(pAsal->lanak)) {
            delFirstAnak(pAsal->lanak, C);
            insertLastAnak(pTujuan->lanak, C);
            hasil++;
        }
    }
    return hasil;
}

address cariKurirBeratTerbesar(listinduk L) {
    /* I.S. L terdefinisi
       F.S. mengembalikan address kurir dengan total berat terbesar, atau nullptr jika L kosong */
    address maksKurir = nullptr;
    if (!ListEmpty(L)) {
        address P = L.first;
        maksKurir = P;
        float maksBerat = hitungTotalBeratKurir(P->lanak);
        P = P->next;
        while (P != nullptr) {
            float beratSekarang = hitungTotalBeratKurir(P->lanak);
            if (beratSekarang > maksBerat) {
                maksBerat = beratSekarang;
                maksKurir = P;
            }
            P = P->next;
        }
    }
    return maksKurir;
}

void tampilKurirBeratTerbesar(listinduk L) {
    /* I.S. L mungkin kosong
       F.S. menampilkan kurir dengan total berat paket terbesar */
    if (ListEmpty(L)) {
        cout << "Daftar kurir masih kosong." << endl;
    } else {
        address maksKurir = cariKurirBeratTerbesar(L);
        float maksBerat = hitungTotalBeratKurir(maksKurir->lanak);
        if (maksBerat <= 0.0) {
            cout << "Belum ada paket yang dibawa oleh kurir manapun (total berat = 0 kg)." << endl;
        } else {
            cout << "Kurir dengan total berat paket terbesar (" << maksBerat << " kg):" << endl;
            address P = L.first;
            while (P != nullptr) {
                /* tidak ada total yang melebihi maksBerat, sehingga
                   "tidak lebih kecil dari maksimum" sama dengan "sama dengan maksimum" */
                if (!(hitungTotalBeratKurir(P->lanak) < maksBerat)) {
                    cout << "- ID: " << P->info.id
                         << " | Nama: " << P->info.nama
                         << " | Wilayah: " << P->info.wilayah
                         << " | Jumlah Paket: " << nbListAnak(P->lanak)
                         << " | Total Berat: " << maksBerat << " kg" << endl;
                }
                P = P->next;
            }
        }
    }
}

// Operasi Sinkronisasi Pelacakan Paket pada BST
void updateStatusBST(adrBST root, string noResi, string statusBaru) {
    /* I.S. root, noResi, dan statusBaru terdefinisi
       F.S. status node dengan key noResi diperbarui menjadi statusBaru jika ditemukan */
    adrBST target = findNode(root, noResi);
    if (target != nullptr) {
        target->info.status = statusBaru;
    }
}

void updateKurirBST(adrBST root, string idKurirLama, string idKurirBaru) {
    /* I.S. root, idKurirLama, dan idKurirBaru terdefinisi
       F.S. seluruh node paket aktif milik idKurirLama diperbarui ke idKurirBaru */
    if (root != nullptr) {
        if (root->info.idKurir == idKurirLama && root->info.status != "diterima") {
            root->info.idKurir = idKurirBaru;
        }
        updateKurirBST(root->left, idKurirLama, idKurirBaru);
        updateKurirBST(root->right, idKurirLama, idKurirBaru);
    }
}

// Subprogram Integrasi MLL & BST
bool kurirDipakaiPaketAktifBST(adrBST root, string idKurir) {
    /* I.S. root dan idKurir terdefinisi
       F.S. mengembalikan true jika ada node BST aktif (status selain "diterima")
            dengan idKurir tersebut, false jika tidak ada */
    bool dipakai = false;
    if (root != nullptr) {
        if (root->info.idKurir == idKurir && root->info.status != "diterima") {
            dipakai = true;
        } else {
            dipakai = kurirDipakaiPaketAktifBST(root->left, idKurir) ||
                      kurirDipakaiPaketAktifBST(root->right, idKurir);
        }
    }
    return dipakai;
}

void hapusSemuaPaketKurirDiBST(listanak Lanak, adrBST &root) {
    /* I.S. Lanak dan root terdefinisi
       F.S. seluruh paket pada Lanak dihapus dari BST */
    address_anak C = Lanak.first;
    while (C != nullptr) {
        deleteNode(root, C->info.noResi);
        C = C->next;
    }
}

void lacakPaketViaBST(listinduk L, adrBST root, string noResi) {
    /* I.S. L, root, dan noResi terdefinisi
       F.S. menampilkan data paket hasil pencarian BST dan kurir pembawanya */
    adrBST nodePaket = findNode(root, noResi);
    if (nodePaket == nullptr) {
        cout << "Paket dengan nomor resi '" << noResi << "' tidak ditemukan pada BST." << endl;
    } else {
        cout << "\n--- Hasil Pelacakan Paket (via BST) ---" << endl;
        cout << "Nomor Resi : " << nodePaket->info.noResi << endl;
        cout << "Penerima   : " << nodePaket->info.penerima << endl;
        cout << "Alamat     : " << nodePaket->info.alamat << endl;
        cout << "Berat      : " << nodePaket->info.berat << " kg" << endl;
        cout << "Status     : " << nodePaket->info.status << endl;

        address kurirAktif = findKurirDariPaket(L, noResi);
        if (kurirAktif != nullptr) {
            cout << "--- Kurir Pembawa Saat Ini ---" << endl;
            cout << "ID Kurir   : " << kurirAktif->info.id << endl;
            cout << "Nama Kurir : " << kurirAktif->info.nama << endl;
            cout << "Wilayah    : " << kurirAktif->info.wilayah << endl;
        } else {
            infotypeinduk cariKurir;
            cariKurir.id = nodePaket->info.idKurir;
            address kurirTercatat = findElm(L, cariKurir);
            if (nodePaket->info.status == "diterima") {
                cout << "--- Keterangan Kurir ---" << endl;
                cout << "Paket sudah diterima dan dihapus dari daftar aktif kurir." << endl;
                if (kurirTercatat != nullptr) {
                    cout << "Diantar oleh -> ID: " << kurirTercatat->info.id
                         << " | Nama: " << kurirTercatat->info.nama
                         << " | Wilayah: " << kurirTercatat->info.wilayah << endl;
                } else {
                    cout << "ID Kurir tercatat: " << nodePaket->info.idKurir << endl;
                }
            } else if (kurirTercatat != nullptr) {
                cout << "--- Keterangan Kurir ---" << endl;
                cout << "Kurir tercatat -> ID: " << kurirTercatat->info.id
                     << " | Nama: " << kurirTercatat->info.nama
                     << " | Wilayah: " << kurirTercatat->info.wilayah << endl;
            } else {
                cout << "--- Keterangan Kurir ---" << endl;
                cout << "Paket tidak sedang dibawa oleh kurir aktif di MLL (ID tercatat: "
                     << nodePaket->info.idKurir << ")." << endl;
            }
        }
    }
}
