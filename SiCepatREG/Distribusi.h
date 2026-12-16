#ifndef DISTRIBUSI_H_INCLUDED
#define DISTRIBUSI_H_INCLUDED

#include <iostream>
#include <string>
#include "MLL.h"
#include "BST.h"

using namespace std;

/* Modul Fungsionalitas Khusus Topik 5 (Distribusi Paket Kurir).
   Berisi aturan bisnis Topik 5 serta sinkronisasi MLL-BST, dibangun di atas
   primitif ADT MLL dan ADT BST tanpa mengubah keduanya. */

// Fungsionalitas Khusus Topik 5 pada MLL
bool ubahStatusPaketMLL(listinduk &L, string noResi, string statusBaru, bool &terhapusDariKurir);
/* I.S. L, noResi, statusBaru terdefinisi; terhapusDariKurir sembarang
   F.S. jika paket ditemukan di L, status paket diubah menjadi statusBaru;
        jika statusBaru == "diterima", paket dihapus dari daftar kurir dan
        terhapusDariKurir = true; sebaliknya terhapusDariKurir = false;
        mengembalikan true jika paket ditemukan, false jika tidak */

int alihkanSemuaPaket(listinduk &L, string idAsal, string idTujuan);
/* I.S. L, idAsal, dan idTujuan terdefinisi
   F.S. jika kurir asal dan tujuan ditemukan, berbeda, memiliki wilayah sama,
        dan kurir asal memiliki paket, seluruh paket dari kurir asal dipindahkan
        ke akhir daftar paket kurir tujuan dan mengembalikan jumlah paket dipindahkan;
        kode kesalahan: -1 (kurir tidak ditemukan), -2 (kurir sama),
        -3 (wilayah berbeda), 0 (kurir asal tidak memiliki paket) */

address cariKurirBeratTerbesar(listinduk L);
/* I.S. L terdefinisi
   F.S. mengembalikan address kurir dengan total berat paket terbesar,
        atau nullptr jika list kurir kosong */

void tampilKurirBeratTerbesar(listinduk L);
/* I.S. L mungkin kosong
   F.S. menampilkan kurir dengan total berat paket terbesar beserta detail total beratnya */

// Operasi Sinkronisasi Pelacakan Paket pada BST
void updateStatusBST(adrBST root, string noResi, string statusBaru);
/* I.S. root, noResi, dan statusBaru terdefinisi
   F.S. jika node dengan key noResi ditemukan pada BST, field status diperbarui menjadi statusBaru */

void updateKurirBST(adrBST root, string idKurirLama, string idKurirBaru);
/* I.S. root, idKurirLama, dan idKurirBaru terdefinisi
   F.S. seluruh node paket aktif (status != "diterima") pada BST yang memiliki
        idKurir == idKurirLama diperbarui menjadi idKurirBaru */

// Subprogram Integrasi MLL & BST
bool kurirDipakaiPaketAktifBST(adrBST root, string idKurir);
/* I.S. root dan idKurir terdefinisi
   F.S. mengembalikan true jika ada node BST berstatus selain "diterima" yang
        mencatat idKurir sebagai kurirnya, false jika tidak ada */

void hapusSemuaPaketKurirDiBST(listanak Lanak, adrBST &root);
/* I.S. Lanak dan root terdefinisi
   F.S. seluruh node pada BST yang nomor resinya berada dalam Lanak dihapus dari BST */

void lacakPaketViaBST(listinduk L, adrBST root, string noResi);
/* I.S. L, root, dan noResi terdefinisi
   F.S. menampilkan hasil pelacakan paket berdasarkan noResi melalui BST
        beserta informasi kurir yang membawanya */

#endif // DISTRIBUSI_H_INCLUDED
