#include "multilist.h"

bool ListEmpty(listinduk L) {
    return L.first == Nil;
}

bool ListEmptyAnak(listanak L) {
    return L.first == Nil;
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk X) {
    address P = new elemen_list_induk;

    P->info = X;
    CreateListAnak(P->lanak);
    P->next = Nil;
    P->prev = Nil;

    return P;
}

address_anak alokasiAnak(infotypeanak X) {
    address_anak P = new elemen_list_anak;

    P->info = X;
    P->next = Nil;
    P->prev = Nil;

    return P;
}

void dealokasiAnak(address_anak P) {
    if (P != Nil) {
        delete P;
    }
}

void dealokasi(address P) {
    if (P != Nil) {
        address_anak A;

        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }

        delete P;
    }
}


address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;

    while (P != Nil && P->info != X) {
        P = P->next;
    }

    return P;
}

address_anak findElm(listanak L, infotypeanak X) {
    address_anak P = L.first;

    while (P != Nil && P->info != X) {
        P = P->next;
    }

    return P;
}

bool fFindElm(listinduk L, address P) {
    address Q = L.first;

    while (Q != Nil && Q != P) {
        Q = Q->next;
    }

    return Q != Nil;
}

bool fFindElmanak(listanak L, address_anak P) {
    address_anak Q = L.first;

    while (Q != Nil && Q != P) {
        Q = Q->next;
    }

    return Q != Nil;
}

address findBefore(listinduk L, address P) {
    if (P == Nil) {
        return Nil;
    }

    return P->prev;
}

address_anak findBeforeAnak(listanak L, infotypeinduk X,
                            address_anak P) {
    if (P == Nil) {
        return Nil;
    }

    return P->prev;
}

void insertFirst(listinduk &L, address P) {
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        P->prev = Nil;

        L.first->prev = P;
        L.first = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L)) {
        insertFirst(L, P);
    } else {
        P->prev = L.last;
        P->next = Nil;

        L.last->next = P;
        L.last = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec == Nil || !fFindElm(L, Prec)) {
        cout << "Prec tidak ditemukan" << endl;
        dealokasi(P);
        return;
    }

    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;

        Prec->next->prev = P;
        Prec->next = P;
    }
}


void insertFirstAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        P->prev = Nil;

        L.first->prev = P;
        L.first = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L)) {
        insertFirstAnak(L, P);
    } else {
        P->prev = L.last;
        P->next = Nil;

        L.last->next = P;
        L.last = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P,
                     address_anak Prec) {
    if (Prec == Nil || !fFindElmanak(L, Prec)) {
        cout << "Prec anak tidak ditemukan" << endl;
        dealokasiAnak(P);
        return;
    }

    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;

        Prec->next->prev = P;
        Prec->next = P;
    }
}


void delFirst(listinduk &L, address &P) {
    P = L.first;

    if (P == Nil) {
        return;
    }

    if (L.first == L.last) {
        CreateList(L);
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    P = L.last;

    if (P == Nil) {
        return;
    }

    if (L.first == L.last) {
        CreateList(L);
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;

    if (Prec == Nil || Prec->next == Nil) {
        return;
    }

    if (Prec->next == L.last) {
        delLast(L, P);
    } else {
        P = Prec->next;

        Prec->next = P->next;
        P->next->prev = Prec;

        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);

    if (P == Nil) {
        cout << "Induk " << X << " tidak ditemukan" << endl;
        return;
    }

    if (P == L.first) {
        delFirst(L, P);
    } else if (P == L.last) {
        delLast(L, P);
    } else {
        delAfter(L, P, P->prev);
    }

    dealokasi(P);
}


void delFirstAnak(listanak &L, address_anak &P) {
    P = L.first;

    if (P == Nil) {
        return;
    }

    if (L.first == L.last) {
        CreateListAnak(L);
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    P = L.last;

    if (P == Nil) {
        return;
    }

    if (L.first == L.last) {
        CreateListAnak(L);
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P,
                  address_anak Prec) {
    P = Nil;

    if (Prec == Nil || Prec->next == Nil) {
        return;
    }

    if (Prec->next == L.last) {
        delLastAnak(L, P);
    } else {
        P = Prec->next;

        Prec->next = P->next;
        P->next->prev = Prec;

        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);

    if (P == Nil) {
        cout << "Anak " << X << " tidak ditemukan" << endl;
        return;
    }

    if (P == L.first) {
        delFirstAnak(L, P);
    } else if (P == L.last) {
        delLastAnak(L, P);
    } else {
        delAfterAnak(L, P, P->prev);
    }

    dealokasiAnak(P);
}


void printInfoAnak(listanak L) {
    if (ListEmptyAnak(L)) {
        cout << "(tidak ada anak)" << endl;
        return;
    }

    address_anak P = L.first;

    while (P != Nil) {
        cout << P->info << " ";
        P = P->next;
    }

    cout << endl;
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong" << endl;
        return;
    }

    address P = L.first;

    while (P != Nil) {
        cout << "Pegawai " << P->info << " -> anak: ";
        printInfoAnak(P->lanak);

        P = P->next;
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

int nbListAnak(listanak L) {
    int jumlah = 0;
    address_anak P = L.first;

    while (P != Nil) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

void delAll(listinduk &L) {
    address P;

    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}