## <h1 align="center">Laporan Praktikum Modul 8 - Queue</h1>
<p align="center">Rista Sania Putri - 109082530026</p>

## Dasar Teori
Queue atau antrean adalah struktur data linear yang mengikuti prinsip FIFO (First In First Out), yaitu elemen yang pertama masuk akan menjadi elemen yang pertama keluar [1]. Penambahan elemen dilakukan di ujung belakang (tail), sedangkan penghapusan elemen dilakukan di ujung depan (head) [1]. Pada representasi tabel (array), jumlah elemen queue terbatas dan tidak ada manajemen memori, berbeda dengan representasi pointer yang jumlah elemennya tidak terbatas [1].

### A. Operasi Dasar Queue<br/>
Queue pada praktikum ini dibentuk sebagai ADT (Abstract Data Type) yang terdiri dari array info berukuran 5, serta penanda head dan tail. Saat queue kosong, head dan tail bernilai -1.
#### 1. createQueue
Membentuk queue kosong dengan mengisi head = -1 dan tail = -1.
#### 2. isEmptyQueue dan isFullQueue
isEmptyQueue bernilai benar jika head dan tail sama-sama -1. isFullQueue bernilai benar jika tidak ada lagi tempat untuk elemen baru, dan kondisinya bergantung pada alternatif yang dipakai.
#### 3. enqueue, dequeue, dan printInfo
enqueue menambah elemen di tail, dequeue mengambil elemen di head, dan printInfo menampilkan posisi head, tail, serta isi queue.

### B. Alternatif Representasi Queue dengan Array<br/>
Ada tiga alternatif mekanisme queue pada representasi tabel [1].
#### 1. Alternatif 1 (head diam, tail bergerak)
head selalu berada di indeks pertama jika queue tidak kosong, dan tail menunjuk elemen terakhir. Penambahan elemen dilakukan dengan memajukan tail. Pada penghapusan, elemen head diambil, lalu semua elemen digeser ke kiri dan tail mundur. Cara ini mencerminkan orang yang mengantre di dunia nyata, tetapi tidak efisien karena ada pergeseran elemen [1].
#### 2. Alternatif 2 (head bergerak, tail bergerak)
Pada penghapusan, hanya head yang dimajukan tanpa menggeser elemen. Akibatnya bisa terjadi kondisi penuh "semu", yaitu tail sudah di ujung array padahal masih ada tempat kosong di depan head. Pada kondisi itu, elemen digeser ke kiri saat penambahan elemen [1].
#### 3. Alternatif 3 (head dan tail berputar)
Array dianggap melingkar, sehingga jika tail sudah di ujung tetapi masih ada tempat kosong di depan, tail berputar ke indeks awal dan tidak perlu ada pergeseran elemen [1]. Dalam C++ hal ini dilakukan dengan operasi modulo (% MAKSIMAL).

## Guided 

### 1. Queue

#### queue.h
```C++
#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotype;
typedef struct elmQ *address;

struct elmQ{
   infotype info;
   address next;
};

struct queue {
   address head, tail;
};

boolean isEmpty(queue Q);
void CreateQueue(queue &Q);
address alokasi(infotype X);
void dealokasi(address P);
address findElm(queue Q, infotype X);
boolean fFindElm(queue Q, address P);
void insert(queue &Q, address P);
void deleteQueue(queue &Q, address &P);
void printInfo(queue Q);
int nbList(queue Q);
void delAll(queue &Q);

#endif
```
#### queue.cpp
```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) { //enqueue
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) { //dequeue
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}
```
#### main.cpp
```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    queue Q;
    address P; 

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}
```
Guided 1 membuat queue dengan representasi pointer (linked list). Fungsi insert menambah elemen di tail (enqueue) dan deleteQueue mengambil elemen di head (dequeue), sehingga berlaku prinsip FIFO. Elemen 5, 2, 7 dimasukkan berurutan, lalu elemen yang keluar pertama adalah 5. Fungsi findElm dan fFindElm mencari elemen, nbList menghitung jumlah elemen, dan delAll menghapus seluruh isi queue. Berbeda dengan array, jumlah elemennya tidak terbatas.

### 2. Queue-array

#### queue-array.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif
```
#### queue-array.cpp
```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

