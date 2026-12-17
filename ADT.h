#ifndef ADT_H
#define ADT_H

#include <stdio.h>
#include <string.h>

/* MODUL 1 - ADT List Pelamar / Applicant (A1–A6)
 * Singly Linked List, INSERT LAST. */

typedef struct {
    char id_pelamar[10];   /* Primary key, mis. "P001" */
    char nama[50];
    int  usia;
    char pendidikan[20];   /* "S1", "D3", "SMA" */
    char keahlian[50];
} InfotypePelamar;

struct ElmtRelasi;
typedef struct ElmtRelasi *AdrRelasi;

typedef struct ElmtPelamar *AdrPelamar;

typedef struct ElmtPelamar {
    InfotypePelamar info;
    AdrRelasi       relFirst;   /* Head list relasi (MLL-01) */
    AdrPelamar      next;
} ElmtPelamar;

typedef struct {
    AdrPelamar First;
} ListPelamar;

/* Prototype A1–A6 */

/* A1
 * I.S.: L sembarang.
 * F.S.: L.First = NULL; list siap digunakan. */
void CreateListPelamar(ListPelamar &L);

/* A2
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan true jika L.First = NULL, false jika tidak.
 *       L tidak berubah. */
bool IsEmptyPelamar(ListPelamar L);

/* A3 - INSERT LAST.
 * I.S.: L terdefinisi; data berisi informasi pelamar yang valid.
 * F.S.: Node baru dengan info = data ditambahkan di akhir L;
 *       relFirst node baru = NULL; next node baru = NULL. */
void InsertLastPelamar(ListPelamar &L, InfotypePelamar data);

/* A4
 * I.S.: L tidak kosong; terdapat node dengan id_pelamar == id[];
 *       seluruh list relasi milik node pelamar tersebut SUDAH
 *       dibersihkan terlebih dahulu melalui DeleteAllRelasi(P)
 *       sebelum node pelamar dihapus agar tidak terjadi memory leak.
 * F.S.: Node dengan id dihapus dari L dan memori dibebaskan;
 *       data pelamar yang dihapus disalin ke out. */
void DeletePelamarById(ListPelamar &L, char id[], InfotypePelamar &out);

/* A5
 * I.S.: L terdefinisi.
 * F.S.: Semua elemen L dicetak secara berurutan dari First;
 *       L tidak berubah. */
void PrintListPelamar(ListPelamar L);

/* A6 - Linear search.
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id_pelamar == id[];
 *       mengembalikan NULL jika tidak ditemukan; L tidak berubah. */
AdrPelamar FindPelamarById(ListPelamar L, char id[]);

/* MODUL 2 - ADT List Lowongan / Job Vacancy (J1–J6)
 * Singly Linked List, INSERT FIRST. */

typedef struct {
    char id_lowongan[10];  /* Primary key, mis. "LK001" */
    char judul_posisi[50];
    char perusahaan[50];
    int  gaji;             /* Dalam rupiah */
    char kategori[30];     /* "IT", "Finance", "Marketing" */
} InfotypeLowongan;

typedef struct ElmtLowongan *AdrLowongan;

typedef struct ElmtLowongan {
    InfotypeLowongan info;
    AdrLowongan      next;
} ElmtLowongan;

typedef struct {
    AdrLowongan First;
} ListLowongan;

/* Prototype J1–J6 */

/* J1
 * I.S.: L sembarang.
 * F.S.: L.First = NULL; list siap digunakan. */
void CreateListLowongan(ListLowongan &L);

/* J2
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan true jika L.First = NULL, false jika tidak.
 *       L tidak berubah. */
bool IsEmptyLowongan(ListLowongan L);

/* J3 - INSERT FIRST.
 * I.S.: L terdefinisi; data berisi informasi lowongan yang valid.
 * F.S.: Node baru dengan info = data ditambahkan di awal L;
 *       next node baru = L.First lama; L.First = node baru. */
void InsertFirstLowongan(ListLowongan &L, InfotypeLowongan data);

