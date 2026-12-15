#include <iostream>
#include <string>
#include "echoes.h"

using namespace std;

void initSampleData(ListKatalog &L, QueueSummon &Q) {
    createListKatalog(L);
    createQueueSummon(Q, 4);

    insertKategori(L, "Object");
    insertKategori(L, "Monster");

    insertEcho(L, "Object", {1, "Wooden Table", 1});
    insertEcho(L, "Object", {2, "Old Bed", 2});
    insertEcho(L, "Monster", {3, "Keese", 1});
    insertEcho(L, "Monster", {4, "Lizalfos", 3});
}

void tampilkanMenu() {
    cout << "\n=====================================\n";
    cout << "  ZELDA: ECHOES OF WISDOM\n";
    cout << "=====================================\n";
    cout << "1. Pelajari Echo Baru\n";
    cout << "2. Lihat Katalog Echo\n";
    cout << "3. Summon Echo ke Field\n";
    cout << "4. Lihat Echo Aktif & Sisa Energi Tri\n";
    cout << "5. Tarik Semua Summon (Clear Field)\n";
    cout << "6. Upgrade Kapasitas Tri Rod\n";
    cout << "7. Hapus Echo dari Katalog\n";
    cout << "0. Keluar\n";
    cout << "Pilihan: ";
}

int main() {
    ListKatalog katalog;
    QueueSummon summonQueue;
    createListKatalog(katalog);
    initSampleData(katalog, summonQueue);

    int pilihan;
    do {
        tampilkanMenu();
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            InfoEcho baru;
            string namaKat;
            cout << "ID Echo: ";
            cin >> baru.idEcho;
            cin.ignore();
            cout << "Nama Echo: ";
            getline(cin, baru.namaEcho);
            cout << "Tri Cost (biaya energi): ";
            cin >> baru.triCost;
            cin.ignore();
            cout << "Kategori (Object / Monster): ";
            getline(cin, namaKat);

            if (namaKat == "object" || namaKat == "Object") {
                namaKat = "Object";
            } else if (namaKat == "monster" || namaKat == "Monster") {
                namaKat = "Monster";
            }

            if (namaKat != "Object" && namaKat != "Monster") {
                cout << "Kategori harus 'Object' atau 'Monster'.\n";
            } else if (isEchoDuplicate(katalog, baru.idEcho, baru.namaEcho)) {
                cout << "Gagal! ID Echo atau Nama Echo sudah terdaftar di katalog.\n";
            } else {
                insertEcho(katalog, namaKat, baru);
                cout << "Echo '" << baru.namaEcho << "' berhasil dipelajari ke kategori " << namaKat << ".\n";
            }
        } else if (pilihan == 2) {
            showAllKatalog(katalog);
        } else if (pilihan == 3) {
            int idEcho;
            cout << "Masukkan ID Echo yang ingin di-summon: ";
            cin >> idEcho;
            cin.ignore();
            summonEchoMechanic(katalog, summonQueue, idEcho);
        } else if (pilihan == 4) {
            showActiveSummons(summonQueue);
            cout << "Sisa energi Tri tersedia: " << hitungSisaEnergiTri(summonQueue) << "\n";
        } else if (pilihan == 5) {
            clearAllSummon(summonQueue);
            cout << "Semua Echo aktif di field telah ditarik kembali.\n";
        } else if (pilihan == 6) {
            int tambahan;
            cout << "Masukkan tambahan kapasitas Tri Rod: ";
            cin >> tambahan;
            cin.ignore();
            upgradeTriRod(summonQueue, tambahan);
        } else if (pilihan == 7) {
            int idEcho;
            cout << "Masukkan ID Echo yang ingin dihapus: ";
            cin >> idEcho;
            cin.ignore();
            deleteEcho(katalog, idEcho);
        } else if (pilihan == 0) {
            clearAllSummon(summonQueue);
            cout << "Program selesai. Sampai jumpa!\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
