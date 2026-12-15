# Tugas-Besar-Struktur-Data
# Echoes of Wisdom — Data Structures Final Project (C++)

Program simulasi konsol berbasis bahasa **C++** yang mengadaptasi mekanik *Echoes* dan *Tri Rod* dari permainan *The Legend of Zelda: Echoes of Wisdom*. Proyek ini disusun untuk tugas besar mata kuliah **Struktur Data** dengan mengombinasikan dua struktur data utama: **Multi Linked List** dan **Queue**.

---

## Struktur Data yang Digunakan

1. **Multi Linked List (`ListKatalog`) — Katalog Echo**
   - Menghubungkan *list* kategori utama (`Object` dan `Monster`) dengan *list* *Echo* (`ElmEcho`) di dalam masing-masing kategori.
   - Digunakan untuk menyimpan dan mengorganisir seluruh data *Echo* yang telah dipelajari.

2. **Queue (`QueueSummon`) — Echo Aktif di Field**
   - Menerapkan prinsip **FIFO (*First-In, First-Out*)** untuk mengatur *Echo* yang sedang aktif di *field* berdasarkan batas kapasitas energi *Tri Rod*.
   - Apabila kapasitas energi tidak mencukupi saat memanggil *Echo* baru, *Echo* yang paling awal masuk (`front`) akan otomatis ditarik/*dequeue* terlebih dahulu hingga energi mencukupi.

---

## Fitur Utama

1. **Pelajari Echo Baru**: Menambahkan *Echo* baru (`idEcho`, `namaEcho`, `triCost`) ke kategori `Object` atau `Monster` (dengan normalisasi huruf serta validasi agar kategori terbatas pada keduanya dan menolak duplikasi ID maupun nama *Echo*).
2. **Lihat Katalog Echo**: Menampilkan seluruh kategori beserta daftar *Echo* dan *Tri Cost* masing-masing.
3. **Summon Echo ke Field**: Mencari *Echo* berdasarkan **ID Echo** di katalog dan memasukkannya ke *Queue* aktif sesuai kapasitas energi *Tri Rod*.
4. **Lihat Echo Aktif & Sisa Energi Tri**: Menampilkan antrean *Echo* yang sedang aktif di *field* beserta penggunaan dan sisa energi *Tri*.
5. **Tarik Semua Summon (Clear Field)**: Mengosongkan seluruh *Echo* aktif di *field* dan mengembalikan penggunaan energi *Tri* ke `0`.
6. **Upgrade Kapasitas Tri Rod**: Menambah batas maksimum kapasitas energi *Tri Rod*.
7. **Hapus Echo dari Katalog**: Menghapus data *Echo* tertentu dari katalog berdasarkan **ID Echo** dan mendealokasikan memorinya.

---

## Gambaran Mekanisme Program

Pada awal program, sistem membuat katalog Echo dan Queue, kemudian memasukkan beberapa data Echo bawaan dengan kapasitas awal Tri Rod sebesar 4 unit energi.

Data awal yang digunakan:

| ID | Nama Echo | Kategori | Tri Cost |
|---|---|---|---|
| 1 | Wooden Table | Object | 1 |
| 2 | Old Bed | Object | 2 |
| 3 | Keese | Monster | 1 |
| 4 | Lizalfos | Monster | 3 |

Ketika pengguna memanggil Echo, program akan mencari data Echo berdasarkan ID pada katalog. Jika Echo ditemukan dan kapasitas energi memungkinkan, Echo akan dimasukkan ke dalam Queue.

Apabila total energi yang digunakan ditambah biaya Echo baru melebihi kapasitas maksimal, program akan menghapus Echo dari bagian depan Queue secara bertahap sampai kapasitas mencukupi.

Dengan demikian, mekanisme pemanggilan Echo dapat berjalan dengan memanfaatkan kombinasi Multi Linked List dan Queue.

---

## Struktur Berkas

- `echoes.h` — Deklarasi tipe data (`InfoEcho`, `ElmEcho`, `ElmKategori`, `ListKatalog`, `QueueSummon`) dan *prototype* fungsi.
- `echoes.cpp` — Implementasi operasi *Multi Linked List* dan *Queue*.
- `main.cpp` — Antarmuka menu konsol, inisialisasi data awal (`initSampleData`), serta alur utama program.

---

## Cara Menjalankan Program

### Menggunakan Code::Blocks
1. Buka *project* atau buat *Console Application* C++ baru di **Code::Blocks**.
2. Masukkan `echoes.h`, `echoes.cpp`, dan `main.cpp` ke dalam *project*.
3. Tekan **Build and Run** (`F9`) untuk mengompilasi dan menjalankan program.