// Pick one: 1 = Linear Statis, 2 = Linear Dinamis, 3 = Circular
#define IMPL 1

bool isEmpty(queue Q){
    return (Q.head == -1 && Q.tail == -1);
}

void CreateQueue(queue &Q){
    Q.head = -1;
    Q.tail = -1;
}

// ---------- isFull ----------
#if IMPL == 1
bool isFull(queue Q){
    return Q.tail == MAKSIMAL - 1;
}
#elif IMPL == 2
bool isFull(queue Q){
    return Q.head == 0 && Q.tail == MAKSIMAL - 1;
}
#else
bool isFull(queue Q){
    return (Q.tail + 1) % MAKSIMAL == Q.head;
}
#endif

// ---------- enQueue ----------
#if IMPL == 1
void enQueue(queue &Q, string nama){
    if(isFull(Q)){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q)){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}
#elif IMPL == 2
void enQueue(queue &Q, string nama){
    if(isFull(Q)){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q)){
            Q.head = Q.tail = 0;
        } else {
            if(Q.tail == MAKSIMAL - 1){ // penuh semu, geser elemen ke kiri
                int selisih = Q.head;
                for(int i = Q.head; i <= Q.tail; i++){
                    Q.nama[i - selisih] = Q.nama[i];
                }
                Q.tail = Q.tail - selisih;
                Q.head = 0;
            }
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}
#else
void enQueue(queue &Q, string nama){
    if(isFull(Q)){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q)){
            Q.head = Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAKSIMAL;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}
#endif

// ---------- deQueue ----------
#if IMPL == 1
void deQueue(queue &Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Menghapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] = Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){
            Q.head = -1;
            Q.tail = -1;
        }
    }
}
#elif IMPL == 2
void deQueue(queue &Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Menghapus data " << Q.nama[Q.head] << "..." << endl;
        Q.head++;
        if(Q.head > Q.tail){
            Q.head = -1;
            Q.tail = -1;
        }
    }
}
#else
void deQueue(queue &Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Menghapus data " << Q.nama[Q.head] << "..." << endl;
        if(Q.head == Q.tail){
            Q.head = -1;
            Q.tail = -1;
        } else {
            Q.head = (Q.head + 1) % MAKSIMAL;
        }
    }
}
#endif

// ---------- viewQueue ----------
#if IMPL == 1 || IMPL == 2
void viewQueue(queue Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i - Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}
#else
void viewQueue(queue Q){
    if(isEmpty(Q)){
        cout << "Queue kosong!" << endl;
    } else {
        int i = Q.head;
        int count = 1;
        while(true){
            cout << count << ". " << Q.nama[i] << endl;
            if(i == Q.tail) break;
            i = (i + 1) % MAKSIMAL;
            count++;
        }
    }
    cout << endl;
}
#endif
```
#### main.cpp
```C++
#include "queue-array.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```
Guided 2 membuat queue dengan array berukuran 5 yang menyimpan nama. File queue-array.cpp berisi tiga implementasi yang dipilih lewat #define IMPL (1 = linear statis, 2 = linear dinamis, 3 = circular). Pada output, "Daffa" tidak masuk karena queue sudah penuh, dan deQueue yang keenam menampilkan "Queue kosong!". Ketiga implementasi menghasilkan output yang sama untuk main ini karena queue tidak pernah berputar.


## Unguided 

### 1. Membuat ADT Queue menggunakan array dengan mekanisme Alternatif 1 (head diam, tail bergerak)

#### queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

typedef int infotype;

