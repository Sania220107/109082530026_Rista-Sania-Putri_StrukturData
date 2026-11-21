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