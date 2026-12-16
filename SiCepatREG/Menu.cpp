#include "Menu.h"

// Subprogram Pembacaan Input Angka
void bacaBilangan(int &x) {
    /* I.S. x sembarang, input pengguna tersedia di cin
       F.S. x berisi bilangan bulat yang dibaca dari satu baris input;
            jika input kosong atau bukan bilangan bulat yang valid, x = -1 dan buffer dibersihkan;
            jika input sudah habis (EOF), x = 0 */
    string sisa;
    while (cin.peek() == ' ' || cin.peek() == '\t') {
        cin.get();
    }
    if (cin.peek() == '\n' || cin.peek() == '\r') {
        x = -1;
    } else {
        cin >> x;
    }
    if (cin.fail()) {
        if (cin.eof()) {
            x = 0;
        } else {
            cin.clear();
            x = -1;
        }
    }
    getline(cin, sisa);
    if (sisa.find_first_not_of(" \t\r") != string::npos) {
        x = -1;
    }
}

void bacaBerat(float &x) {
    /* I.S. x sembarang, input pengguna tersedia di cin
       F.S. x berisi bilangan real yang dibaca dari satu baris input;
            jika input kosong, bukan bilangan yang valid (termasuk terlalu besar),
            atau input sudah habis (EOF), x = -1 dan buffer dibersihkan */
    string sisa;
    while (cin.peek() == ' ' || cin.peek() == '\t') {
        cin.get();
    }
    if (cin.peek() == '\n' || cin.peek() == '\r') {
        x = -1;
    } else {
        cin >> x;
    }
    if (cin.fail()) {
        if (!cin.eof()) {
            cin.clear();
        }
        x = -1;
    }
    getline(cin, sisa);
    if (sisa.find_first_not_of(" \t\r") != string::npos) {
        x = -1;
    }
}

bool teksKosong(string s) {
    /* I.S. s terdefinisi
       F.S. mengembalikan true jika s kosong atau hanya berisi spasi/tab, false jika tidak */
    return (s.find_first_not_of(" \t\r") == string::npos);
}

