# <h1 align="center">Laporan Praktikum Modul 10 - TREE (Bagian Pertama)</h1>
<p align="center">Rista Sania Putri - 109082530026</p>

## Dasar Teori
Tree adalah struktur data non-linear yang digambarkan sebagai graph tak berarah yang terhubung dan tidak mengandung sirkuit. Sebuah tree hanya memiliki satu node tanpa pendahulu yang disebut akar (root), sedangkan setiap node lainnya hanya memiliki satu node pendahulu[1]. Node yang tidak memiliki anak disebut daun (leaf), dan jumlah maksimum node pada satu cabang dari root disebut tinggi atau kedalaman (depth) tree[1]. Karena setiap bagian tree juga berbentuk tree (subtree), operasi pada tree umumnya ditulis secara rekursif.

### A. Rekursif<br/>
Rekursif adalah sub program yang memanggil dirinya sendiri selama kondisi pemanggilan dipenuhi[1]. Penulisan program rekursif biasanya lebih singkat dan mudah dipahami, tetapi membutuhkan memori dan waktu tambahan untuk menyimpan activation record di setiap pemanggilan[1].

#### 1. Kondisi berhenti (base case)
Sub program rekursif harus memiliki kondisi khusus (special condition) yang membuat pemanggilan dirinya berhenti[1]. Pada tree, kondisi ini biasanya terjadi saat node bernilai Nil.

#### 2. Pemanggilan rekursif
Jika kondisi khusus belum terpenuhi, sub program memanggil dirinya sendiri dengan parameter yang sesuai[1], misalnya dengan subtree kiri atau subtree kanan.

#### 3. Kapan digunakan
Rekursif umumnya dipakai untuk masalah yang langkah penyelesaiannya terpola atau teratur, seperti pencarian (searching)[1].

### B. Binary Search Tree<br/>
Binary tree adalah tree yang setiap node-nya memiliki paling banyak dua anak, yaitu anak kiri dan anak kanan[1][2]. Binary Search Tree (BST) adalah binary tree yang terurut: nilai setiap node lebih besar dari semua node di subtree kirinya dan lebih kecil dari semua node di subtree kanannya[2]. Pada BST yang seimbang, operasi pencarian, penyisipan, dan penghapusan berjalan rata-rata O(log n), tetapi dapat menurun menjadi O(n) jika tree condong ke satu sisi[2].

#### 1. Insert
Jika nilai yang dimasukkan lebih kecil dari node, nilai disisipkan pada subtree kiri; jika lebih besar, disisipkan pada subtree kanan[1].

#### 2. Search
Nilai yang dicari dibandingkan dengan root. Pointer berpindah ke anak kiri jika nilai yang dicari lebih kecil, atau ke anak kanan jika lebih besar. Pencarian berhenti saat nilai ditemukan atau pointer bernilai NULL[1].

#### 3. Traversal
Traversal adalah cara mengunjungi seluruh node tree. Pre-order mengunjungi root, subtree kiri, lalu subtree kanan; in-order mengunjungi subtree kiri, root, lalu subtree kanan; post-order mengunjungi subtree kiri, subtree kanan, lalu root[1]. Pada BST, in-order menghasilkan data yang terurut dari kecil ke besar[2]. Ketiga cara traversal tersebut mengunjungi jumlah node yang sama[3].

## Guided 

### 1. Rekursif 

#### rekursif.h
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

int pangkat_2(int x);

