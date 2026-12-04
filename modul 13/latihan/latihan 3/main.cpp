#include "circularlist.h"

address createData(string nama, string nim,
                   char jenis_kelamin, float ipk) {
    infotype x;

    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;

    return alokasi(x);
}

int main() {
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;

    createList(L);

    cout << "=== INSERT FIRST, LAST, DAN AFTER ==="
         << endl;

    P1 = createData("Danu", "04", 'L', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'L', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'L', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'L', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'P', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);

    P2 = createData("Cindi", "03", 'P', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);

    P2 = createData("Hilmi", "08", 'P', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);

    P2 = createData("Eli", "05", 'P', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);

    cout << endl << "=== FIND ELEMENT ===" << endl;

    x.nim = "03";
    P1 = findElm(L, x);

    if (P1 != Nil) {
        cout << "Mahasiswa ditemukan: "
             << P1->info.nama << endl;
    } else {
        cout << "Mahasiswa tidak ditemukan" << endl;
    }

    cout << endl << "=== DELETE FIRST ===" << endl;

    deleteFirst(L, P1);

    if (P1 != Nil) {
        dealokasi(P1);
    }

    printInfo(L);

    cout << endl << "=== DELETE AFTER ===" << endl;

    x.nim = "02";
    P1 = findElm(L, x);

    if (P1 != Nil) {
        deleteAfter(L, P1, P2);

        if (P2 != Nil) {
            dealokasi(P2);
        }
    }

    printInfo(L);

    cout << endl << "=== DELETE LAST ===" << endl;

    deleteLast(L, P1);

    if (P1 != Nil) {
        dealokasi(P1);
    }

    printInfo(L);

    return 0;
}