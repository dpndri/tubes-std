#include <iostream>
#include <string>
#include "Menu.h"

using namespace std;

int main() {
    /* I.S. struktur data belum dibuat
       F.S. menu utama dijalankan hingga pengguna memilih 0 (Keluar),
            lalu seluruh memori MLL dan BST didealokasi */
    listinduk daftarKurir;
    adrBST treePaket;
    int pilihan = -1;

    CreateList(daftarKurir);
    CreateTree(treePaket);

    while (pilihan != 0) {
        cout << "\n==============================================" << endl;
        cout << "   SISTEM DISTRIBUSI PAKET KURIR (MLL & BST)  " << endl;
        cout << "==============================================" << endl;
        cout << "1. Menu Fungsionalitas Umum MLL" << endl;
        cout << "2. Menu Fungsionalitas Umum BST" << endl;
        cout << "3. Menu Fungsionalitas Khusus (Topik 5)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        bacaBilangan(pilihan);

        if (pilihan == 1) {
            menuMLL(daftarKurir, treePaket);
        } else if (pilihan == 2) {
            menuBST(daftarKurir, treePaket);
        } else if (pilihan == 3) {
            menuKhusus(daftarKurir, treePaket);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    delAll(daftarKurir);
    delAllBST(treePaket);
    cout << "Program selesai. Seluruh memori telah dibersihkan." << endl;
    return 0;
}
