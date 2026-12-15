#ifndef ECHOES_H_INCLUDED
#define ECHOES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct ElmKategori* adrKategori;
typedef struct ElmEcho* adrEcho;

struct InfoEcho {
    int idEcho;
    string namaEcho;
    int triCost;
};

struct ElmEcho {
    InfoEcho info;
    adrEcho next;
};

struct ElmKategori {
    string namaKategori;
    adrKategori next;
    adrEcho firstEcho;
};

struct ListKatalog {
    adrKategori first;
};

typedef struct ElmSummon* adrSummon;

struct ElmSummon {
    InfoEcho info;
    adrSummon next;
};

struct QueueSummon {
    adrSummon head;
    adrSummon tail;
    int maxTriCapacity;
    int currentTriUsed;
};

void createListKatalog(ListKatalog &L);
adrKategori alokasiKategori(string namaKat);
adrEcho alokasiEcho(InfoEcho data);
void insertKategori(ListKatalog &L, string namaKat);
adrKategori searchKategori(ListKatalog L, string namaKat);
void insertEcho(ListKatalog &L, string namaKat, InfoEcho data);
adrEcho searchEcho(ListKatalog L, int idEcho);
void deleteEcho(ListKatalog &L, int idEcho);
void showAllKatalog(ListKatalog L);

void createQueueSummon(QueueSummon &Q, int maxCap);
adrSummon alokasiSummon(InfoEcho data);
bool isQueueEmpty(QueueSummon Q);
void enqueueSummon(QueueSummon &Q, InfoEcho data);
void dequeueSummon(QueueSummon &Q, InfoEcho &removedData);
void clearAllSummon(QueueSummon &Q);
void showActiveSummons(QueueSummon Q);

void summonEchoMechanic(ListKatalog L, QueueSummon &Q, int idEcho);
int hitungSisaEnergiTri(QueueSummon Q);
void upgradeTriRod(QueueSummon &Q, int tambahanSlot);
bool isEchoDuplicate(ListKatalog L, int idEcho, string namaEcho);

#endif // ECHOES_H_INCLUDED
