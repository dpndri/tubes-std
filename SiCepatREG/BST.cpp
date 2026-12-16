#include "BST.h"

// Pengecekan apakah tree kosong
bool EmptyTree(adrBST root) {
    /* I.S. root terdefinisi
       F.S. mengembalikan true jika BST kosong, false jika tidak */
    return (root == nullptr);
}

// Pembuatan tree kosong
void CreateTree(adrBST &root) {
    /* I.S. sembarang
       F.S. terbentuk BST kosong dengan root bernilai nullptr */
    root = nullptr;
}

// Manajemen memori
adrBST alokasiBST(infotypeBST X) {
    /* I.S. X terdefinisi
       F.S. mengembalikan alamat node BST baru dengan info X dan anak nullptr */
    adrBST P = new NodeBST;
    P->info = X;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void dealokasiBST(adrBST P) {
    /* I.S. P terdefinisi
       F.S. memori yang digunakan P dikembalikan ke sistem */
    delete P;
}

// Fungsionalitas Umum BST
void insertNode(adrBST &root, infotypeBST X) {
    /* I.S. root mungkin kosong, X terdefinisi
       F.S. node dengan info X disisipkan sesuai aturan BST berdasarkan key noResi */
    if (root == nullptr) {
        root = alokasiBST(X);
    } else if (X.noResi < root->info.noResi) {
        insertNode(root->left, X);
    } else if (X.noResi > root->info.noResi) {
        insertNode(root->right, X);
    }
}

adrBST findNode(adrBST root, string noResi) {
    /* I.S. root dan noResi terdefinisi
       F.S. mengembalikan alamat node dengan key noResi, atau nullptr jika tidak ada */
    adrBST hasil = nullptr;
    if (root != nullptr) {
        if (noResi == root->info.noResi) {
            hasil = root;
        } else if (noResi < root->info.noResi) {
            hasil = findNode(root->left, noResi);
        } else {
            hasil = findNode(root->right, noResi);
        }
    }
    return hasil;
}

void deleteNode(adrBST &root, string noResi) {
    /* I.S. root mungkin kosong, noResi terdefinisi
       F.S. node dengan key noResi dihapus (kasus daun, 1 anak, atau 2 anak) */
    if (root != nullptr) {
        if (noResi < root->info.noResi) {
            deleteNode(root->left, noResi);
        } else if (noResi > root->info.noResi) {
            deleteNode(root->right, noResi);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                /* Kasus 1: Node adalah daun (tidak memiliki anak) */
                dealokasiBST(root);
                root = nullptr;
            } else if (root->left == nullptr) {
                /* Kasus 2a: Node hanya memiliki satu anak (anak kanan) */
                adrBST temp = root;
                root = root->right;
                dealokasiBST(temp);
            } else if (root->right == nullptr) {
                /* Kasus 2b: Node hanya memiliki satu anak (anak kiri) */
                adrBST temp = root;
                root = root->left;
                dealokasiBST(temp);
            } else {
                /* Kasus 3: Node memiliki dua anak (gunakan in-order successor) */
                adrBST succ = findMin(root->right);
                root->info = succ->info;
                deleteNode(root->right, succ->info.noResi);
            }
        }
    }
}

void printPreOrder(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. menampilkan node BST secara Pre-Order (Root, Left, Right) */
    if (root != nullptr) {
        cout << " - [Resi: " << root->info.noResi
             << " | Penerima: " << root->info.penerima
             << " | Berat: " << root->info.berat << " kg"
             << " | Status: " << root->info.status
             << " | ID Kurir: " << root->info.idKurir << "]" << endl;
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printInOrder(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. menampilkan node BST secara In-Order (Left, Root, Right) */
    if (root != nullptr) {
        printInOrder(root->left);
        cout << " - [Resi: " << root->info.noResi
             << " | Penerima: " << root->info.penerima
             << " | Berat: " << root->info.berat << " kg"
             << " | Status: " << root->info.status
             << " | ID Kurir: " << root->info.idKurir << "]" << endl;
        printInOrder(root->right);
    }
}

void printPostOrder(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. menampilkan node BST secara Post-Order (Left, Right, Root) */
    if (root != nullptr) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << " - [Resi: " << root->info.noResi
             << " | Penerima: " << root->info.penerima
             << " | Berat: " << root->info.berat << " kg"
             << " | Status: " << root->info.status
             << " | ID Kurir: " << root->info.idKurir << "]" << endl;
    }
}

adrBST findMin(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. mengembalikan alamat node dengan key terkecil atau nullptr jika kosong */
    adrBST hasil = nullptr;
    if (root != nullptr) {
        if (root->left == nullptr) {
            hasil = root;
        } else {
            hasil = findMin(root->left);
        }
    }
    return hasil;
}

adrBST findMax(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. mengembalikan alamat node dengan key terbesar atau nullptr jika kosong */
    adrBST hasil = nullptr;
    if (root != nullptr) {
        if (root->right == nullptr) {
            hasil = root;
        } else {
            hasil = findMax(root->right);
        }
    }
    return hasil;
}

int hitungTinggi(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. mengembalikan tinggi maksimal BST (0 jika kosong) */
    int tinggi = 0;
    if (root != nullptr) {
        int tinggiKiri = hitungTinggi(root->left);
        int tinggiKanan = hitungTinggi(root->right);
        if (tinggiKiri > tinggiKanan) {
            tinggi = 1 + tinggiKiri;
        } else {
            tinggi = 1 + tinggiKanan;
        }
    }
    return tinggi;
}

int hitungJumlahNode(adrBST root) {
    /* I.S. root mungkin kosong
       F.S. mengembalikan jumlah seluruh node pada BST */
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
    return jumlah;
}

void delAllBST(adrBST &root) {
    /* I.S. root mungkin kosong
       F.S. seluruh node pada BST didealokasi secara post-order dan root menjadi nullptr */
    if (root != nullptr) {
        delAllBST(root->left);
        delAllBST(root->right);
        dealokasiBST(root);
        root = nullptr;
    }
}
