#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

/* Deklarasi record info pelacakan paket pada BST (key = noResi) */
struct InfoBST {
    string noResi;
    string penerima;
    string alamat;
    float berat;
    string status;
    string idKurir;
};

typedef InfoBST infotypeBST;
typedef struct NodeBST *adrBST;
typedef adrBST BinTree;

struct NodeBST {
    infotypeBST info;
    adrBST left;
    adrBST right;
};

// Pengecekan apakah tree kosong
bool EmptyTree(adrBST root);
/* I.S. root terdefinisi
   F.S. mengembalikan true jika tree kosong (root == nullptr), false jika tidak */

// Pembuatan tree kosong
void CreateTree(adrBST &root);
/* I.S. sembarang
   F.S. terbentuk tree kosong (root == nullptr) */

// Manajemen memori
adrBST alokasiBST(infotypeBST X);
/* I.S. X terdefinisi
   F.S. mengembalikan adrBST node baru dengan info X, left dan right bernilai nullptr */

void dealokasiBST(adrBST P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan node P dikembalikan ke sistem */

// Fungsionalitas Umum BST
void insertNode(adrBST &root, infotypeBST X);
/* I.S. root mungkin kosong, X terdefinisi (X.noResi sebagai key)
   F.S. jika X.noResi belum ada pada BST, node baru dengan info X disisipkan
        sesuai aturan Binary Search Tree; jika key duplikat, tree tetap */

adrBST findNode(adrBST root, string noResi);
/* I.S. root dan noResi terdefinisi
   F.S. mengembalikan adrBST node dengan info.noResi == noResi jika ditemukan,
        atau nullptr jika tidak ditemukan */

void deleteNode(adrBST &root, string noResi);
/* I.S. root mungkin kosong, noResi terdefinisi
   F.S. jika node dengan key noResi ditemukan, node dihapus dari BST dengan
        menangani kasus daun (0 anak), satu anak, dan dua anak (in-order successor) */

void printPreOrder(adrBST root);
/* I.S. root mungkin kosong
   F.S. menampilkan seluruh node pada BST dengan urutan Pre-Order (Root, Left, Right) */

void printInOrder(adrBST root);
/* I.S. root mungkin kosong
   F.S. menampilkan seluruh node pada BST dengan urutan In-Order (Left, Root, Right) */

void printPostOrder(adrBST root);
/* I.S. root mungkin kosong
   F.S. menampilkan seluruh node pada BST dengan urutan Post-Order (Left, Right, Root) */

adrBST findMin(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan adrBST node dengan key noResi terkecil (paling kiri),
        atau nullptr jika tree kosong */

adrBST findMax(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan adrBST node dengan key noResi terbesar (paling kanan),
        atau nullptr jika tree kosong */

int hitungTinggi(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan tinggi (kedalaman maksimal) pohon biner (0 jika kosong) */

int hitungJumlahNode(adrBST root);
/* I.S. root mungkin kosong
   F.S. mengembalikan jumlah total node yang ada di dalam BST */

void delAllBST(adrBST &root);
/* I.S. root mungkin kosong
   F.S. seluruh node pada BST didealokasi dan root bernilai nullptr */

#endif // BST_H_INCLUDED
