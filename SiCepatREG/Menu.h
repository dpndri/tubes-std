#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include <iostream>
#include <string>
#include "Distribusi.h"

using namespace std;

// Subprogram Pembacaan Input Angka
void bacaBilangan(int &x);
/* I.S. x sembarang, input pengguna tersedia di cin
   F.S. x berisi bilangan bulat yang dibaca dari satu baris input;
        jika input kosong atau bukan bilangan bulat yang valid, x = -1 dan buffer dibersihkan;
        jika input sudah habis (EOF), x = 0 */

void bacaBerat(float &x);
/* I.S. x sembarang, input pengguna tersedia di cin
   F.S. x berisi bilangan real yang dibaca dari satu baris input;
        jika input kosong, bukan bilangan yang valid (termasuk terlalu besar),
        atau input sudah habis (EOF), x = -1 dan buffer dibersihkan */

bool teksKosong(string s);
/* I.S. s terdefinisi
   F.S. mengembalikan true jika s kosong atau hanya berisi spasi/tab, false jika tidak */

// Subprogram Menu Interaktif
void menuMLL(listinduk &L, adrBST &root);
/* I.S. L dan root terdefinisi
   F.S. menjalankan sub-menu fungsionalitas umum MLL dan memperbarui L serta root sesuai operasi */

void menuBST(listinduk L, adrBST &root);
/* I.S. L dan root terdefinisi
   F.S. menjalankan sub-menu fungsionalitas umum BST dan memperbarui root sesuai operasi;
        insert dengan ID kurir yang terdaftar di MLL dan hapus paket yang masih aktif
        di MLL ditolak agar MLL dan BST tetap sinkron */

void menuKhusus(listinduk &L, adrBST &root);
/* I.S. L dan root terdefinisi
   F.S. menjalankan sub-menu fungsionalitas khusus Topik 5 dan memperbarui L serta root sesuai operasi */

#endif // MENU_H_INCLUDED
