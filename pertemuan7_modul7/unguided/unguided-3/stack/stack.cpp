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