struct Queue {
    infotype info[MAKSIMAL];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```
#### queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (Q.tail == MAKSIMAL - 1);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    for (int i = Q.head; i < Q.tail; i++) {
        Q.info[i] = Q.info[i + 1];
    }
    Q.tail--;
    if (Q.tail < 0) { 
        Q.head = -1;
        Q.tail = -1;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```
#### main.cpp
```C++
#include <iostream>
#include "queue.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan8_modul8/Output%201_1.png?raw=true)


Pada Alternatif 1, head selalu 0 selama queue tidak kosong. dequeue mengambil elemen di indeks 0, menggeser semua elemen ke kiri, lalu memundurkan tail. Jika elemen habis, head dan tail dikembalikan ke -1. Output ini sama dengan Gambar 8-17 pada modul.

### 2. Membuat ADT Queue dengan mekanisme Alternatif 2 (head bergerak, tail bergerak)

#### queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

typedef int infotype;

struct Queue {
    infotype info[MAKSIMAL];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```
#### queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    // penuh benar-benar jika head di awal dan tail di akhir
    return (Q.head == 0 && Q.tail == MAKSIMAL - 1);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            if (Q.tail == MAKSIMAL - 1) { // penuh "semu", geser elemen ke kiri
                int selisih = Q.head;
                for (int i = Q.head; i <= Q.tail; i++) {
                    Q.info[i - selisih] = Q.info[i];
                }
                Q.head = 0;
                Q.tail = Q.tail - selisih;
            }
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) { // elemen tinggal satu
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head++;
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        for (int i = Q.head; i <= Q.tail; i++) {
            cout << Q.info[i] << " ";
        }
    }
    cout << endl;
}
```
#### main.cpp
```C++
#include <iostream>
#include "queue.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan8_modul8/Output%202_1.png?raw=true)

Pada Alternatif 2, dequeue hanya memajukan head sehingga tidak ada pergeseran elemen (terlihat dari 1 - 2, 2 - 2, dan seterusnya). Jika tail sudah di indeks terakhir tetapi head bukan 0 (penuh "semu"), enqueue menggeser elemen ke kiri terlebih dahulu.

### 3. Membuat ADT Queue dengan mekanisme Alternatif 3 (head dan tail berputar)

#### queue.h
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

typedef int infotype;

struct Queue {
    infotype info[MAKSIMAL];
    int head;
    int tail;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```
#### queue.cpp
```C++
#include "queue.h"

void createQueue(Queue &Q) {
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q) {
    return (Q.head == -1 && Q.tail == -1);
}

bool isFullQueue(Queue Q) {
    return (!isEmptyQueue(Q) && (Q.tail + 1) % MAKSIMAL == Q.head);
}

void enqueue(Queue &Q, infotype x) {
    if (isFullQueue(Q)) {
        cout << "Queue penuh!" << endl;
    } else {
        if (isEmptyQueue(Q)) {
            Q.head = 0;
            Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAKSIMAL; // berputar
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        cout << "Queue kosong!" << endl;
        return -1;
    }
    infotype x = Q.info[Q.head];
    if (Q.head == Q.tail) { // elemen tinggal satu
        Q.head = -1;
        Q.tail = -1;
    } else {
        Q.head = (Q.head + 1) % MAKSIMAL; // berputar
    }
    return x;
}

void printInfo(Queue Q) {
    cout << Q.head << " - " << Q.tail << "\t | ";
    if (isEmptyQueue(Q)) {
        cout << "empty queue";
    } else {
        int i = Q.head;
        while (true) {
            cout << Q.info[i] << " ";
            if (i == Q.tail) break;
            i = (i + 1) % MAKSIMAL;
        }
    }
    cout << endl;
}
```
#### main.cpp
```C++
#include <iostream>
#include "queue.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    Queue Q;
    createQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue info" << endl;
    cout << "----------------------" << endl;
    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan8_modul8/Output%203_1.png?raw=true)

Pada Alternatif 3, head dan tail bergerak melingkar dengan operasi % MAKSIMAL. Output-nya sama dengan Alternatif 2 karena main tidak pernah membuat queue sampai penuh, sehingga tail tidak pernah berputar ke depan. Perbedaannya baru terlihat jika queue diisi sampai indeks terakhir lalu ditambah lagi setelah ada dequeue.

## Kesimpulan
Queue adalah struktur data FIFO yang dapat direpresentasikan dengan array dalam tiga alternatif. Alternatif 1 paling sederhana tetapi tidak efisien karena setiap dequeue menggeser semua elemen. Alternatif 2 menghindari pergeseran pada dequeue, tetapi perlu menangani kondisi penuh "semu". Alternatif 3 (circular queue) memakai ruang array paling efisien karena head dan tail berputar tanpa pergeseran elemen. Ketiganya menghasilkan isi queue yang sama, dan perbedaannya ada pada pergerakan head dan tail.

## Referensi
[1] Modul 08 Struktur Data: Queue. Informatics Lab, Telkom University.
