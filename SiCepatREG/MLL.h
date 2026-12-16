#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

/* Deklarasi tipe data record untuk Parent (Kurir) dan Child (Paket) */
struct Kurir {
    string id;
    string nama;
    string wilayah;
};

struct Paket {
    string noResi;
    string penerima;
    string alamat;
    float berat;
    string status;
};

typedef Kurir infotypeinduk;
typedef Paket infotypeanak;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

/* Definisi elemen dan list anak (Child: Paket) */
struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

/* Definisi elemen dan list induk (Parent: Kurir) - Model MLL-00 (1-to-N) */
struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

// Pengecekan apakah list kosong
bool ListEmpty(listinduk L);
/* I.S. L terdefinisi
   F.S. mengembalikan true jika list induk kosong (L.first == nullptr), false jika tidak */

bool ListEmptyAnak(listanak L);
/* I.S. L terdefinisi
   F.S. mengembalikan true jika list anak kosong (L.first == nullptr), false jika tidak */

// Pembuatan list kosong
void CreateList(listinduk &L);
/* I.S. sembarang
   F.S. terbentuk list induk kosong (L.first == nullptr dan L.last == nullptr) */

void CreateListAnak(listanak &L);
/* I.S. sembarang
   F.S. terbentuk list anak kosong (L.first == nullptr dan L.last == nullptr) */

// Manajemen memori
address alokasi(infotypeinduk X);
/* I.S. X terdefinisi
   F.S. mengembalikan address elemen induk baru dengan info X, lanak kosong,
        next dan prev bernilai nullptr */

address_anak alokasiAnak(infotypeanak X);
/* I.S. X terdefinisi
   F.S. mengembalikan address_anak elemen anak baru dengan info X,
        next dan prev bernilai nullptr */

