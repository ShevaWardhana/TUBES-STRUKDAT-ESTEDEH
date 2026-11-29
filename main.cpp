/* ============================================================
 * FILE        : main.cpp
 * MODUL       : Program Utama
 * DESKRIPSI   : Entry point aplikasi Job Portal and Applicant
 *               Management System. Mengelola menu utama dan
 *               mengintegrasikan seluruh modul ADT.
 * DIBUAT OLEH : [ESTEDEH]
 *
 * ATURAN:
 * - Tidak boleh menggunakan break atau return di dalam perulangan.
 * - Tidak boleh menggunakan variabel global.
 * - Semua struktur data dideklarasikan di main() dan dioper
 *   ke subprogram melalui parameter.
 * - Tanggung jawab sinkronisasi antara ListPelamar dan BSTTree
 *   berada pada pengelola sistem (main.cpp), bukan di dalam
 *   InsertBST/DeleteBST atau InsertLastPelamar/DeletePelamarById.
 * ============================================================ */

#include <stdio.h>
#include <string.h>
#include "applicant.h"
#include "jobvacancy.h"
#include "application.h"
#include "bst.h"

/* ============================================================
 * PROTOTYPE SUBPROGRAM MENU
 * (Didefinisikan di bawah main, dipanggil dari menu utama)
 * ============================================================ */

/* Menu: Kelola Pelamar
 * I.S.: LP dan T terdefinisi.
 * F.S.: Operasi pengelolaan pelamar dijalankan sesuai pilihan;
 *       penghapusan pelamar selalu didahului pembersihan seluruh relasinya,
 *       dan sinkronisasi data antara LP (ListPelamar) dan T (BSTTree)
 *       tetap terjaga pada setiap operasi tambah dan hapus pelamar. */
void menuKelolaPelamar(ListPelamar &LP, BSTTree &T);

/* Menu: Kelola Lowongan
 * I.S.: LL dan LP terdefinisi.
 * F.S.: Operasi pengelolaan lowongan dijalankan sesuai pilihan;
 *       penghapusan lowongan hanya dilakukan setelah relasi terkait
 *       di LP dibersihkan terlebih dahulu. */
void menuKelolaLowongan(ListLowongan &LL, ListPelamar &LP);

/* Menu: Kelola Lamaran
 * I.S.: LP dan LL terdefinisi.
 * F.S.: Operasi pengelolaan lamaran dijalankan sesuai pilihan. */
void menuKelolaLamaran(ListPelamar &LP, ListLowongan &LL);

/* Menu: Pencarian BST
 * I.S.: T terdefinisi.
 * F.S.: Hasil pencarian ditampilkan sesuai pilihan. */
void menuPencarian(BSTTree T);

/* Mencetak header/judul program ke layar.
 * I.S.: -
 * F.S.: Header program tercetak di layar. */
void printHeader();

/* Mencetak menu utama ke layar.
 * I.S.: -
 * F.S.: Pilihan menu utama tercetak. */
void printMenuUtama();

/* ============================================================
 * MAIN PROGRAM
 * ============================================================ */
int main() {
    /* Deklarasi semua struktur data utama */
    ListPelamar  LP;    /* Daftar semua pelamar (Singly LL)   */
    ListLowongan LL;    /* Daftar semua lowongan (Singly LL)  */
    BSTTree      T;     /* BST untuk pencarian pelamar        */

    /* Inisialisasi semua struktur */
    CreateListPelamar(LP);
    CreateListLowongan(LL);
    CreateBST(T);

    int pilihan;

    /* Loop menu utama
     * I.S.: Semua struktur sudah diinisialisasi.
     * F.S.: Program berjalan sampai pengguna memilih keluar. */

    // TODO: Implementasi loop menu utama
    // PERHATIAN: Tidak boleh menggunakan break atau return
    //            di dalam perulangan. Gunakan kondisi boolean
    //            atau pengecekan langsung pada kondisi while.
    //
    // Contoh pola yang DIIZINKAN:
    //   pilihan = 0;
    //   do {
    //       printHeader();
    //       printMenuUtama();
    //       scanf("%d", &pilihan);
    //       if (pilihan == 1) menuKelolaPelamar(LP, T);
    //       else if (pilihan == 2) menuKelolaLowongan(LL, LP);
    //       else if (pilihan == 3) menuKelolaLamaran(LP, LL);
    //       else if (pilihan == 4) menuPencarian(T);
    //       else if (pilihan != 0) printf("Pilihan tidak valid.\n");
    //   } while (pilihan != 0);

    return 0;
}

