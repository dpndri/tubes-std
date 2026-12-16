# SiCepatREG: Sistem Distribusi Paket Kurir

![C++11](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Code::Blocks](https://img.shields.io/badge/IDE-Code%3A%3ABlocks-41AD48)

Tugas Besar Struktur Data Topik 5: aplikasi CLI untuk mengelola kurir dan paket dengan Multi Linked List (MLL-00) dan Binary Search Tree.

## Fitur

- Kelola kurir (parent) dan paket (child): tambah, cari, hapus, tampilkan, dan hitung relasi.
- Pelacakan paket lewat BST dengan nomor resi sebagai key: insert, cari, hapus, traversal, dan statistik pohon.
- Ubah status paket; paket berstatus `diterima` dihapus dari daftar kurir.
- Alihkan seluruh paket ke kurir lain di wilayah yang sama.
- Cari kurir dengan total berat paket terbesar.

## Struktur File

```text
SiCepatREG/
├── main.cpp                program utama
├── Menu.h / Menu.cpp       menu interaktif dan validasi input
├── MLL.h / MLL.cpp         ADT Multi Linked List
├── BST.h / BST.cpp         ADT Binary Search Tree
├── Distribusi.h / .cpp     fitur khusus Topik 5 dan sinkronisasi MLL-BST
└── SiCepatREG.cbp          proyek Code::Blocks
dokumen/
└── DOKUMENTASI.docx        dokumentasi kode
```

## Cara Menjalankan

Buka `SiCepatREG/SiCepatREG.cbp` di Code::Blocks, lalu pilih **Build and run**.

Lewat terminal (perlu `g++`):

```bash
git clone https://github.com/dpndri/tubes-std.git
cd tubes-std/SiCepatREG
g++ -std=c++11 *.cpp -o sicepat
./sicepat
```

## Tim

- Muhammad Irgie Dapiandri ([@dpndri](https://github.com/dpndri))
- Adrian Hermawan
- Fikri Ahmad Fadilah
