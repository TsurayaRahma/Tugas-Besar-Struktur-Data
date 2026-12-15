#include <iostream>
#include "echoes.h"

using namespace std;

void createListKatalog(ListKatalog &L) {
    L.first = NULL;
}

adrKategori alokasiKategori(string namaKat) {
    adrKategori P = new ElmKategori;
    P->namaKategori = namaKat;
    P->next = NULL;
    P->firstEcho = NULL;
    return P;
}

adrEcho alokasiEcho(InfoEcho data) {
    adrEcho P = new ElmEcho;
    P->info = data;
    P->next = NULL;
    return P;
}

adrKategori searchKategori(ListKatalog L, string namaKat) {
    adrKategori P = L.first;
    while (P != NULL) {
        if (P->namaKategori == namaKat) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void insertKategori(ListKatalog &L, string namaKat) {
    if (searchKategori(L, namaKat) != NULL) {
        cout << "Kategori " << namaKat << " sudah ada.\n";
        return;
    }
    adrKategori P = alokasiKategori(namaKat);
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrKategori Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertEcho(ListKatalog &L, string namaKat, InfoEcho data) {
    adrKategori kat = searchKategori(L, namaKat);
    if (kat == NULL) {
        insertKategori(L, namaKat);
        kat = searchKategori(L, namaKat);
    }

    adrEcho P = alokasiEcho(data);
    if (kat->firstEcho == NULL) {
        kat->firstEcho = P;
    } else {
        adrEcho Q = kat->firstEcho;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrEcho searchEcho(ListKatalog L, int idEcho) {
    adrKategori P = L.first;
    while (P != NULL) {
        adrEcho Q = P->firstEcho;
        while (Q != NULL) {
            if (Q->info.idEcho == idEcho) {
                return Q;
            }
            Q = Q->next;
        }
        P = P->next;
    }
    return NULL;
}

void deleteEcho(ListKatalog &L, int idEcho) {
    adrKategori kat = L.first;
    while (kat != NULL) {
        adrEcho P = kat->firstEcho;
        adrEcho prev = NULL;

        while (P != NULL && P->info.idEcho != idEcho) {
            prev = P;
            P = P->next;
        }

        if (P != NULL) {
            string namaDihapus = P->info.namaEcho;
            if (prev == NULL) {
                kat->firstEcho = P->next;
            } else {
                prev->next = P->next;
            }
            delete P;
            cout << "Echo [" << idEcho << "] " << namaDihapus << " berhasil dihapus.\n";
            return;
        }
        kat = kat->next;
    }

    cout << "Echo dengan ID " << idEcho << " tidak ditemukan.\n";
}

void showAllKatalog(ListKatalog L) {
    if (L.first == NULL) {
        cout << "Katalog Echo masih kosong.\n";
        return;
    }

    adrKategori P = L.first;
    while (P != NULL) {
        cout << "=== Kategori: " << P->namaKategori << " ===\n";
        adrEcho Q = P->firstEcho;
        if (Q == NULL) {
            cout << "  (Belum ada Echo)\n";
        } else {
            while (Q != NULL) {
                cout << "  - [" << Q->info.idEcho << "] " << Q->info.namaEcho
                     << " (Tri Cost: " << Q->info.triCost << ")\n";
                Q = Q->next;
            }
        }
        P = P->next;
    }
}

void createQueueSummon(QueueSummon &Q, int maxCap) {
    Q.head = NULL;
    Q.tail = NULL;
    Q.maxTriCapacity = maxCap;
    Q.currentTriUsed = 0;
}

adrSummon alokasiSummon(InfoEcho data) {
    adrSummon P = new ElmSummon;
    P->info = data;
    P->next = NULL;
    return P;
}

bool isQueueEmpty(QueueSummon Q) {
    return Q.head == NULL;
}

void enqueueSummon(QueueSummon &Q, InfoEcho data) {
    adrSummon P = alokasiSummon(data);
    if (isQueueEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
    Q.currentTriUsed += data.triCost;
}

void dequeueSummon(QueueSummon &Q, InfoEcho &removedData) {
    if (isQueueEmpty(Q)) {
        return;
    }
    adrSummon P = Q.head;
    removedData = P->info;
    Q.currentTriUsed -= removedData.triCost;

    if (Q.head == Q.tail) {
        Q.head = NULL;
        Q.tail = NULL;
    } else {
        Q.head = Q.head->next;
    }
    delete P;
}

void clearAllSummon(QueueSummon &Q) {
    InfoEcho dummy;
    while (!isQueueEmpty(Q)) {
        dequeueSummon(Q, dummy);
    }
    Q.currentTriUsed = 0;
}

void showActiveSummons(QueueSummon Q) {
    cout << "=== Active Summons di Field ===\n";
    cout << "Energi Tri Terpakai: " << Q.currentTriUsed << " / " << Q.maxTriCapacity << "\n";
    if (isQueueEmpty(Q)) {
        cout << "  (Tidak ada Echo yang sedang aktif)\n";
        return;
    }

    adrSummon P = Q.head;
    int urutan = 1;
    while (P != NULL) {
        cout << "  " << urutan << ". " << P->info.namaEcho
             << " (Cost: " << P->info.triCost << ")\n";
        P = P->next;
        urutan++;
    }
}

void summonEchoMechanic(ListKatalog L, QueueSummon &Q, int idEcho) {
    adrEcho target = searchEcho(L, idEcho);
    if (target == NULL) {
        cout << "Echo dengan ID " << idEcho << " belum dipelajari atau tidak ada di katalog.\n";
        return;
    }

    InfoEcho data = target->info;
    if (data.triCost > Q.maxTriCapacity) {
        cout << "Gagal summon! Biaya Tri (" << data.triCost
             << ") melebihi kapasitas maksimal Tri Rod (" << Q.maxTriCapacity << ").\n";
        return;
    }

    while (!isQueueEmpty(Q) && (Q.currentTriUsed + data.triCost > Q.maxTriCapacity)) {
        InfoEcho removed;
        dequeueSummon(Q, removed);
        cout << "Kuota Tri penuh! Echo '" << removed.namaEcho
             << "' (Cost: " << removed.triCost << ") menghilang (despawn).\n";
    }

    enqueueSummon(Q, data);
    cout << "Berhasil memanggil Echo [" << data.idEcho << "] " << data.namaEcho
         << " (Cost: " << data.triCost << "). Sisa energi Tri: "
         << hitungSisaEnergiTri(Q) << "\n";
}

int hitungSisaEnergiTri(QueueSummon Q) {
    return Q.maxTriCapacity - Q.currentTriUsed;
}

void upgradeTriRod(QueueSummon &Q, int tambahanSlot) {
    if (tambahanSlot <= 0) {
        cout << "Jumlah tambahan slot harus lebih dari 0.\n";
        return;
    }
    Q.maxTriCapacity += tambahanSlot;
    cout << "Tri Rod berhasil di-upgrade! Kapasitas maksimal sekarang: "
         << Q.maxTriCapacity << " (Sisa energi: " << hitungSisaEnergiTri(Q) << ").\n";
}

bool isEchoDuplicate(ListKatalog L, int idEcho, string namaEcho) {
    adrKategori P = L.first;
    while (P != NULL) {
        adrEcho Q = P->firstEcho;
        while (Q != NULL) {
            if (Q->info.idEcho == idEcho || Q->info.namaEcho == namaEcho) {
                return true;
            }
            Q = Q->next;
        }
        P = P->next;
    }
    return false;
}