/* ============================================================
 * IMPLEMENTASI MODUL 1 — ADT LIST PELAMAR (A1–A6)
 * (Dipindahkan dari applicant.cpp)
 * ============================================================ */

/* -- A1 --
 * I.S.: L sembarang.
 * F.S.: L.First = NULL; list siap digunakan. */
void CreateListPelamar(ListPelamar &L) {
    L.First = NULL;
}

/* -- A2 --
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan true jika L.First = NULL. */
bool IsEmptyPelamar(ListPelamar L) {
    return (L.First == NULL);
}

/* -- A3 — INSERT LAST --
 * I.S.: L terdefinisi; data valid.
 * F.S.: Node baru ditambahkan di akhir L. */
void InsertLastPelamar(ListPelamar &L, InfotypePelamar data) {
    AdrPelamar newNode = new ElmtPelamar;
    newNode->info = data;
    newNode->relFirst = NULL;
    newNode->next = NULL;

    if (IsEmptyPelamar(L)) {
        L.First = newNode;
    } else {
        AdrPelamar curr = L.First;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

/* -- A4 --
 * I.S.: L tidak kosong; ada node dengan id_pelamar == id[];
 *       seluruh relasi milik pelamar ini SUDAH dibersihkan
 *       terlebih dahulu melalui DeleteAllRelasi(P).
 * F.S.: Node dihapus; datanya disalin ke out. */
void DeletePelamarById(ListPelamar &L, char id[], InfotypePelamar &out) {
    AdrPelamar prev = NULL;
    AdrPelamar curr = L.First;

    while (curr != NULL && strcmp(curr->info.id_pelamar, id) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL && curr->relFirst == NULL) {
        if (curr == L.First) {
            L.First = curr->next;
        } else {
            prev->next = curr->next;
        }
        out = curr->info;
        curr->next = NULL;
        delete curr;
    }
}

/* -- A5 --
 * I.S.: L terdefinisi.
 * F.S.: Semua elemen L dicetak; L tidak berubah. */
void PrintListPelamar(ListPelamar L) {
    if (IsEmptyPelamar(L)) {
        printf("Daftar pelamar kosong.\n");
    } else {
        AdrPelamar curr = L.First;
        while (curr != NULL) {
            printf("ID     : %s\n", curr->info.id_pelamar);
            printf("Nama   : %s\n", curr->info.nama);
            printf("Usia   : %d\n", curr->info.usia);
            printf("Pend.  : %s\n", curr->info.pendidikan);
            printf("Ahli   : %s\n", curr->info.keahlian);
            printf("--------\n");
            curr = curr->next;
        }
    }
}

/* -- A6 --
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id, atau NULL. */
AdrPelamar FindPelamarById(ListPelamar L, char id[]) {
    AdrPelamar curr = L.First;
    AdrPelamar hasil = NULL;

    while (curr != NULL && hasil == NULL) {
        if (strcmp(curr->info.id_pelamar, id) == 0) {
            hasil = curr;
        } else {
            curr = curr->next;
        }
    }

    return hasil;
}

/* ============================================================
 * IMPLEMENTASI MODUL 2 — ADT LIST LOWONGAN PEKERJAAN (J1–J6)
 * (Dipindahkan dari jobvacancy.cpp)
 * ============================================================ */

/* -- J1 --
 * I.S.: L sembarang.
 * F.S.: L.First = NULL; list siap digunakan. */
void CreateListLowongan(ListLowongan &L) {
    L.First = NULL;
}

/* -- J2 --
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan true jika L.First = NULL. */
bool IsEmptyLowongan(ListLowongan L) {
    return (L.First == NULL);
}

/* -- J3 — INSERT FIRST --
 * I.S.: L terdefinisi; data valid.
 * F.S.: Node baru ditambahkan di AWAL L. */
void InsertFirstLowongan(ListLowongan &L, InfotypeLowongan data) {
    AdrLowongan newNode = new ElmtLowongan;
    newNode->info = data;
    newNode->next = L.First;
    L.First = newNode;
}

/* -- J4 --
 * I.S.: L tidak kosong; ada node dengan id_lowongan == id[];
 *       seluruh relasi yang menunjuk ke lowongan ini SUDAH dibersihkan
 *       terlebih dahulu oleh pengelola sistem (DeleteRelasiAllPelamar).
 * F.S.: Node dihapus; datanya disalin ke out. */
void DeleteLowonganById(ListLowongan &L, char id[], InfotypeLowongan &out) {
    AdrLowongan prev = NULL;
    AdrLowongan curr = L.First;

    while (curr != NULL && strcmp(curr->info.id_lowongan, id) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL) {
        if (curr == L.First) {
            L.First = curr->next;
        } else {
            prev->next = curr->next;
        }
        out = curr->info;
        curr->next = NULL;
        delete curr;
    }
}

/* -- J5 --
 * I.S.: L terdefinisi.
 * F.S.: Semua elemen L dicetak; L tidak berubah. */
void PrintListLowongan(ListLowongan L) {
    if (IsEmptyLowongan(L)) {
        printf("Daftar lowongan kosong.\n");
    } else {
        AdrLowongan curr = L.First;
        while (curr != NULL) {
            printf("ID       : %s\n", curr->info.id_lowongan);
            printf("Posisi   : %s\n", curr->info.judul_posisi);
            printf("Perusahaan: %s\n", curr->info.perusahaan);
            printf("Gaji     : %d\n", curr->info.gaji);
            printf("Kategori : %s\n", curr->info.kategori);
            printf("--------\n");
            curr = curr->next;
        }
    }
}

/* -- J6 --
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id, atau NULL. */
AdrLowongan FindLowonganById(ListLowongan L, char id[]) {
    AdrLowongan curr = L.First;
    AdrLowongan hasil = NULL;

    while (curr != NULL && hasil == NULL) {
        if (strcmp(curr->info.id_lowongan, id) == 0) {
            hasil = curr;
        } else {
            curr = curr->next;
        }
    }

    return hasil;
}

/* ============================================================
 * IMPLEMENTASI MODUL 3 — ADT MLL RELASI LAMARAN (M1–M8)
 * (Dipindahkan dari application.cpp)
 * ============================================================ */

/* -- M1 --
 * I.S.: P tidak NULL.
 * F.S.: P->relFirst = NULL. */
void CreateRelasi(AdrPelamar P) {
    // TODO: Set P->relFirst = NULL
}

/* -- M2 — INSERT FIRST pada list relasi --
 * I.S.: P tidak NULL; ptrLow valid; belum ada duplikat lamaran.
 * F.S.: ElmtRelasi baru ditambahkan di awal list relasi P. */
void InsertRelasi(AdrPelamar P, AdrLowongan ptrLow) {
    // TODO: Alokasi ElmtRelasi baru dengan 'new'
    // TODO: Isi ptrLowongan = ptrLow (pointer ke node Lowongan)
    // TODO: next node baru = P->relFirst
    // TODO: P->relFirst = node baru (insert first)
}

/* -- M3 --
 * I.S.: P tidak NULL; id_lowongan[] valid.
 * F.S.: Jika ditemukan relasi ke id_lowongan[], ElmtRelasi dihapus;
 *       jika tidak ditemukan, list relasi P tidak berubah. */
void DeleteRelasi(AdrPelamar P, char id_lowongan[]) {
    // TODO: Guard: jika P == NULL → tidak melakukan apa-apa
    // TODO: Gunakan dua pointer bantu: prev = NULL dan curr = P->relFirst
    // TODO: Traversal dengan flag ketemu (bool ketemu = false):
    //       while (curr != NULL && !ketemu)
    //         jika curr->ptrLowongan != NULL &&
    //              strcmp(curr->ptrLowongan->info.id_lowongan, id_lowongan) == 0
    //           → ketemu = true
    //         else
    //           → prev = curr; curr = curr->next;
    //       (jangan gunakan break/return di dalam perulangan)
    // TODO: Jika ketemu && curr != NULL:
    //       - Jika curr == P->relFirst → P->relFirst = curr->next
    //       - Jika bukan First         → prev->next = curr->next
    //       - Putus pointer sebelum delete: curr->next = NULL; curr->ptrLowongan = NULL;
    //       - Bebaskan memori: delete curr
}

/* -- M4 --
 * I.S.: P tidak NULL.
 * F.S.: Semua lowongan yang dilamar P dicetak. */
void PrintLamaranPelamar(AdrPelamar P) {
    // TODO: Guard: jika P == NULL → keluar tanpa akses pointer
    // TODO: Cetak header: "Lamaran dari [P->info.nama]:"
    // TODO: Jika P->relFirst == NULL → cetak "Belum ada lamaran."
    // TODO: Jika ada, gunakan pointer bantu curr = P->relFirst
    // TODO: Traversal while (curr != NULL):
    //       cek curr->ptrLowongan != NULL sebelum mencetak
    //       curr->ptrLowongan->info (id_lowongan, judul_posisi, perusahaan)
}

/* -- M5 --
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Setiap pelamar yang melamar ke id_lowongan[] dicetak maksimal satu kali. */
void PrintPelamarLowongan(ListPelamar LP, char id_lowongan[]) {
    // TODO: Cetak header: "Pelamar untuk lowongan [id_lowongan]:"
    // TODO: Pointer bantu currP = LP.First
    // TODO: Loop luar: while (currP != NULL) untuk traversal ListPelamar
    // TODO: Di dalam loop luar:
    //       - Gunakan flag bool ketemu = false dan pointer currR = currP->relFirst
    //       - Loop dalam: while (currR != NULL && !ketemu)
    //         cek currR->ptrLowongan != NULL &&
    //             strcmp(currR->ptrLowongan->info.id_lowongan, id_lowongan) == 0
    //         jika cocok → ketemu = true (hentikan loop dalam tanpa break/return)
    //       - DI LUAR loop dalam: jika ketemu == true → cetak info currP
    //         (menjamin setiap Pelamar tercetak maksimal 1 kali / tidak berulang)
    //       - Geser currP = currP->next
    // TODO: Jangan gunakan break/return di dalam perulangan
}

/* -- M6 --
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan true jika P sudah melamar ke id_lowongan[]. */
bool IsAlreadyApplied(AdrPelamar P, char id_lowongan[]) {
    // TODO: Gunakan pointer bantu curr = (P != NULL) ? P->relFirst : NULL
    //       dan variabel hasil (bool hasil = false)
    // TODO: Traversal while (curr != NULL && !hasil):
    //       jika curr->ptrLowongan != NULL &&
    //            strcmp(curr->ptrLowongan->info.id_lowongan, id_lowongan) == 0
    //       → hasil = true
    // TODO: Kembalikan hasil setelah perulangan selesai
}

/* -- M7 --
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Semua ElmtRelasi yang menunjuk ke lowongan tersebut dihapus. */
void DeleteRelasiAllPelamar(ListPelamar &LP, char id_lowongan[]) {
    // TODO: Traversal seluruh ListPelamar (pointer bantu currP = LP.First)
    // TODO: Untuk setiap pelamar (while currP != NULL), panggil DeleteRelasi(currP, id_lowongan)
    //       (aman dipanggil langsung karena DeleteRelasi mengecek ketemu sebelum delete,
    //        sehingga hanya butuh satu kali traversal per pelamar)
    // TODO: Jangan gunakan break/return di dalam perulangan
}

/* -- M8 --
 * I.S.: P tidak NULL.
 * F.S.: Semua ElmtRelasi milik P dihapus; P->relFirst = NULL. */
void DeleteAllRelasi(AdrPelamar P) {
    // TODO: Guard: jika P == NULL → tidak melakukan apa-apa
    // TODO: Inisialisasi SEBELUM loop:
    //       AdrRelasi curr = P->relFirst;
    //       AdrRelasi nextNode = NULL;
    // TODO: Set P->relFirst = NULL sebelum/sesudah loop agar tidak dangling
    // TODO: Traversal while (curr != NULL):
    //       nextNode = curr->next;
    //       curr->next = NULL;
    //       curr->ptrLowongan = NULL;
    //       delete curr;
    //       curr = nextNode;
    //       (jangan akses curr setelah 'delete curr'; gunakan nextNode yang sudah disimpan)
    // TODO: Jangan gunakan break/return di dalam perulangan
}

/* ============================================================
 * IMPLEMENTASI MODUL 4 — ADT BINARY SEARCH TREE (B1–B11)
 * (Dipindahkan dari bst.cpp)
 *
 * CATATAN IMPLEMENTASI:
 * - Tidak boleh menggunakan break atau return di dalam perulangan.
 * - Tidak boleh menggunakan variabel global.
 * - Fungsi rekursif (InsertBSTRek, SearchBSTRek, PrintInOrderRek)
 *   boleh menggunakan return untuk hasil rekursi.
 * - Gunakan new/delete untuk manajemen memori.
 * ============================================================ */

/* -- B1 --
 * I.S.: T sembarang.
 * F.S.: T.root = NULL. */
void CreateBST(BSTTree &T) {
    T.root = NULL;
}

/* -- B2 --
 * I.S.: T terdefinisi.
 * F.S.: Mengembalikan true jika T.root = NULL. */
bool IsEmptyBST(BSTTree T) {
    return (T.root == NULL);
}

/* -- B3 (wrapper) --
 * I.S.: T terdefinisi; data valid; tidak ada duplikat.
 * F.S.: Node baru disisipkan di posisi yang tepat. */
void InsertBST(BSTTree &T, InfotypePelamar data) {
    InsertBSTRek(T.root, data);
}

/* -- B4 (wrapper) --
 * I.S.: T terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id, atau NULL. */
AdrBST SearchBST(BSTTree T, char id[]) {
    // TODO: Panggil dan kembalikan SearchBSTRek(T.root, id)
}

/* -- B5 (wrapper) --
 * I.S.: T terdefinisi.
 * F.S.: Jika id[] ditemukan, node dihapus (termasuk bila root) dan
 *       struktur BST tetap valid. Jika tidak ditemukan, T tidak berubah. */
void DeleteBST(BSTTree &T, char id[]) {
    // TODO: Panggil DeleteBSTRek(T.root, id)
    //       Karena DeleteBSTRek menerima T.root secara reference (&P),
    //       perubahan pada root saat root dihapus otomatis memperbarui T.root.
}

/* -- B6 (wrapper) --
 * I.S.: T terdefinisi.
 * F.S.: Semua node dicetak in-order. */
void PrintInOrderBST(BSTTree T) {
    // TODO: Panggil PrintInOrderRek(T.root)
}

/* ============================================================
 * SUBPROGRAM BANTU (HELPER) BST
 * ============================================================ */

/* -- B7 — Rekursif --
 * I.S.: data valid; tidak ada duplikat.
 * F.S.: Node baru disisipkan pada posisi tepat di subtree P. */
void InsertBSTRek(AdrBST &P, InfotypePelamar data) {
    if (P == NULL) {
        AdrBST newNode = new NodeBST;
        newNode->info = data;
        newNode->left = NULL;
        newNode->right = NULL;
        P = newNode;
    } else {
        int cmp = strcmp(data.id_pelamar, P->info.id_pelamar);
        if (cmp < 0) {
            InsertBSTRek(P->left, data);
        } else if (cmp > 0) {
            InsertBSTRek(P->right, data);
        }
    }
}

/* -- B8 — Rekursif --
 * I.S.: P adalah root subtree yang diperiksa.
 * F.S.: Mengembalikan pointer ke node dengan id, atau NULL. */
AdrBST SearchBSTRek(AdrBST P, char id[]) {
    // TODO: Base case: P == NULL → return NULL (tidak ditemukan)
    // TODO: Jika strcmp(id, P->info.id_pelamar) == 0 → return P
    // TODO: Jika < 0 → return SearchBSTRek(P->left, id)
    // TODO: Jika > 0 → return SearchBSTRek(P->right, id)
    //
    // CATATAN: return di dalam fungsi rekursif diizinkan
    // (larangan hanya untuk return di dalam perulangan)
}

/* -- B9 — Rekursif --
 * I.S.: P adalah root subtree yang akan dicetak.
 * F.S.: Semua node di subtree P dicetak secara in-order. */
void PrintInOrderRek(AdrBST P) {
    // TODO: Base case: P == NULL → langsung return
    // TODO: PrintInOrderRek(P->left)
    // TODO: Cetak P->info (id_pelamar, nama, dll.)
    // TODO: PrintInOrderRek(P->right)
}

/* -- B10 --
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan pointer ke node paling kiri (nilai terkecil). */
AdrBST FindMinBST(AdrBST P) {
    // TODO: Gunakan pointer bantu curr = P
    // TODO: Traversal ke kiri selama curr != NULL && curr->left != NULL:
    //       geser curr = curr->left
    //       (jangan gunakan break atau return di dalam perulangan)
    // TODO: Setelah perulangan selesai, curr menunjuk tepat ke node paling kiri
    // TODO: Kembalikan curr
}

/* -- B11 — Rekursif --
 * I.S.: P terdefinisi (bisa NULL); id[] adalah key yang dicari.
 * F.S.: Node dengan id_pelamar == id[] dihapus dan memori dibebaskan;
 *       pointer P diperbarui langsung (termasuk jika P adalah T.root). */
void DeleteBSTRek(AdrBST &P, char id[]) {
    // TODO: Base case: jika P == NULL → tidak ditemukan, tidak melakukan apa-apa
    // TODO: Jika strcmp(id, P->info.id_pelamar) < 0
    //       → DeleteBSTRek(P->left, id)
    // TODO: Jika strcmp(id, P->info.id_pelamar) > 0
    //       → DeleteBSTRek(P->right, id)
    // TODO: Jika strcmp(id, P->info.id_pelamar) == 0 (node ketemu, termasuk bila P adalah root):
    //   Kasus 1 - Node adalah daun (P->left == NULL && P->right == NULL):
    //     → AdrBST temp = P;
    //     → P = NULL;
    //     → delete temp;
    //   Kasus 2 - Node punya 1 anak (P->left == NULL atau P->right == NULL):
    //     → AdrBST temp = P;
    //     → P = (P->left != NULL) ? P->left : P->right;
    //     → delete temp;
    //   Kasus 3 - Node punya 2 anak (P->left != NULL && P->right != NULL):
    //     → AdrBST succ = FindMinBST(P->right);
    //     → Salin ID successor ke variabel lokal terlebih dahulu (mis. char succId[10];
    //       strcpy(succId, succ->info.id_pelamar);) sebelum node successor dihapus
    //       agar tidak bergantung pada buffer milik node yang akan dibebaskan
    //     → Salin data successor ke node saat ini: P->info = succ->info;
    //     → Hapus node successor: DeleteBSTRek(P->right, succId);
}

/* ============================================================
 * IMPLEMENTASI SUBPROGRAM MENU
 * ============================================================ */

void printHeader() {
    /* I.S.: -
     * F.S.: Header tercetak. */
    // TODO: printf("============================================\n");
    // TODO: printf("  JOB PORTAL AND APPLICANT MANAGEMENT SYSTEM\n");
    // TODO: printf("============================================\n");
}

void printMenuUtama() {
    /* I.S.: -
     * F.S.: Menu utama tercetak. */
    // TODO:
    // printf("\n1. Kelola Pelamar\n");
    // printf("2. Kelola Lowongan Pekerjaan\n");
    // printf("3. Kelola Lamaran\n");
    // printf("4. Pencarian (BST)\n");
    // printf("0. Keluar\n");
    // printf("Pilih: ");
}

void menuKelolaPelamar(ListPelamar &LP, BSTTree &T) {
    /* I.S.: LP dan T terdefinisi.
     * F.S.: Operasi pelamar dijalankan sesuai sub-pilihan dengan
     *       menjaga sinkronisasi LP dan T. */
    // TODO: Tampilkan sub-menu (tanpa break/return dalam perulangan):
    //   1.1 Tambah Pelamar   → input data
    //                          1) Validasi duplikat ID dulu (SearchBST / FindPelamarById)
    //                          2) Jika unik, jaga sinkronisasi LP dan T dengan memanggil
    //                             InsertLastPelamar(LP, data) dan InsertBST(T, data)
    //   1.2 Hapus Pelamar    → input id
    //                          1) Cari node pelamar via FindPelamarById(LP, id)
    //                          2) Jika ditemukan:
    //                             a) Panggil DeleteAllRelasi(P) terlebih dahulu
    //                             b) Jaga sinkronisasi LP dan T dengan memanggil
    //                                DeletePelamarById(LP, id, out) dan DeleteBST(T, id)
    //   1.3 Tampilkan Semua  → PrintListPelamar(LP)
    //   0.  Kembali
}

void menuKelolaLowongan(ListLowongan &LL, ListPelamar &LP) {
    /* I.S.: LL dan LP terdefinisi.
     * F.S.: Operasi lowongan dijalankan sesuai sub-pilihan. */
    // TODO: Tampilkan sub-menu (tanpa break/return dalam perulangan):
    //   2.1 Tambah Lowongan  → input data, InsertFirstLowongan(LL, data)
    //   2.2 Hapus Lowongan   → input id
    //                          1) Pastikan lowongan ada via FindLowonganById(LL, id)
    //                          2) WAJIB bersihkan seluruh relasi yang menunjuk ke
    //                             lowongan ini lebih dulu: DeleteRelasiAllPelamar(LP, id)
    //                          3) Baru panggil DeleteLowonganById(LL, id, out)
    //   2.3 Tampilkan Semua  → PrintListLowongan(LL)
    //   0.  Kembali
}

void menuKelolaLamaran(ListPelamar &LP, ListLowongan &LL) {
    /* I.S.: LP dan LL terdefinisi.
     * F.S.: Operasi lamaran dijalankan sesuai sub-pilihan. */
    // TODO: Tampilkan sub-menu:
    //   3.1 Ajukan Lamaran       → input id pelamar & id lowongan
    //                              cek IsAlreadyApplied
    //                              InsertRelasi
    //   3.2 Lamaran per Pelamar  → input id pelamar
    //                              FindPelamarById → PrintLamaranPelamar
    //   3.3 Pelamar per Lowongan → input id lowongan
    //                              PrintPelamarLowongan
    //   0.  Kembali
}

void menuPencarian(BSTTree T) {
    /* I.S.: T terdefinisi.
     * F.S.: Hasil pencarian ditampilkan. */
    // TODO: Tampilkan sub-menu:
    //   4.1 Cari Pelamar berdasarkan ID → input id, SearchBST, cetak hasil
    //   4.2 Tampilkan Semua (In-Order)  → PrintInOrderBST
    //   0.  Kembali
}