void dealokasi(address P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */

void dealokasiAnak(address_anak P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */

// Pencarian elemen list dasar
address findElm(listinduk L, infotypeinduk X);
/* I.S. L dan X terdefinisi (X.id sebagai kunci pencarian)
   F.S. mengembalikan address elemen induk dengan P->info.id == X.id jika ada,
        atau nullptr jika tidak ditemukan */

address_anak findElm(listanak Lanak, infotypeanak X);
/* I.S. Lanak dan X terdefinisi (X.noResi sebagai kunci pencarian)
   F.S. mengembalikan address_anak elemen anak dengan P->info.noResi == X.noResi jika ada,
        atau nullptr jika tidak ditemukan */

bool fFindElm(listinduk L, address P);
/* I.S. L dan P terdefinisi
   F.S. mengembalikan true jika elemen beralamat P ada di list induk L, false jika tidak */

bool fFindElmanak(listanak Lanak, address_anak P);
/* I.S. Lanak dan P terdefinisi
   F.S. mengembalikan true jika elemen beralamat P ada di list anak Lanak, false jika tidak */

address findBefore(listinduk L, address P);
/* I.S. L dan P terdefinisi
   F.S. mengembalikan address elemen sebelum P pada list induk L,
        atau nullptr jika P berada di awal list atau tidak ditemukan */

address_anak findBeforeAnak(listanak Lanak, address_anak P);
/* I.S. Lanak dan P terdefinisi
   F.S. mengembalikan address_anak elemen sebelum P pada list anak Lanak,
        atau nullptr jika P berada di awal list atau tidak ditemukan */

// Penambahan elemen list dasar
void insertFirst(listinduk &L, address P);
/* I.S. L mungkin kosong, P sudah dialokasikan
   F.S. elemen beralamat P ditempatkan pada awal list induk L */

void insertAfter(listinduk &L, address P, address Prec);
/* I.S. L tidak kosong, P sudah dialokasikan, Prec adalah alamat salah satu elemen L
   F.S. elemen beralamat P ditempatkan sesudah elemen beralamat Prec */

void insertLast(listinduk &L, address P);
/* I.S. L mungkin kosong, P sudah dialokasikan
   F.S. elemen beralamat P ditempatkan pada akhir list induk L */

void insertFirstAnak(listanak &L, address_anak P);
/* I.S. L mungkin kosong, P sudah dialokasikan
   F.S. elemen beralamat P ditempatkan pada awal list anak L */

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
/* I.S. L tidak kosong, P sudah dialokasikan, Prec adalah alamat salah satu elemen L
   F.S. elemen beralamat P ditempatkan sesudah elemen beralamat Prec */

void insertLastAnak(listanak &L, address_anak P);
/* I.S. L mungkin kosong, P sudah dialokasikan
   F.S. elemen beralamat P ditempatkan pada akhir list anak L */

// Penghapusan elemen list dasar
void delFirst(listinduk &L, address &P);
/* I.S. L tidak kosong
   F.S. P adalah alamat elemen pertama list induk sebelum dihapus,
        elemen pertama terlepas dari L dan L mungkin menjadi kosong */

void delLast(listinduk &L, address &P);
/* I.S. L tidak kosong
   F.S. P adalah alamat elemen terakhir list induk sebelum dihapus,
        elemen terakhir terlepas dari L dan L mungkin menjadi kosong */

void delAfter(listinduk &L, address &P, address Prec);
/* I.S. L tidak kosong, Prec adalah elemen list yang memiliki successor
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list induk L */

void delP(listinduk &L, infotypeinduk X);
/* I.S. L terdefinisi, X.id adalah kunci elemen induk yang ingin dihapus
   F.S. jika elemen induk dengan id == X.id ditemukan, seluruh elemen anaknya
        didealokasi lalu elemen induk dihapus dan didealokasi; jika tidak ada, L tetap */

void delFirstAnak(listanak &L, address_anak &P);
/* I.S. L tidak kosong
   F.S. P adalah alamat elemen pertama list anak sebelum dihapus,
        elemen pertama terlepas dari L dan L mungkin menjadi kosong */

void delLastAnak(listanak &L, address_anak &P);
/* I.S. L tidak kosong
   F.S. P adalah alamat elemen terakhir list anak sebelum dihapus,
        elemen terakhir terlepas dari L dan L mungkin menjadi kosong */

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
/* I.S. L tidak kosong, Prec adalah elemen list anak yang memiliki successor
   F.S. P adalah alamat dari Prec->next, menghapus Prec->next dari list anak L */

void delPAnak(listanak &L, infotypeanak X);
/* I.S. L terdefinisi, X.noResi adalah kunci elemen anak yang ingin dihapus
   F.S. jika elemen anak dengan noResi == X.noResi ditemukan, elemen dihapus
        dan didealokasi; jika tidak ada, L tetap */

// Proses semua elemen list dasar
void printInfo(listinduk L);
/* I.S. L mungkin kosong
   F.S. menampilkan seluruh data parent (kurir) beserta seluruh child (paket) miliknya */

int nbList(listinduk L);
/* I.S. L terdefinisi
   F.S. mengembalikan jumlah elemen parent pada list induk L */

void printInfoAnak(listanak Lanak);
/* I.S. Lanak mungkin kosong
   F.S. menampilkan seluruh data child (paket) pada list anak Lanak */

int nbListAnak(listanak Lanak);
/* I.S. Lanak terdefinisi
   F.S. mengembalikan jumlah elemen child pada list anak Lanak */

float hitungTotalBeratKurir(listanak Lanak);
/* I.S. Lanak terdefinisi
   F.S. mengembalikan jumlah total berat (kg) dari seluruh paket pada Lanak */

// Proses terhadap keseluruhan list
void delAllAnak(listanak &Lanak);
/* I.S. Lanak terdefinisi
   F.S. semua elemen pada list anak Lanak dihapus dan didealokasi hingga Lanak kosong */

void delAll(listinduk &L);
/* I.S. L terdefinisi
   F.S. semua elemen parent beserta seluruh elemen anak di dalamnya dihapus
        dan didealokasi hingga L kosong */

// Fungsionalitas Umum MLL (Topik 5: Distribusi Paket Kurir)
bool tambahKurir(listinduk &L, infotypeinduk X);
/* I.S. L dan X terdefinisi
   F.S. jika id kurir belum ada di L, elemen kurir dialokasikan dan ditambahkan
        ke L menggunakan insertFirst lalu mengembalikan true;
        jika id sudah ada, L tetap dan mengembalikan false */

bool tambahPaketKeKurir(listinduk &L, string idKurir, infotypeanak X);
/* I.S. L, idKurir, dan X terdefinisi
   F.S. jika kurir ditemukan dan noResi belum terdaftar pada kurir manapun di L,
        elemen paket dialokasikan dan ditambahkan ke lanak kurir menggunakan insertLastAnak
        lalu mengembalikan true; jika gagal, mengembalikan false */

bool hapusKurir(listinduk &L, string idKurir);
/* I.S. L dan idKurir terdefinisi
   F.S. jika kurir dengan idKurir ditemukan, kurir beserta seluruh paket (relasi)
        miliknya dihapus dan didealokasi lalu mengembalikan true;
        jika tidak ditemukan, mengembalikan false */

bool hapusPaketGlobal(listinduk &L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. jika paket dengan noResi ditemukan pada salah satu kurir di L,
        paket beserta relasinya dihapus dan didealokasi lalu mengembalikan true;
        jika tidak ditemukan, mengembalikan false */

bool hapusRelasi(listinduk &L, string idKurir, string noResi);
/* I.S. L, idKurir, dan noResi terdefinisi
   F.S. jika kurir idKurir membawa paket noResi, relasi (paket pada kurir tsb)
        dihapus dan didealokasi lalu mengembalikan true; jika tidak, mengembalikan false */

address_anak findPaketGlobal(listinduk L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. mengembalikan address_anak paket dengan nomor resi noResi di seluruh MLL,
        atau nullptr jika tidak ditemukan */

address findKurirDariPaket(listinduk L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. mengembalikan address kurir (parent) yang membawa paket noResi,
        atau nullptr jika tidak ditemukan */

bool cekRelasi(listinduk L, string idKurir, string noResi);
/* I.S. L, idKurir, dan noResi terdefinisi
   F.S. mengembalikan true jika kurir idKurir membawa paket noResi, false jika tidak */

void printAllChildWithParent(listinduk L);
/* I.S. L mungkin kosong
   F.S. menampilkan seluruh paket (child) beserta data kurir (parent) yang membawanya */

int hitungChildDariParent(listinduk L, string idKurir);
/* I.S. L dan idKurir terdefinisi
   F.S. mengembalikan jumlah paket dari kurir idKurir,
        atau -1 jika kurir tidak ditemukan */

int hitungParentDariChild(listinduk L, string noResi);
/* I.S. L dan noResi terdefinisi
   F.S. mengembalikan jumlah kurir (parent) yang membawa paket noResi
        (pada MLL-00 bernilai 1 jika ditemukan, 0 jika tidak ditemukan) */

#endif // MLL_H_INCLUDED
