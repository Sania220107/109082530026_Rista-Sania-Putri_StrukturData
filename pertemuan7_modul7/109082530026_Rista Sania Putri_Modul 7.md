# <h1 align="center">Laporan Praktikum Modul 7 - Stack</h1>
<p align="center">Rista Sania Putri - 109082530026</p>

## Dasar Teori
Stack atau tumpukan adalah salah satu bentuk struktur data yang prinsip operasinya seperti tumpukan benda, yaitu elemen yang bisa diambil lebih dulu adalah elemen yang paling atas atau elemen yang terakhir kali dimasukkan. Prinsip ini disebut LIFO (Last In First Out) [1]. Komponen stack pada dasarnya sama dengan komponen pada singly linked list, hanya saja akses pada stack hanya bisa dilakukan pada awal stack saja, yaitu elemen paling atas yang disebut Top [1].

### A. Stack dengan Representasi Pointer<br/>
Pada representasi pointer, stack terdiri dari elemen-elemen yang saling terkait. Setiap elemen menyimpan data (info) dan pointer ke elemen berikutnya (next), sedangkan stack hanya menyimpan satu pointer yaitu Top [1].
#### 1. Konsep LIFO
Elemen yang terakhir dimasukkan menjadi elemen paling atas dan menjadi elemen pertama yang diambil [1].
#### 2. Push
Push adalah operasi menyisipkan elemen pada tumpukan data. Operasi ini sama dengan insert first pada list biasa [1].
#### 3. Pop
Pop adalah operasi pengambilan data pada stack. Operasi ini mirip dengan delete first pada list linear, karena elemen yang diakses adalah elemen paling atas atau elemen paling awal saja [1].

### B. Stack dengan Representasi Tabel (Array)<br/>
Representasi tabel pada prinsipnya sama dengan representasi pointer. Perbedaannya terletak pada pendeklarasian struktur datanya, yaitu menggunakan array berindeks dan jumlah tumpukan yang terbatas [1].
#### 1. Indeks Top dan Imax
Posisi elemen paling atas ditunjukkan oleh indeks Top, sedangkan kapasitas maksimum stack ditunjukkan oleh Imax. Stack dalam keadaan kosong ketika Top = 0 [1].
#### 2. Push dan Pop pada Array
Push dilakukan dengan menggeser Top ke indeks berikutnya (Top = Top + 1) lalu mengisi data pada indeks tersebut. Pop dilakukan dengan mengambil data pada indeks Top, kemudian Top bergeser ke indeks sebelumnya (Top = Top - 1) [1].
#### 3. Primitif Stack
Primitif pada stack representasi tabel antara lain createStack(), isEmpty(), dan fungsi pencarian. Pada representasi tabel tidak diperlukan manajemen memori seperti alokasi dan dealokasi [1].

## Guided 

### 1. Stack dengan Representasi Tabel (Array)
#### stack.h
```C++
#ifndef STACK_H_INCLUDED 
#define STACK_H_INCLUDED  

#include <iostream>
using namespace std;

struct infotype {
    char nim[20];  
    char nama[20]; 
}; 

struct Stack {  
    infotype info[10];  
    int Top; 
};  

int isEmpty(Stack S); 

void createStack(Stack &S); 

void push(Stack &S, infotype X); 

void pop(Stack &S, infotype &X); 

void viewStack(Stack S); 

 #endif 
```

