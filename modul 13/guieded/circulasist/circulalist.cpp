/* file : circularlist.cpp */
#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

/* fungsi bantu: mencari elemen terakhir (yang next-nya menunjuk First) */
static address findLast(List L) {
    address Q = L.First;
    while (Q->next != L.First) {
        Q = Q->next;
    }
    return Q;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;            // menunjuk dirinya sendiri
    } else {
        address Last = findLast(L);
        P->next = L.First;
        Last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (Prec == Nil) {
        cout << "Prec tidak ditemukan" << endl;
        dealokasi(P);
    } else {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P) {
    // di list melingkar, insert last = insert first lalu First digeser
    insertFirst(L, P);
    L.First = P->next;
}

void deleteFirst(List &L, address &P) {
    P = L.First;
    if (P == Nil) {
        return;
    }
    if (P->next == P) {         // hanya satu elemen
        L.First = Nil;
    } else {
        address Last = findLast(L);
        L.First = P->next;
        Last->next = L.First;
    }
    P->next = Nil;
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (L.First == Nil || Prec == Nil) {
        return;
    }
    if (Prec->next == L.First) {    // yang dihapus adalah elemen pertama
        deleteFirst(L, P);
    } else {
        P = Prec->next;
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) {
        return;
    }
    if (L.First->next == L.First) {
        deleteFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next->next != L.First) {
            Q = Q->next;
        }
        deleteAfter(L, Q, P);
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);     // berhenti setelah satu putaran
    return Nil;
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong" << endl;
        return;
    }
    address P = L.First;
    do {
        cout << "Nama : " << P->info.nama << endl;
        cout << "NIM  : " << P->info.nim << endl;
        cout << "L/P  : " << P->info.jenis_kelamin << endl;
        cout << "IPK  : " << P->info.ipk << endl;
        cout << endl;
        P = P->next;
    } while (P != L.First);
}