/* J4
 * I.S.: L tidak kosong; terdapat node dengan id_lowongan == id[];
 *       seluruh relasi pada ListPelamar yang menunjuk ke lowongan
 *       dengan id[] SUDAH dibersihkan terlebih dahulu oleh pengelola
 *       sistem (melalui DeleteRelasiAllPelamar).
 * F.S.: Node dengan id dihapus dari L dan memori dibebaskan;
 *       data lowongan yang dihapus disalin ke out. */
void DeleteLowonganById(ListLowongan &L, char id[], InfotypeLowongan &out);

/* J5
 * I.S.: L terdefinisi.
 * F.S.: Semua elemen L dicetak secara berurutan dari First;
 *       L tidak berubah. */
void PrintListLowongan(ListLowongan L);

/* J6 - Linear search.
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id_lowongan == id[];
 *       mengembalikan NULL jika tidak ditemukan; L tidak berubah. */
AdrLowongan FindLowonganById(ListLowongan L, char id[]);

/* MODUL 3 - ADT Relasi Lamaran / Application (M1–M8)
 * Multi Linked List (MLL-01): list relasi menjadi bagian dari elemen
 * parent (ElmtPelamar.relFirst). INSERT FIRST pada list relasi. */

/* Forward declaration dan typedef AdrRelasi ada di Modul 1. */
struct ElmtRelasi {
    AdrLowongan ptrLowongan;    /* Pointer ke node Lowongan asli */
    AdrRelasi   next;
};
/* PERINGATAN: ptrLowongan menunjuk node asli di ListLowongan, bukan salinan.
 * Panggil DeleteRelasiAllPelamar sebelum DeleteLowonganById. */

/* Prototype M1–M8 */

/* M1
 * I.S.: P tidak NULL (node pelamar sudah dialokasi).
 * F.S.: P->relFirst = NULL; pelamar P belum memiliki lamaran. */
void CreateRelasi(AdrPelamar P);

/* M2 - INSERT FIRST: pelamar P melamar ke lowongan ptrLow.
 * I.S.: P tidak NULL; ptrLow tidak NULL dan menunjuk ke node
 *       Lowongan yang valid; P belum melamar ke lowongan tersebut.
 * F.S.: ElmtRelasi baru dengan ptrLowongan = ptrLow ditambahkan
 *       di awal list relasi P; P->relFirst diperbarui. */
void InsertRelasi(AdrPelamar P, AdrLowongan ptrLow);

/* M3
 * I.S.: P tidak NULL; id_lowongan[] valid.
 * F.S.: Jika terdapat ElmtRelasi di relasi P yang ptrLowongan-nya
 *       menunjuk ke node dengan id_lowongan == id[], elemen tersebut
 *       dihapus dari list relasi P dan memorinya dibebaskan;
 *       jika tidak ditemukan, list relasi P tidak berubah. */
void DeleteRelasi(AdrPelamar P, char id_lowongan[]);

/* M4
 * I.S.: P tidak NULL.
 * F.S.: Semua data lowongan yang ada di list relasi P dicetak;
 *       list relasi P tidak berubah. */
void PrintLamaranPelamar(AdrPelamar P);

/* M5 - Traversal seluruh ListPelamar beserta list relasinya.
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Setiap pelamar yang relasinya menunjuk ke lowongan dengan
 *       id_lowongan == id[] dicetak maksimal satu kali (tidak berulang);
 *       LP tidak berubah. */
void PrintPelamarLowongan(ListPelamar LP, char id_lowongan[]);

/* M6
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan true jika ada ElmtRelasi di P dengan
 *       ptrLowongan->info.id_lowongan == id[]; P tidak berubah. */
bool IsAlreadyApplied(AdrPelamar P, char id_lowongan[]);

/* M7 - Dipanggil sebelum menghapus lowongan dari ListLowongan.
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Semua ElmtRelasi di seluruh pelamar yang ptrLowongan-nya
 *       menunjuk ke lowongan tersebut dihapus; memori dibebaskan. */
void DeleteRelasiAllPelamar(ListPelamar &LP, char id_lowongan[]);