#### stack.cpp
```C++
#include "stack.h"

int isEmpty(Stack S) {
    if (S.Top == 0) {
        return 0;
    } else {
        return 1;
    }
}

void createStack(Stack &S) {
    S.Top = 0;
}

void push(Stack &S, infotype X) {
    if (S.Top < 10) {
        S.Top = S.Top + 1;
        S.info[S.Top - 1] = X;
    } else {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
    }
}

void pop(Stack &S, infotype &X) {
    if (isEmpty(S) != 0) {
        X = S.info[S.Top - 1];
        S.Top = S.Top - 1;
    } else {
        cout << "Stack kosong, tidak ada data yang bisa diambil" << endl;
    }
}

void viewStack(Stack S) {
    if (isEmpty(S) == 0) {
        cout << "Stack kosong " << endl;
    } else {
        cout << "Isi stack (dari TOP):" << endl;
        for (int i = S.Top; i >= 1; i--) {
            cout << i << ". " << S.info[i - 1].nim << " - "
                << S.info[i - 1].nama << endl;
        }
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include <cstring>
#include "stack.h"
using namespace std;

int main() {
    Stack S;
    infotype data, hasil;

    createStack(S);
    cout << "Stack baru dibuat, Top = " << S.Top << endl;
    viewStack(S);

    cout << "--- Push 3 data ---" << endl;
    strcpy(data.nim, "103112400001");
    strcpy(data.nama, "Andi");
    push(S, data);

    strcpy(data.nim, "103112400002");
    strcpy(data.nama, "Budi");
    push(S, data);

    strcpy(data.nim, "103112400003");
    strcpy(data.nama, "Citra");
    push(S, data);
    viewStack(S);

    cout << endl << "--- Pop 1 data ---" << endl;
    pop(S, hasil);
    cout << "Data yang diambil: " << hasil.nim << " - " << hasil.nama << endl;
    viewStack(S);

    cout << endl << "--- Pop sampai kosong ---" << endl;
    pop(S, hasil);
    pop(S, hasil);
    pop(S, hasil);
    viewStack(S);

    return 0;
} 
```
Program ini membuat ADT stack berbasis array dengan kapasitas 10 elemen. Setiap elemen berisi data mahasiswa (NIM dan nama). Fungsi createStack membuat stack kosong dengan Top = 0, push menambah data di indeks Top yang baru, pop mengambil data dari Top lalu menurunkan Top, dan viewStack menampilkan isi stack dari elemen paling atas. Fungsi isEmpty mengembalikan nilai 0 jika stack kosong. Pada main, tiga data (Andi, Budi, Citra) dimasukkan, sehingga Citra berada di posisi Top. Saat pop, data yang pertama diambil adalah Citra, sesuai prinsip LIFO.



## Unguided 

### 1. Buatlah ADT Stack menggunakan ARRAY (info : array [20] of integer) dengan prosedur CreateStack, push, pop, printInfo, dan balikStack, lalu buat implementasinya pada file "stack.cpp" dan "main.cpp"

#### stack.h
```C++
#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include <iostream>
using namespace std;

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void CreateStack(Stack &S);

void push(Stack &S, infotype x);

infotype pop(Stack &S);

void printInfo(Stack S);

void balikStack(Stack &S);

inline void createStack(Stack &S) { CreateStack(S); }
inline void Push(Stack &S, infotype x) { push(S, x); }

#endif
```

#### stack.cpp
```C++
#include "stack.h"

void CreateStack(Stack &S) {
    S.top = 0;
}

void push(Stack &S, infotype x) {
    if (S.top < 20) {
        S.top = S.top + 1;
        S.info[S.top - 1] = x;
    } else {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
    }
}

infotype pop(Stack &S) {
    infotype x = -1;
    if (S.top > 0) {
        x = S.info[S.top - 1];
        S.top = S.top - 1;
    } else {
        cout << "Stack kosong, tidak ada data yang bisa diambil" << endl;
    }
    return x;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    if (S.top == 0) {
        cout << "(kosong)";
    } else {
        for (int i = S.top - 1; i >= 0; i--) {
            cout << S.info[i] << " ";
        }
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int kiri = 0;
    int kanan = S.top - 1;
    while (kiri < kanan) {
        infotype temp = S.info[kiri];
        S.info[kiri] = S.info[kanan];
        S.info[kanan] = temp;
        kiri++;
        kanan--;
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "stack.h"
using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    Push(S,3);
    Push(S,4);
    Push(S,8);
    pop(S);
    Push(S,2);
    Push(S,3);
    pop(S);
    Push(S,9);
    printInfo(S);
    cout<<"balik stack"<<endl;
    balikStack(S);
    printInfo(S);
    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan7_modul7/Output%201_1.png?raw=true)


Program membuat ADT stack berbasis array berkapasitas 20 elemen bertipe integer. push menambah elemen di posisi Top, sedangkan pop mengambil elemen Top dan mengembalikannya. Urutan operasi pada main adalah push 3, 4, 8, pop (8 keluar), push 2, push 3, pop (3 keluar), lalu push 9, sehingga isi stack dari bawah ke atas adalah 3, 4, 2, 9. printInfo mencetak isi stack dari Top sehingga hasilnya 9 2 4 3. Prosedur balikStack membalik urutan elemen dengan menukar elemen paling bawah dan paling atas secara bergantian, sehingga hasilnya menjadi 3 4 2 9.

### 2. Tambahkan prosedur pushAscending( in/out S : Stack, in x : integer)

#### stack.h
```C++
#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include <iostream>
using namespace std;

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void CreateStack(Stack &S);