// Subprogram Menu Interaktif
void menuMLL(listinduk &L, adrBST &root) {
    /* I.S. L dan root terdefinisi
       F.S. menjalankan sub-menu fungsionalitas umum MLL hingga pengguna memilih kembali */
    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n==============================================" << endl;
        cout << "         MENU FUNGSIONALITAS UMUM MLL         " << endl;
        cout << "==============================================" << endl;
        cout << "1.  Tambah Kurir (Parent - Insert First)" << endl;
        cout << "2.  Tambah Paket ke Kurir (Child & Relasi - Insert Last)" << endl;
        cout << "3.  Hapus Kurir beserta Seluruh Paketnya" << endl;
        cout << "4.  Hapus Paket beserta Relasinya" << endl;
        cout << "5.  Hapus Relasi Tertentu (Kurir - Paket)" << endl;
        cout << "6.  Cari Kurir (Parent)" << endl;
        cout << "7.  Cari Paket (Child)" << endl;
        cout << "8.  Cek Relasi antara Kurir dan Paket" << endl;
        cout << "9.  Tampilkan Seluruh Kurir beserta Paketnya" << endl;
        cout << "10. Tampilkan Seluruh Paket beserta Kurirnya" << endl;
        cout << "11. Hitung Jumlah Paket dari Kurir Tertentu" << endl;
        cout << "12. Hitung Jumlah Kurir dari Paket Tertentu" << endl;
        cout << "0.  Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        bacaBilangan(pilihan);

        if (pilihan == 1) {
            infotypeinduk kurirBaru;
            cout << "\n--- Tambah Kurir ---" << endl;
            cout << "ID Kurir : ";
            getline(cin, kurirBaru.id);
            cout << "Nama     : ";
            getline(cin, kurirBaru.nama);
            cout << "Wilayah  : ";
            getline(cin, kurirBaru.wilayah);

            if (teksKosong(kurirBaru.id) || teksKosong(kurirBaru.nama) || teksKosong(kurirBaru.wilayah)) {
                cout << "Gagal: ID, nama, dan wilayah kurir tidak boleh kosong." << endl;
            } else if (kurirDipakaiPaketAktifBST(root, kurirBaru.id)) {
                cout << "Gagal: ID Kurir '" << kurirBaru.id << "' masih tercatat pada paket aktif di BST "
                     << "(dimasukkan lewat Menu BST). Gunakan ID lain." << endl;
            } else if (tambahKurir(L, kurirBaru)) {
                cout << "Kurir berhasil ditambahkan (Insert First)." << endl;
            } else {
                cout << "Gagal: ID Kurir sudah terdaftar." << endl;
            }
        } else if (pilihan == 2) {
            string idKurir;
            infotypeanak paketBaru;
            int pilStatus = 0;

            cout << "\n--- Tambah Paket ke Kurir ---" << endl;
            cout << "ID Kurir Tujuan : ";
            getline(cin, idKurir);
            cout << "Nomor Resi      : ";
            getline(cin, paketBaru.noResi);
            cout << "Nama Penerima   : ";
            getline(cin, paketBaru.penerima);
            cout << "Alamat Tujuan   : ";
            getline(cin, paketBaru.alamat);
            cout << "Berat (kg)      : ";
            bacaBerat(paketBaru.berat);
            cout << "Status Awal (1. diproses, 2. dikirim): ";
            bacaBilangan(pilStatus);

            if (pilStatus == 1) {
                paketBaru.status = "diproses";
            } else if (pilStatus == 2) {
                paketBaru.status = "dikirim";
            } else {
                paketBaru.status = "";
            }

            if (teksKosong(idKurir) || teksKosong(paketBaru.noResi) ||
                teksKosong(paketBaru.penerima) || teksKosong(paketBaru.alamat)) {
                cout << "Gagal: ID kurir, nomor resi, penerima, dan alamat tidak boleh kosong." << endl;
            } else if (paketBaru.status == "") {
                cout << "Gagal: Pilihan status tidak valid." << endl;
            } else if (paketBaru.berat <= 0.0 || paketBaru.berat > 1000.0) {
                cout << "Gagal: Berat paket harus berupa angka lebih dari 0 dan maksimal 1000 kg." << endl;
            } else if (findNode(root, paketBaru.noResi) != nullptr) {
                cout << "Gagal: Nomor resi sudah terdaftar pada BST." << endl;
            } else if (tambahPaketKeKurir(L, idKurir, paketBaru)) {
                infotypeBST infoTree;
                infoTree.noResi = paketBaru.noResi;
                infoTree.penerima = paketBaru.penerima;
                infoTree.alamat = paketBaru.alamat;
                infoTree.berat = paketBaru.berat;
                infoTree.status = paketBaru.status;
                infoTree.idKurir = idKurir;
                insertNode(root, infoTree);
                cout << "Paket berhasil ditugaskan ke kurir (Insert Last) dan dicatat ke BST." << endl;
            } else {
                cout << "Gagal: Kurir dengan ID '" << idKurir << "' tidak ditemukan." << endl;
            }
        } else if (pilihan == 3) {
            string idKurir;
            cout << "\n--- Hapus Kurir beserta Relasinya ---" << endl;
            cout << "ID Kurir yang dihapus: ";
            getline(cin, idKurir);

            infotypeinduk cariKurir;
            cariKurir.id = idKurir;
            address P = findElm(L, cariKurir);
            if (P != nullptr) {
                hapusSemuaPaketKurirDiBST(P->lanak, root);
                hapusKurir(L, idKurir);
                cout << "Kurir beserta seluruh paket (dan data BST terkait) berhasil dihapus." << endl;
            } else {
                cout << "Kurir dengan ID '" << idKurir << "' tidak ditemukan." << endl;
            }
        } else if (pilihan == 4) {
            string noResi;
            cout << "\n--- Hapus Paket beserta Relasinya ---" << endl;
            cout << "Nomor Resi yang dihapus: ";
            getline(cin, noResi);

            if (hapusPaketGlobal(L, noResi)) {
                deleteNode(root, noResi);
                cout << "Paket berhasil dihapus dari MLL dan BST." << endl;
            } else {
                cout << "Paket dengan nomor resi '" << noResi << "' tidak ditemukan di MLL." << endl;
            }
        } else if (pilihan == 5) {
            string idKurir, noResi;
            cout << "\n--- Hapus Relasi Tertentu (Kurir - Paket) ---" << endl;
            cout << "ID Kurir   : ";
            getline(cin, idKurir);
            cout << "Nomor Resi : ";
            getline(cin, noResi);

            if (hapusRelasi(L, idKurir, noResi)) {
                deleteNode(root, noResi);
                cout << "Relasi antara kurir '" << idKurir << "' dan paket '"
                     << noResi << "' berhasil dihapus." << endl;
                cout << "(Pada MLL-00 relasi melekat pada paket, sehingga paket ikut terhapus dari MLL dan BST.)" << endl;
            } else {
                cout << "Gagal: Kurir tidak ditemukan atau tidak membawa paket tersebut." << endl;
            }
        } else if (pilihan == 6) {
            string idKurir;
            cout << "\n--- Cari Kurir (Parent) ---" << endl;
            cout << "ID Kurir yang dicari: ";
            getline(cin, idKurir);

            infotypeinduk cariKurir;
            cariKurir.id = idKurir;
            address P = findElm(L, cariKurir);
            if (P != nullptr) {
                cout << "Kurir ditemukan:" << endl;
                cout << "ID      : " << P->info.id << endl;
                cout << "Nama    : " << P->info.nama << endl;
                cout << "Wilayah : " << P->info.wilayah << endl;
                cout << "Jumlah Paket: " << nbListAnak(P->lanak) << endl;
            } else {
                cout << "Kurir dengan ID '" << idKurir << "' tidak ditemukan." << endl;
            }
        } else if (pilihan == 7) {
            string noResi;
            cout << "\n--- Cari Paket (Child) ---" << endl;
            cout << "Nomor Resi yang dicari: ";
            getline(cin, noResi);

            address_anak C = findPaketGlobal(L, noResi);
            if (C != nullptr) {
                address P = findKurirDariPaket(L, noResi);
                cout << "Paket ditemukan:" << endl;
                cout << "Nomor Resi : " << C->info.noResi << endl;
                cout << "Penerima   : " << C->info.penerima << endl;
                cout << "Alamat     : " << C->info.alamat << endl;
                cout << "Berat      : " << C->info.berat << " kg" << endl;
                cout << "Status     : " << C->info.status << endl;
                if (P != nullptr) {
                    cout << "Kurir      : " << P->info.id << " - " << P->info.nama
                         << " (" << P->info.wilayah << ")" << endl;
                }
            } else {
                cout << "Paket dengan nomor resi '" << noResi << "' tidak ditemukan di MLL." << endl;
            }
        } else if (pilihan == 8) {
            string idKurir, noResi;
            cout << "\n--- Cek Relasi Kurir dan Paket ---" << endl;
            cout << "ID Kurir   : ";
            getline(cin, idKurir);
            cout << "Nomor Resi : ";
            getline(cin, noResi);

            if (cekRelasi(L, idKurir, noResi)) {
                cout << "Hasil: Kurir '" << idKurir << "' BERELASI (membawa) paket '"
                     << noResi << "'." << endl;
            } else {
                cout << "Hasil: Kurir '" << idKurir << "' TIDAK berelasi dengan paket '"
                     << noResi << "'." << endl;
            }
        } else if (pilihan == 9) {
            cout << "\n--- Seluruh Kurir beserta Paketnya ---" << endl;
            printInfo(L);
        } else if (pilihan == 10) {
            cout << "\n--- Seluruh Paket beserta Kurirnya ---" << endl;
            printAllChildWithParent(L);
        } else if (pilihan == 11) {
            string idKurir;
            cout << "\n--- Hitung Jumlah Paket dari Kurir Tertentu ---" << endl;
            cout << "ID Kurir: ";
            getline(cin, idKurir);

            int jumlah = hitungChildDariParent(L, idKurir);
            if (jumlah == -1) {
                cout << "Kurir dengan ID '" << idKurir << "' tidak ditemukan." << endl;
            } else {
                cout << "Jumlah paket yang dibawa kurir '" << idKurir << "': "
                     << jumlah << " paket." << endl;
            }
        } else if (pilihan == 12) {
            string noResi;
            cout << "\n--- Hitung Jumlah Kurir dari Paket Tertentu ---" << endl;
            cout << "Nomor Resi: ";
            getline(cin, noResi);

            if (findNode(root, noResi) == nullptr) {
                cout << "Paket dengan nomor resi '" << noResi << "' tidak ditemukan." << endl;
            } else {
                int jumlah = hitungParentDariChild(L, noResi);
                cout << "Jumlah kurir yang membawa paket '" << noResi << "': "
                     << jumlah << " kurir." << endl;
                if (jumlah == 0) {
                    cout << "(Paket tercatat di BST tetapi tidak sedang dibawa kurir aktif.)" << endl;
                }
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuBST(listinduk L, adrBST &root) {
    /* I.S. L dan root terdefinisi
       F.S. menjalankan sub-menu fungsionalitas umum BST hingga pengguna memilih kembali;
            L hanya dibaca untuk menolak insert/hapus yang membuat MLL dan BST tidak sinkron */
    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n==============================================" << endl;
        cout << "         MENU FUNGSIONALITAS UMUM BST         " << endl;
        cout << "==============================================" << endl;
        cout << "1. Insert Node Paket ke BST (Key: Nomor Resi)" << endl;
        cout << "2. Cari Node Paket berdasarkan Nomor Resi" << endl;
        cout << "3. Hapus Node Paket dari BST (Daun / 1 Anak / 2 Anak)" << endl;
        cout << "4. Traversal BST (In-Order, Pre-Order, Post-Order)" << endl;
        cout << "5. Statistik BST (Min, Max, Tinggi Pohon, Jumlah Node)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        bacaBilangan(pilihan);

        if (pilihan == 1) {
            infotypeBST dataBaru;
            int pilStatus = 0;

            cout << "\n--- Insert Node BST ---" << endl;
            cout << "Nomor Resi    : ";
            getline(cin, dataBaru.noResi);
            cout << "Nama Penerima : ";
            getline(cin, dataBaru.penerima);
            cout << "Alamat Tujuan : ";
            getline(cin, dataBaru.alamat);
            cout << "Berat (kg)    : ";
            bacaBerat(dataBaru.berat);
            cout << "Status (1. diproses, 2. dikirim, 3. diterima): ";
            bacaBilangan(pilStatus);
            cout << "ID Kurir      : ";
            getline(cin, dataBaru.idKurir);

            if (pilStatus == 1) {
                dataBaru.status = "diproses";
            } else if (pilStatus == 2) {
                dataBaru.status = "dikirim";
            } else if (pilStatus == 3) {
                dataBaru.status = "diterima";
            } else {
                dataBaru.status = "";
            }

            infotypeinduk cariKurir;
            cariKurir.id = dataBaru.idKurir;

            if (teksKosong(dataBaru.noResi) || teksKosong(dataBaru.penerima) ||
                teksKosong(dataBaru.alamat) || teksKosong(dataBaru.idKurir)) {
                cout << "Gagal: Nomor resi, penerima, alamat, dan ID kurir tidak boleh kosong." << endl;
            } else if (dataBaru.status == "") {
                cout << "Gagal: Pilihan status tidak valid." << endl;
            } else if (dataBaru.berat <= 0.0 || dataBaru.berat > 1000.0) {
                cout << "Gagal: Berat paket harus berupa angka lebih dari 0 dan maksimal 1000 kg." << endl;
            } else if (findNode(root, dataBaru.noResi) != nullptr) {
                cout << "Gagal: Nomor resi sudah ada pada BST." << endl;
            } else if (findElm(L, cariKurir) != nullptr) {
                cout << "Gagal: Kurir '" << dataBaru.idKurir << "' terdaftar di MLL. "
                     << "Tugaskan paket melalui Menu MLL opsi 2 agar MLL dan BST tetap sinkron." << endl;
            } else {
                insertNode(root, dataBaru);
                cout << "Node paket berhasil dimasukkan ke BST." << endl;
            }
        } else if (pilihan == 2) {
            string noResi;
            cout << "\n--- Cari Node BST ---" << endl;
            cout << "Nomor Resi yang dicari: ";
            getline(cin, noResi);

            adrBST hasil = findNode(root, noResi);
            if (hasil != nullptr) {
                cout << "Node ditemukan di BST:" << endl;
                cout << "Nomor Resi : " << hasil->info.noResi << endl;
                cout << "Penerima   : " << hasil->info.penerima << endl;
                cout << "Alamat     : " << hasil->info.alamat << endl;
                cout << "Berat      : " << hasil->info.berat << " kg" << endl;
                cout << "Status     : " << hasil->info.status << endl;
                cout << "ID Kurir   : " << hasil->info.idKurir << endl;
            } else {
                cout << "Node dengan nomor resi '" << noResi << "' tidak ditemukan." << endl;
            }
        } else if (pilihan == 3) {
            string noResi;
            cout << "\n--- Hapus Node BST ---" << endl;
            cout << "Nomor Resi yang dihapus: ";
            getline(cin, noResi);

            adrBST target = findNode(root, noResi);
            address kurirPembawa = findKurirDariPaket(L, noResi);
            if (target == nullptr) {
                cout << "Node dengan nomor resi '" << noResi << "' tidak ditemukan." << endl;
            } else if (kurirPembawa != nullptr) {
                cout << "Gagal: Paket '" << noResi << "' masih aktif dibawa kurir '"
                     << kurirPembawa->info.id << "'. Hapus melalui Menu MLL opsi 4 "
                     << "agar MLL dan BST tetap sinkron." << endl;
            } else {
                if (target->left == nullptr && target->right == nullptr) {
                    cout << "Menghapus node kasus daun (0 anak)..." << endl;
                } else if (target->left == nullptr || target->right == nullptr) {
                    cout << "Menghapus node kasus satu anak..." << endl;
                } else {
                    cout << "Menghapus node kasus dua anak (in-order successor)..." << endl;
                }
                deleteNode(root, noResi);
                cout << "Node '" << noResi << "' berhasil dihapus dari BST." << endl;
            }
        } else if (pilihan == 4) {
            cout << "\n--- Traversal BST ---" << endl;
            if (EmptyTree(root)) {
                cout << "BST masih kosong." << endl;
            } else {
                cout << "\n[In-Order (Left - Root - Right)]" << endl;
                printInOrder(root);
                cout << "\n[Pre-Order (Root - Left - Right)]" << endl;
                printPreOrder(root);
                cout << "\n[Post-Order (Left - Right - Root)]" << endl;
                printPostOrder(root);
            }
        } else if (pilihan == 5) {
            cout << "\n--- Statistik BST ---" << endl;
            if (EmptyTree(root)) {
                cout << "BST masih kosong." << endl;
                cout << "Tinggi Pohon : 0" << endl;
                cout << "Jumlah Node  : 0" << endl;
            } else {
                adrBST minNode = findMin(root);
                adrBST maxNode = findMax(root);
                cout << "Nilai Minimum (Resi Terkecil) : " << minNode->info.noResi
                     << " (Penerima: " << minNode->info.penerima << ")" << endl;
                cout << "Nilai Maksimum (Resi Terbesar): " << maxNode->info.noResi
                     << " (Penerima: " << maxNode->info.penerima << ")" << endl;
                cout << "Tinggi Pohon                  : " << hitungTinggi(root) << endl;
                cout << "Jumlah Node                   : " << hitungJumlahNode(root) << endl;
            }
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuKhusus(listinduk &L, adrBST &root) {
    /* I.S. L dan root terdefinisi
       F.S. menjalankan sub-menu fungsionalitas khusus Topik 5 hingga pengguna memilih kembali */
    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n==============================================" << endl;
        cout << "    MENU FUNGSIONALITAS KHUSUS (TOPIK 5)      " << endl;
        cout << "==============================================" << endl;
        cout << "1. Lacak Paket via BST (beserta Kurir Pembawa)" << endl;
        cout << "2. Ubah Status Paket (Hapus dari Kurir jika Diterima)" << endl;
        cout << "3. Alihkan Seluruh Paket Kurir (Wilayah Sama)" << endl;
        cout << "4. Tampilkan Kurir dengan Total Berat Paket Terbesar" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        bacaBilangan(pilihan);

        if (pilihan == 1) {
            string noResi;
            cout << "\n--- Lacak Paket via BST ---" << endl;
            cout << "Masukkan Nomor Resi: ";
            getline(cin, noResi);
            lacakPaketViaBST(L, root, noResi);
        } else if (pilihan == 2) {
            string noResi, statusBaru;
            int pilStatus = 0;
            bool terhapus = false;

            cout << "\n--- Ubah Status Paket ---" << endl;
            cout << "Masukkan Nomor Resi: ";
            getline(cin, noResi);
            cout << "Pilih Status Baru:" << endl;
            cout << "1. diproses" << endl;
            cout << "2. dikirim" << endl;
            cout << "3. diterima" << endl;
            cout << "Pilihan status: ";
            bacaBilangan(pilStatus);

            if (pilStatus == 1) {
                statusBaru = "diproses";
            } else if (pilStatus == 2) {
                statusBaru = "dikirim";
            } else if (pilStatus == 3) {
                statusBaru = "diterima";
            } else {
                statusBaru = "";
            }

            if (statusBaru == "") {
                cout << "Gagal: Pilihan status tidak valid." << endl;
            } else if (ubahStatusPaketMLL(L, noResi, statusBaru, terhapus)) {
                updateStatusBST(root, noResi, statusBaru);
                if (terhapus) {
                    cout << "Status paket '" << noResi
                         << "' diubah menjadi 'diterima' dan dihapus dari daftar kurir." << endl;
                } else {
                    cout << "Status paket '" << noResi << "' berhasil diubah menjadi '"
                         << statusBaru << "'." << endl;
                }
            } else {
                cout << "Gagal: Paket dengan nomor resi '" << noResi
                     << "' tidak ditemukan pada daftar aktif kurir." << endl;
            }
        } else if (pilihan == 3) {
            string idAsal, idTujuan;
            cout << "\n--- Alihkan Seluruh Paket Kurir ---" << endl;
            cout << "ID Kurir Berhalangan (Asal) : ";
            getline(cin, idAsal);
            cout << "ID Kurir Pengganti (Tujuan) : ";
            getline(cin, idTujuan);

            int jumlahDialihkan = alihkanSemuaPaket(L, idAsal, idTujuan);
            if (jumlahDialihkan == -1) {
                cout << "Gagal: Kurir asal atau kurir tujuan tidak ditemukan." << endl;
            } else if (jumlahDialihkan == -2) {
                cout << "Gagal: Kurir asal dan kurir tujuan tidak boleh sama." << endl;
            } else if (jumlahDialihkan == -3) {
                cout << "Gagal: Wilayah kurir asal dan kurir tujuan harus sama." << endl;
            } else if (jumlahDialihkan == 0) {
                cout << "Kurir asal tidak memiliki paket untuk dialihkan." << endl;
            } else {
                updateKurirBST(root, idAsal, idTujuan);
                cout << "Berhasil mengalihkan " << jumlahDialihkan << " paket dari kurir '"
                     << idAsal << "' ke kurir '" << idTujuan << "'." << endl;
            }
        } else if (pilihan == 4) {
            cout << "\n--- Kurir dengan Total Berat Paket Terbesar ---" << endl;
            tampilKurirBeratTerbesar(L);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}