/* M8 - Dipanggil sebelum menghapus node pelamar dari ListPelamar.
 * I.S.: P tidak NULL.
 * F.S.: Semua ElmtRelasi di P->relFirst dihapus; memori dibebaskan;
 *       P->relFirst = NULL. */
void DeleteAllRelasi(AdrPelamar P);

/* MODUL 4 - ADT Binary Search Tree Pelamar (B1–B11)
 * Kunci: id_pelamar (perbandingan leksikografis).
 * Node menyimpan salinan data pelamar. */

typedef struct NodeBST *AdrBST;

typedef struct NodeBST {
    InfotypePelamar info;   /* Salinan data pelamar (key = id_pelamar) */
    AdrBST          left;   /* id lebih kecil (strcmp < 0) */
    AdrBST          right;  /* id lebih besar (strcmp > 0) */
} NodeBST;

typedef struct {
    AdrBST root;
} BSTTree;

/* Prototype B1–B6 */

/* B1
 * I.S.: T sembarang.
 * F.S.: T.root = NULL; tree siap digunakan. */
void CreateBST(BSTTree &T);

/* B2
 * I.S.: T terdefinisi.
 * F.S.: Mengembalikan true jika T.root = NULL; T tidak berubah. */
bool IsEmptyBST(BSTTree T);

/* B3
 * I.S.: T terdefinisi; data berisi informasi pelamar yang valid;
 *       tidak ada duplikat id_pelamar di T.
 * F.S.: Node baru disisipkan pada posisi yang tepat sesuai
 *       perbandingan id_pelamar (strcmp); struktur BST tetap valid. */
void InsertBST(BSTTree &T, InfotypePelamar data);

/* B4
 * I.S.: T terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id_pelamar == id[];
 *       mengembalikan NULL jika tidak ditemukan; T tidak berubah. */
AdrBST SearchBST(BSTTree T, char id[]);

/* B5
 * I.S.: T terdefinisi (dapat kosong atau berisi data).
 * F.S.: Jika id[] ditemukan, node dihapus dan memori dibebaskan;
 *       struktur BST tetap valid untuk 3 kasus (daun, 1 anak, 2 anak),
 *       termasuk pembaruan T.root jika node yang dihapus adalah root.
 *       Jika T kosong atau id[] tidak ditemukan, T tidak berubah. */
void DeleteBST(BSTTree &T, char id[]);

/* B6 - Traversal in-order (id_pelamar ascending).
 * I.S.: T terdefinisi.
 * F.S.: Semua node dicetak dalam urutan id_pelamar ascending;
 *       T tidak berubah. */
void PrintInOrderBST(BSTTree T);

/* Helper BST (B7–B11) */

/* B7
 * I.S.: data valid; tidak ada duplikat.
 * F.S.: Node baru disisipkan pada posisi yang tepat di subtree P. */
void InsertBSTRek(AdrBST &P, InfotypePelamar data);

/* B8
 * I.S.: P adalah root subtree yang diperiksa.
 * F.S.: Mengembalikan pointer ke node dengan id, atau NULL. */
AdrBST SearchBSTRek(AdrBST P, char id[]);

/* B9
 * I.S.: P adalah root subtree yang akan dicetak.
 * F.S.: Semua node di subtree P dicetak secara in-order. */
void PrintInOrderRek(AdrBST P);

/* B10 - Dipakai mencari successor saat menghapus node dengan 2 anak.
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan pointer ke node paling kiri di subtree P;
 *       struktur subtree P tidak berubah. */
AdrBST FindMinBST(AdrBST P);

/* B11 - Parameter AdrBST &P memperbarui pointer subtree (termasuk T.root) langsung.
 * I.S.: P terdefinisi (bisa NULL); id[] adalah key yang dicari.
 * F.S.: Jika ditemukan, node dihapus dan memori dibebaskan untuk
 *       3 kasus (daun, 1 anak, 2 anak dengan in-order successor)
 *       serta pointer P diperbarui. Jika P == NULL, tidak berubah. */
void DeleteBSTRek(AdrBST &P, char id[]);

#endif /* ADT_H */