#include "multilist.h"

int main() {
    listinduk L;
    address P;
    address_anak A;

    CreateList(L);

    cout << "=== 1. INSERT INDUK ===" << endl;

    insertFirst(L, alokasi(2));
    insertFirst(L, alokasi(1));
    insertLast(L, alokasi(4));
    insertAfter(L, alokasi(3), findElm(L, 2));

    printInfo(L);

    cout << endl << "=== 2. INSERT ANAK ===" << endl;

    P = findElm(L, 1);

    if (P != Nil) {
        insertLastAnak(P->lanak, alokasiAnak(12));
        insertFirstAnak(P->lanak, alokasiAnak(11));
        insertLastAnak(P->lanak, alokasiAnak(14));

        insertAfterAnak(
            P->lanak,
            alokasiAnak(13),
            findElm(P->lanak, 12)
        );
    }

    P = findElm(L, 3);

    if (P != Nil) {
        insertLastAnak(P->lanak, alokasiAnak(31));
        insertLastAnak(P->lanak, alokasiAnak(32));
    }

    printInfo(L);

    cout << "Jumlah pegawai: " << nbList(L) << endl;

    P = findElm(L, 1);

    if (P != Nil) {
        cout << "Jumlah anak pegawai 1: "
             << nbListAnak(P->lanak) << endl;
    }

    cout << endl << "=== 3. DELETE ANAK TERAKHIR PEGAWAI 1 ==="
         << endl;

    P = findElm(L, 1);

    if (P != Nil) {
        delLastAnak(P->lanak, A);
        dealokasiAnak(A);
    }

    printInfo(L);

    cout << endl << "=== 4. DELETE ANAK 12 PEGAWAI 1 ==="
         << endl;

    P = findElm(L, 1);

    if (P != Nil) {
        delPAnak(P->lanak, 12);
    }

    printInfo(L);

    cout << endl << "=== 5. DELETE INDUK 1 ===" << endl;

    delP(L, 1);

    printInfo(L);

    cout << endl << "=== 6. DELETE SEMUA ===" << endl;

    delAll(L);

    printInfo(L);

    return 0;
}