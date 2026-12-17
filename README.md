# Job Portal and Applicant Management System

Aplikasi konsol berbasis C++ untuk mengelola data pelamar kerja, daftar lowongan pekerjaan, relasi lamaran (*many-to-many*), serta pencarian data pelamar menggunakan kombinasi struktur data **Singly Linked List**, **Multi Linked List (MLL-01)**, dan **Binary Search Tree (BST)**.

**Kelompok:** ESTEDEH
- Muhammad Sheva Wardhana — 103012400393
- Muhammad Faren Atallah Wifazura -
- Muhammad Rafif Azka -

---

## Fitur Utama

1. **Kelola Pelamar**
   - Tambah pelamar baru (validasi ID unik dan usia positif; otomatis disinkronkan ke List Pelamar dan BST).
   - Tampilkan seluruh data pelamar.
   - Ubah data pelamar (`nama`, `usia`, `pendidikan`, `keahlian` dengan mempertahankan `id_pelamar` dan menyinkronkan ulang BST).
   - Hapus pelamar (membersihkan seluruh relasi lamaran terlebih dahulu sebelum menghapus dari List Pelamar dan BST).
2. **Kelola Lowongan Pekerjaan**
   - Tambah lowongan baru (validasi ID unik dan gaji positif).
   - Tampilkan seluruh daftar lowongan.
   - Hapus lowongan (membersihkan seluruh relasi pelamar yang menunjuk ke lowongan tersebut terlebih dahulu untuk mencegah *dangling pointer*).
3. **Kelola Lamaran (Relasi Pelamar ↔ Lowongan)**
   - Ajukan lamaran baru (validasi keberadaan pelamar & lowongan serta pencegahan lamaran ganda).
   - Tampilkan semua lowongan yang dilamar oleh seorang pelamar.
   - Tampilkan semua pelamar yang melamar ke suatu lowongan (masing-masing pelamar tercetak maksimal satu kali).
   - Hapus/batalkan lamaran tertentu.
4. **Pencarian Pelamar (BST)**
   - Cari data pelamar berdasarkan `id_pelamar` menggunakan Binary Search Tree.
   - Tampilkan seluruh data pelamar secara terurut menaik (*ascending*) berdasarkan `id_pelamar` melalui traversal *In-Order*.

---

## Struktur Data yang Digunakan

1. **List Pelamar (`ListPelamar`) — Singly Linked List (`INSERT LAST`)**
   - Menyimpan daftar seluruh pelamar (`id_pelamar`, `nama`, `usia`, `pendidikan`, `keahlian`).
   - Setiap node `ElmtPelamar` memiliki pointer `relFirst` yang menjadi kepala daftar relasi lamaran milik pelamar tersebut.
   - Modul `A1–A6`: `CreateListPelamar`, `IsEmptyPelamar`, `InsertLastPelamar`, `DeletePelamarById`, `PrintListPelamar`, `FindPelamarById`.

2. **List Lowongan (`ListLowongan`) — Singly Linked List (`INSERT FIRST`)**
   - Menyimpan daftar lowongan pekerjaan (`id_lowongan`, `judul_posisi`, `perusahaan`, `gaji`, `kategori`).
   - Node baru selalu disisipkan di awal list (`First`).
   - Modul `J1–J6`: `CreateListLowongan`, `IsEmptyLowongan`, `InsertFirstLowongan`, `DeleteLowonganById`, `PrintListLowongan`, `FindLowonganById`.

3. **Relasi Lamaran (`ElmtRelasi`) — Multi Linked List (`MLL-01`, `INSERT FIRST`)**
   - Menghubungkan pelamar dan lowongan secara *many-to-many*.
   - List relasi melekat pada parent `ElmtPelamar.relFirst`, dan setiap `ElmtRelasi` menyimpan `ptrLowongan` yang menunjuk langsung ke node asli di `ListLowongan` (tanpa menyalin data lowongan).
   - Modul `M1–M8`: `CreateRelasi`, `InsertRelasi`, `DeleteRelasi`, `PrintLamaranPelamar`, `PrintPelamarLowongan`, `IsAlreadyApplied`, `DeleteRelasiAllPelamar`, `DeleteAllRelasi`.

4. **Pencarian Pelamar (`BSTTree`) — Binary Search Tree**
   - Menyimpan salinan `InfotypePelamar` yang diindeks berdasarkan `id_pelamar` (perbandingan leksikografis `strcmp`) untuk pencarian cepat dan tampilan terurut *In-Order*.
   - Mendukung penghapusan 3 kasus (daun, 1 anak, dan 2 anak menggunakan *in-order successor*).
   - Modul `B1–B11`: `CreateBST`, `IsEmptyBST`, `InsertBST`, `SearchBST`, `DeleteBST`, `PrintInOrderBST`, beserta helper rekursif `InsertBSTRek`, `SearchBSTRek`, `PrintInOrderRek`, `FindMinBST`, dan `DeleteBSTRek`.

---

## Cara Compile dan Menjalankan Program

### Menggunakan Terminal (`g++` / MinGW)
```bash
g++ -Wall -Wextra main.cpp -o main.exe
./main.exe
```
*(Di Windows PowerShell/CMD, jalankan `.\main.exe`)*

### Menggunakan Code::Blocks
1. Buka `main.cpp` (atau buat/buka project yang hanya menyertakan `main.cpp` dan `ADT.h`).
2. Pilih menu **Build → Build and Run** (`F9`).

---

## Struktur Folder Proyek

```text
Tubes Strukdat/
├── ADT.h        # Deklarasi seluruh tipe data, struct, dan prototype ADT (A1–A6, J1–J6, M1–M8, B1–B11)
├── main.cpp     # Implementasi seluruh ADT, subprogram menu, dan fungsi main()
└── README.md    # Dokumentasi proyek
```
