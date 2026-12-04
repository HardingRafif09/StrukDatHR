/* file : main.cpp */
/* Studi kasus: induk = nomor pegawai, anak = nomor anak pegawai */
#include "multilist.h"

int main() {
    listinduk L;
    address P;
    address_anak A;
    CreateList(L);

    cout << "=== 1. Insert induk ===" << endl;
    insertFirst(L, alokasi(2));                       // 2
    insertFirst(L, alokasi(1));                       // 1 2
    insertLast(L, alokasi(4));                        // 1 2 4
    insertAfter(L, alokasi(3), findElm(L, 2));        // 1 2 3 4
    printInfo(L);

    cout << endl << "=== 2. Insert anak (cari induknya dulu) ===" << endl;
    P = findElm(L, 1);
    if (P != Nil) {
        insertLastAnak(P->lanak, alokasiAnak(12));    // 12
        insertFirstAnak(P->lanak, alokasiAnak(11));   // 11 12
        insertLastAnak(P->lanak, alokasiAnak(14));    // 11 12 14
        insertAfterAnak(P->lanak, alokasiAnak(13), findElm(P->lanak, 12));
    }
    P = findElm(L, 3);
    if (P != Nil) {
        insertLastAnak(P->lanak, alokasiAnak(31));
        insertLastAnak(P->lanak, alokasiAnak(32));
    }
    printInfo(L);
    cout << "Jumlah pegawai: " << nbList(L) << endl;
    cout << "Jumlah anak pegawai 1: " << nbListAnak(findElm(L, 1)->lanak) << endl;

    cout << endl << "=== 3. Delete anak terakhir pegawai 1 ===" << endl;
    P = findElm(L, 1);
    delLastAnak(P->lanak, A);
    dealokasiAnak(A);
    printInfo(L);

    cout << endl << "=== 4. Delete anak 12 milik pegawai 1 ===" << endl;
    delPAnak(P->lanak, 12);
    printInfo(L);

    cout << endl << "=== 5. Delete induk 1 (anaknya ikut terhapus) ===" << endl;
    delP(L, 1);
    printInfo(L);

    cout << endl << "=== 6. Delete semua ===" << endl;
    delAll(L);
    printInfo(L);

    return 0;
}