void push(Stack &S, infotype x);

infotype pop(Stack &S);

void printInfo(Stack S);

void balikStack(Stack &S);

void pushAscending(Stack &S, infotype x);

inline void createStack(Stack &S) { CreateStack(S); }
inline void Push(Stack &S, infotype x) { push(S, x); }

#endif
```

#### stack.cpp
```C++
#include "stack.h"

void CreateStack(Stack &S) {
    S.top = 0;
}

void push(Stack &S, infotype x) {
    if (S.top < 20) {
        S.top = S.top + 1;
        S.info[S.top - 1] = x;
    } else {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
    }
}

infotype pop(Stack &S) {
    infotype x = -1;
    if (S.top > 0) {
        x = S.info[S.top - 1];
        S.top = S.top - 1;
    } else {
        cout << "Stack kosong, tidak ada data yang bisa diambil" << endl;
    }
    return x;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    if (S.top == 0) {
        cout << "(kosong)";
    } else {
        for (int i = S.top - 1; i >= 0; i--) {
            cout << S.info[i] << " ";
        }
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int kiri = 0;
    int kanan = S.top - 1;
    while (kiri < kanan) {
        infotype temp = S.info[kiri];
        S.info[kiri] = S.info[kanan];
        S.info[kanan] = temp;
        kiri++;
        kanan--;
    }
}

void pushAscending(Stack &S, infotype x) {
    if (S.top >= 20) {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
        return;
    }
    
    int pos = S.top;
    while (pos > 0 && S.info[pos - 1] > x) {
        S.info[pos] = S.info[pos - 1];
        pos--;
    }
    S.info[pos] = x;
    S.top = S.top + 1;
}
```

#### main.cpp
```C++
#include <iostream>
#include "stack.h"
using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    pushAscending(S,3);
    pushAscending(S,4);
    pushAscending(S,8);
    pushAscending(S,2);
    pushAscending(S,3);
    pushAscending(S,9);
    printInfo(S);
    cout<<"balik stack"<<endl;
    balikStack(S);
    printInfo(S);
    return 0;
}
```
### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan7_modul7/Output%202_1.png?raw=true)


Prosedur pushAscending memasukkan elemen ke stack sambil menjaga urutan, yaitu elemen terkecil berada di dasar dan elemen terbesar berada di Top. Caranya, program mencari posisi yang tepat dari atas dengan menggeser ke atas semua elemen yang lebih besar dari x, lalu x ditempatkan pada posisi kosong tersebut. Setelah data 3, 4, 8, 2, 3, 9 dimasukkan, isi stack dari Top adalah 9 8 4 3 3 2, dan setelah balikStack menjadi 2 3 3 4 8 9.

### 3. Tambahkan prosedur getInputStream( in/out S : Stack ). Prosedur akan terus membaca dan menerima input user dan memasukkan setiap input ke dalam stack hingga user menekan tombol enter

#### stack.h
```C++
#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED

#include <iostream>
using namespace std;

typedef int infotype;

struct Stack {
    infotype info[20];
    int top;
};

void CreateStack(Stack &S);

void push(Stack &S, infotype x);

infotype pop(Stack &S);

void printInfo(Stack S);

void balikStack(Stack &S);

void pushAscending(Stack &S, infotype x);

void getInputStream(Stack &S);

inline void createStack(Stack &S) { CreateStack(S); }
inline void Push(Stack &S, infotype x) { push(S, x); }

#endif
```

#### stack.cpp
```C++
#include "stack.h"

void CreateStack(Stack &S) {
    S.top = 0;
}

void push(Stack &S, infotype x) {
    if (S.top < 20) {
        S.top = S.top + 1;
        S.info[S.top - 1] = x;
    } else {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
    }
}

infotype pop(Stack &S) {
    infotype x = -1;
    if (S.top > 0) {
        x = S.info[S.top - 1];
        S.top = S.top - 1;
    } else {
        cout << "Stack kosong, tidak ada data yang bisa diambil" << endl;
    }
    return x;
}

void printInfo(Stack S) {
    cout << "[TOP] ";
    if (S.top == 0) {
        cout << "(kosong)";
    } else {
        for (int i = S.top - 1; i >= 0; i--) {
            cout << S.info[i] << " ";
        }
    }
    cout << endl;
}

void balikStack(Stack &S) {
    int kiri = 0;
    int kanan = S.top - 1;
    while (kiri < kanan) {
        infotype temp = S.info[kiri];
        S.info[kiri] = S.info[kanan];
        S.info[kanan] = temp;
        kiri++;
        kanan--;
    }
}

void pushAscending(Stack &S, infotype x) {
    if (S.top >= 20) {
        cout << "Stack penuh, data tidak bisa ditambahkan" << endl;
        return;
    }
    
    int pos = S.top;
    while (pos > 0 && S.info[pos - 1] > x) {
        S.info[pos] = S.info[pos - 1];
        pos--;
    }
    S.info[pos] = x;
    S.top = S.top + 1;
}

void getInputStream(Stack &S) {
    char c;
    cin.get(c);
    while (c != '\n') {
        if (c >= '0' && c <= '9') {
            push(S, c - '0');
        }
        cin.get(c);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "stack.h"
using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    Stack S;
    createStack(S);
    getInputStream(S);
    printInfo(S);
    cout<<"balik stack"<<endl;
    balikStack(S);
    printInfo(S);
    return 0;
}
```
### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/Sania220107/109082530026_Rista-Sania-Putri_StrukturData/blob/main/pertemuan7_modul7/Output%203_1.png?raw=true)


Prosedur getInputStream membaca input satu karakter demi satu menggunakan cin.get() sampai user menekan Enter. Setiap karakter angka diubah menjadi nilai integer (c - '0') lalu dimasukkan ke stack dengan push. Pada contoh input 4729601, angka terakhir (1) menjadi Top, sehingga printInfo menampilkan 1 0 6 9 2 7 4. Setelah balikStack, urutannya menjadi 4 7 2 9 6 0 1.

## Kesimpulan
Stack adalah struktur data dengan prinsip LIFO, di mana operasi penambahan (push) dan pengambilan (pop) hanya dilakukan pada elemen paling atas (Top). Pada praktikum ini stack diimplementasikan dengan representasi tabel (array), sehingga kapasitasnya terbatas dan tidak memerlukan manajemen memori. Melalui latihan, stack dapat dikembangkan dengan berbagai prosedur tambahan, seperti balikStack untuk membalik isi stack, pushAscending untuk menjaga data tetap terurut, dan getInputStream untuk menerima input dari user secara terus-menerus. Dari ketiga latihan terlihat bahwa seluruh operasi pada stack bertumpu pada pergeseran indeks Top.

## Referensi
[1] Modul Praktikum Struktur Data, Modul 7 Stack. Fakultas Informatika, Telkom University.