#endif
```

#### rekursif.cpp
```C++
#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1;
    } else {
        return 2 * pangkat_2(x -1);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }
    return 0;
}
```
Program ini dipisah menjadi tiga file: rekursif.h berisi prototipe fungsi, rekursif.cpp berisi implementasinya, dan main.cpp berisi program utama. Fungsi pangkat_2 menghitung 2 pangkat x secara rekursif berdasarkan rumus 2^x = 2 * 2^(x-1). Kondisi berhenti ada saat x = 0, yang mengembalikan nilai 1. Selama x belum 0, fungsi memanggil dirinya sendiri dengan x - 1. Sebagai contoh, pangkat_2(5) dihitung sebagai 2 * 2 * 2 * 2 * 2 * 1 = 32. Di main.cpp ada pengecekan input supaya x tidak negatif, karena nilai negatif tidak akan pernah mencapai kondisi berhenti dan membuat rekursi berjalan terus.

### 2. BST

#### bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

#### bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

#### main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;    
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program ini membuat Binary Search Tree dengan menu interaktif. insertNode memasukkan angka secara rekursif (lebih kecil ke kiri, lebih besar ke kanan), dan searchByData mencari angka sekaligus menampilkan parent, sibling, dan child-nya. Isi tree bisa ditampilkan secara pre-order, in-order, atau post-order. deleteNode menghapus node; jika node punya dua anak, posisinya diganti oleh node paling kiri dari subtree kanan. Selain itu ada size untuk menghitung jumlah node, height untuk tinggi tree, mostLeft/mostRight untuk nilai terkecil/terbesar, dan deleteTree untuk menghapus seluruh tree.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list di dalam file "bstree.h", implementasinya di "bstree.cpp", dan cobalah hasil implementasi ADT pada file "main.cpp"

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

// In-order: kiri - akar - kanan (hasilnya terurut menaik)
void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan10_modul10/Output%201_1.png?raw=true)


Program membuat ADT BST dengan node berisi info, left, dan right. Fungsi alokasi membuat node baru, sedangkan insertNode memasukkan data secara rekursif: nilai lebih kecil ke kiri, lebih besar ke kanan, dan nilai duplikat diabaikan. Karena itu angka 6 yang dimasukkan dua kali hanya tersimpan sekali. Fungsi findNode mencari node dengan menelusuri satu jalur sesuai aturan BST. Fungsi printInorder mencetak subtree kiri, root, lalu subtree kanan, sehingga data yang dimasukkan acak (1, 2, 6, 4, 5, 3, 6, 7) tercetak terurut 1 - 2 - 3 - 4 - 5 - 6 - 7 -.

### 2. Buatlah fungsi untuk menghitung jumlah node (hitungJumlahNode), total info (hitungTotalInfo), dan kedalaman maksimal (hitungKedalaman) dari BST

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    return (kiri > kanan) ? kiri : kanan;
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan10_modul10/Output%202_1.png?raw=true)


Ketiga fungsi ditulis secara rekursif dengan kondisi berhenti saat node bernilai Nil. hitungJumlahNode menjumlahkan 1 (node saat ini) dengan jumlah node subtree kiri dan kanan, sehingga hasilnya 7. hitungTotalInfo memakai parameter start sebagai penampung jumlah sementara, sehingga hasilnya 1+2+3+4+5+6+7 = 28. hitungKedalaman menambah start sebanyak 1 setiap turun satu level, lalu mengambil nilai terbesar dari subtree kiri dan kanan. Jalur terpanjang adalah 1 → 2 → 6 → 4 → 3 (atau 5), sehingga kedalamannya 5.

### 3. Print tree secara pre-order dan post-order 

#### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

void printPreorder(address root);
void printPostorder(address root);

#endif
```

#### bstree.cpp
```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

// In-order: kiri - akar - kanan (hasilnya terurut menaik)
void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

// Pre-order: akar - kiri - kanan
void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

// Post-order: kiri - kanan - akar
void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan10_modul10/Output%203_1.png?raw=true)


Tree dibangun dengan urutan insert 6, 4, 7, 2, 5, 1, 3 sehingga bentuknya sama dengan Gambar 10-18 (root 6, anak kiri 4, anak kanan 7, dan seterusnya). printPreorder mencetak node terlebih dahulu sebelum subtree kiri dan kanan, sehingga hasilnya 6 - 4 - 2 - 1 - 3 - 5 - 7. printPostorder mencetak subtree kiri dan kanan terlebih dahulu, baru node-nya, sehingga root 6 tercetak paling akhir: 1 - 3 - 2 - 5 - 4 - 7 - 6. Perbedaan kedua fungsi hanya terletak pada posisi perintah cout.

## Kesimpulan
Pada praktikum ini ADT Binary Search Tree berhasil diimplementasikan menggunakan linked list di C++. Aturan BST (nilai kecil ke kiri, nilai besar ke kanan) membuat traversal in-order selalu menghasilkan data yang terurut. Fungsi rekursif memudahkan operasi pada tree seperti insert, pencarian, menghitung jumlah node (7), total info (28), dan kedalaman (5). Traversal pre-order, in-order, dan post-order hanya berbeda pada urutan kapan node dikunjungi terhadap subtree kiri dan kanannya.

## Referensi
[1] Fakultas Informatika Telkom University. Modul Praktikum Struktur Data: Modul 10 Tree (Bagian Pertama). Bandung: Telkom University.
<br>[2] Badriya, S., Azzahra, H. A., & Kusuma, B. A. (2026). Optimasi Pencarian Data Santri Menggunakan Algoritma Binary Search Tree di PPM Al-Islam. DNS - Digital Nexus Systematic Journal, 2(1), 32-38. Diakses pada 8 Desember 2026 melalui https://jurnal.unimugo.ac.id/index.php/DNS/article/download/11/1/43.
<br>[3] Side, S., & Nur, N. (2014). Comparison of Pre Order, In Order, and Post Order Visits on Searching Data on Binary Tree. Jurnal Matematika dan Statistika serta Aplikasinya (Jurnal MSA), 2(2). Diakses pada 8 Desember 2026 melalui https://garuda.kemdiktisaintek.go.id/documents/detail/388635.
