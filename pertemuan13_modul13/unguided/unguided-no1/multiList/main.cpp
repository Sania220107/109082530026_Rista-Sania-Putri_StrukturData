#include "multilist.h"
#include <iostream>

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== INSERT INDUK ===" << endl;
    address P1 = alokasi(1);
    address P2 = alokasi(2);
    address P3 = alokasi(3);
    address P4 = alokasi(4);
    insertFirst(L, P2);        
    insertFirst(L, P1);        
    insertLast(L, P4);        
    insertAfter(L, P3, P2);    
    printInfo(L);

    cout << "\n=== INSERT ANAK ===" << endl;
    insertFirstAnak(P1->lanak, alokasiAnak(12));
    insertFirstAnak(P1->lanak, alokasiAnak(11));
    insertLastAnak(P1->lanak, alokasiAnak(14));
    insertAfterAnak(P1->lanak, alokasiAnak(13), findElm(P1->lanak, 12));
    insertLastAnak(P1->lanak, alokasiAnak(15));
    insertLastAnak(P3->lanak, alokasiAnak(31));
    insertLastAnak(P3->lanak, alokasiAnak(32));
    printInfo(L);

    cout << "\n=== PENCARIAN ===" << endl;
    address Q = findElm(L, 3);
    cout << "findElm induk 3   : " << (Q != Nil ? "ditemukan" : "tidak ada") << endl;
    address_anak A = findElm(P1->lanak, 13);
    cout << "findElm anak 13   : " << (A != Nil ? "ditemukan" : "tidak ada") << endl;
    cout << "fFindElm P2       : " << (fFindElm(L, P2) ? "true" : "false") << endl;
    cout << "fFindElmanak 13   : " << (fFindElmanak(P1->lanak, A) ? "true" : "false") << endl;
    address B = findBefore(L, P3);
    if (B != Nil) cout << "Induk sebelum 3   : " << B->info << endl;
    address_anak BA = findBeforeAnak(P1->lanak, 13, A);
    if (BA != Nil) cout << "Anak sebelum 13   : " << BA->info << endl;

    cout << "\nJumlah induk        : " << nbList(L) << endl;
    cout << "Jumlah anak induk 1 : " << nbListAnak(P1->lanak) << endl;

    cout << "\n=== HAPUS ANAK (induk 1) ===" << endl;
    address_anak H;
    delFirstAnak(P1->lanak, H);
    cout << "delFirstAnak : " << H->info << endl;
    dealokasiAnak(H);
    delLastAnak(P1->lanak, H);
    cout << "delLastAnak  : " << H->info << endl;
    dealokasiAnak(H);
    delAfterAnak(P1->lanak, H, P1->lanak.first);
    cout << "delAfterAnak : " << H->info << endl;
    dealokasiAnak(H);
    delPAnak(P1->lanak, 14);
    cout << "delPAnak     : 14" << endl;
    printInfo(L);

    cout << "\n=== HAPUS INDUK ===" << endl;
    address P;
    delFirst(L, P);
    cout << "delFirst : " << P->info << endl;
    dealokasi(P);
    delLast(L, P);
    cout << "delLast  : " << P->info << endl;
    dealokasi(P);
    delAfter(L, P, L.first);
    cout << "delAfter : " << P->info << endl;
    dealokasi(P);
    printInfo(L);
    delP(L, 2);
    cout << "delP     : 2" << endl;
    printInfo(L);

    cout << "\n=== HAPUS SEMUA ===" << endl;
    insertLast(L, alokasi(5));
    insertLast(L, alokasi(6));
    delAll(L);
    printInfo(L);

    return 0;
}