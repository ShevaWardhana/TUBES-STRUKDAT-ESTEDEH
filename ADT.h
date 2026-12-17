#ifndef ADT_H
#define ADT_H

#include <stdio.h>
#include <string.h>

/* ============================================================
 * MODUL 1 — ADT LIST PELAMAR (A1–A6)
 * STRUKTUR : Singly Linked List — Strategi INSERT LAST
 * ============================================================ */

/* -- BAGIAN 1: INFOTYPE PELAMAR -- */
typedef struct {
    char id_pelamar[10];   /* Primary key — contoh: "P001"      */
    char nama[50];         /* Nama lengkap pelamar               */
    int  usia;             /* Usia pelamar (tahun)               */
    char pendidikan[20];   /* Jenjang pendidikan: "S1","D3","SMA"*/
    char keahlian[50];     /* Keahlian utama pelamar             */
} InfotypePelamar;

/* -- BAGIAN 2: FORWARD DECLARATION --
 * ElmtRelasi didefinisikan penuh pada Modul 3 di bawah.
 * Digunakan di sini hanya sebagai tipe pointer (AdrRelasi). */
struct ElmtRelasi;
typedef struct ElmtRelasi *AdrRelasi;

/* -- BAGIAN 3: DEKLARASI ELEMEN & LIST PELAMAR -- */
typedef struct ElmtPelamar *AdrPelamar;

typedef struct ElmtPelamar {
    InfotypePelamar info;       /* data isi node pelamar              */
    AdrRelasi       relFirst;   /* pointer ke list relasi (MLL-01)    */
    AdrPelamar      next;       /* pointer ke elemen Pelamar berikutnya */
} ElmtPelamar;

typedef struct {
    AdrPelamar First;           /* pointer ke elemen pertama list     */
} ListPelamar;

/* -- BAGIAN 4: PROTOTYPE SUBPROGRAM PELAMAR (A1–A6) -- */

/* -- A1 --
 * Menginisialisasi list pelamar sebagai list kosong.
 * I.S.: L sembarang.
 * F.S.: L.First = NULL; list siap digunakan. */
void CreateListPelamar(ListPelamar &L);

/* -- A2 --
 * Memeriksa apakah list pelamar kosong.
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan true jika L.First = NULL, false jika tidak.
 *       L tidak berubah. */
bool IsEmptyPelamar(ListPelamar L);

/* -- A3 --
 * Menambahkan pelamar baru di AKHIR list (INSERT LAST).
 * I.S.: L terdefinisi; data berisi informasi pelamar yang valid.
 * F.S.: Node baru dengan info = data ditambahkan di akhir L;
 *       relFirst node baru = NULL; next node baru = NULL. */
void InsertLastPelamar(ListPelamar &L, InfotypePelamar data);

/* -- A4 --
 * Menghapus pelamar dari list berdasarkan id_pelamar.
 * I.S.: L tidak kosong; terdapat node dengan id_pelamar == id[];
 *       seluruh list relasi milik node pelamar tersebut SUDAH
 *       dibersihkan terlebih dahulu melalui DeleteAllRelasi(P)
 *       sebelum node pelamar dihapus agar tidak terjadi memory leak.
 * F.S.: Node dengan id dihapus dari L dan memori dibebaskan;
 *       data pelamar yang dihapus disalin ke out. */
void DeletePelamarById(ListPelamar &L, char id[], InfotypePelamar &out);

/* -- A5 --
 * Mencetak seluruh data pelamar di list ke layar.
 * I.S.: L terdefinisi.
 * F.S.: Semua elemen L dicetak secara berurutan dari First;
 *       L tidak berubah. */
void PrintListPelamar(ListPelamar L);

/* -- A6 --
 * Mencari node pelamar berdasarkan id_pelamar (linear search).
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id_pelamar == id[];
 *       mengembalikan NULL jika tidak ditemukan; L tidak berubah. */
AdrPelamar FindPelamarById(ListPelamar L, char id[]);

/* ============================================================
 * MODUL 2 — ADT LIST LOWONGAN PEKERJAAN (J1–J6)
 * STRUKTUR : Singly Linked List — Strategi INSERT FIRST
 * ============================================================ */

/* -- BAGIAN 1: INFOTYPE LOWONGAN -- */
typedef struct {
    char id_lowongan[10];  /* Primary key — contoh: "LK001"      */
    char judul_posisi[50]; /* Nama posisi yang ditawarkan         */
    char perusahaan[50];   /* Nama perusahaan pembuka lowongan    */
    int  gaji;             /* Kisaran gaji (dalam rupiah)         */
    char kategori[30];     /* Bidang: "IT","Finance","Marketing"  */
} InfotypeLowongan;

/* -- BAGIAN 2: DEKLARASI ELEMEN & LIST LOWONGAN -- */
typedef struct ElmtLowongan *AdrLowongan;

typedef struct ElmtLowongan {
    InfotypeLowongan info;      /* data isi node lowongan             */
    AdrLowongan      next;      /* pointer ke elemen Lowongan berikutnya */
} ElmtLowongan;

typedef struct {
    AdrLowongan First;          /* pointer ke elemen pertama list     */
} ListLowongan;

/* -- BAGIAN 3: PROTOTYPE SUBPROGRAM LOWONGAN (J1–J6) -- */

/* -- J1 --
 * Menginisialisasi list lowongan sebagai list kosong.
 * I.S.: L sembarang.
 * F.S.: L.First = NULL; list siap digunakan. */
void CreateListLowongan(ListLowongan &L);

/* -- J2 --
 * Memeriksa apakah list lowongan kosong.
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan true jika L.First = NULL, false jika tidak.
 *       L tidak berubah. */
bool IsEmptyLowongan(ListLowongan L);

/* -- J3 --
 * Menambahkan lowongan baru di AWAL list (INSERT FIRST).
 * I.S.: L terdefinisi; data berisi informasi lowongan yang valid.
 * F.S.: Node baru dengan info = data ditambahkan di awal L;
 *       next node baru = L.First lama; L.First = node baru. */
void InsertFirstLowongan(ListLowongan &L, InfotypeLowongan data);

/* -- J4 --
 * Menghapus lowongan dari list berdasarkan id_lowongan.
 * I.S.: L tidak kosong; terdapat node dengan id_lowongan == id[];
 *       seluruh relasi pada ListPelamar yang menunjuk ke lowongan
 *       dengan id[] SUDAH dibersihkan terlebih dahulu oleh pengelola
 *       sistem (melalui DeleteRelasiAllPelamar).
 * F.S.: Node dengan id dihapus dari L dan memori dibebaskan;
 *       data lowongan yang dihapus disalin ke out. */
void DeleteLowonganById(ListLowongan &L, char id[], InfotypeLowongan &out);

/* -- J5 --
 * Mencetak seluruh data lowongan di list ke layar.
 * I.S.: L terdefinisi.
 * F.S.: Semua elemen L dicetak secara berurutan dari First;
 *       L tidak berubah. */
void PrintListLowongan(ListLowongan L);

/* -- J6 --
 * Mencari node lowongan berdasarkan id_lowongan (linear search).
 * I.S.: L terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id_lowongan == id[];
 *       mengembalikan NULL jika tidak ditemukan; L tidak berubah. */
AdrLowongan FindLowonganById(ListLowongan L, char id[]);

/* ============================================================
 * MODUL 3 — ADT MULTI LINKED-LIST (MLL-01) — RELASI LAMARAN (M1–M8)
 * MODEL MLL : List relasi sebagai bagian dari elemen list parent
 *             (ElmtPelamar.relFirst).
 * STRATEGI  : INSERT FIRST pada list relasi
 * ============================================================ */

/* -- BAGIAN 1: DEFINISI PENUH ELMT RELASI --
 * (Forward declaration & typedef AdrRelasi ada pada Modul 1 di atas) */
struct ElmtRelasi {
    AdrLowongan ptrLowongan;    /* pointer langsung ke node Lowongan  */
    AdrRelasi   next;           /* pointer ke ElmtRelasi berikutnya   */
};
/* PERINGATAN: ptrLowongan adalah pointer ke node asli di ListLowongan,
 * BUKAN salinan data. Sebelum DeleteLowonganById dipanggil oleh
 * pengelola sistem, relasi yang menunjuk ke lowongan terkait harus
 * dibersihkan terlebih dahulu melalui DeleteRelasiAllPelamar. */

/* -- BAGIAN 2: PROTOTYPE SUBPROGRAM RELASI (M1–M8) -- */

/* -- M1 --
 * Menginisialisasi list relasi milik sebuah node pelamar.
 * I.S.: P tidak NULL (node pelamar sudah dialokasi).
 * F.S.: P->relFirst = NULL; pelamar P belum memiliki lamaran. */
void CreateRelasi(AdrPelamar P);

/* -- M2 --
 * Menambahkan relasi lamaran baru di AWAL list relasi pelamar P
 * (INSERT FIRST). Pelamar P melamar ke lowongan yang ditunjuk ptrLow.
 * I.S.: P tidak NULL; ptrLow tidak NULL dan menunjuk ke node
 *       Lowongan yang valid; P belum melamar ke lowongan tersebut.
 * F.S.: ElmtRelasi baru dengan ptrLowongan = ptrLow ditambahkan
 *       di awal list relasi P; P->relFirst diperbarui. */
void InsertRelasi(AdrPelamar P, AdrLowongan ptrLow);

/* -- M3 --
 * Menghapus relasi lamaran pelamar P ke lowongan dengan id tertentu.
 * I.S.: P tidak NULL; id_lowongan[] valid.
 * F.S.: Jika terdapat ElmtRelasi di relasi P yang ptrLowongan-nya
 *       menunjuk ke node dengan id_lowongan == id[], elemen tersebut
 *       dihapus dari list relasi P dan memorinya dibebaskan;
 *       jika tidak ditemukan, list relasi P tidak berubah. */
void DeleteRelasi(AdrPelamar P, char id_lowongan[]);

/* -- M4 --
 * Mencetak semua lowongan yang telah dilamar oleh pelamar P.
 * I.S.: P tidak NULL.
 * F.S.: Semua data lowongan yang ada di list relasi P dicetak;
 *       list relasi P tidak berubah. */
void PrintLamaranPelamar(AdrPelamar P);

/* -- M5 --
 * Mencetak semua pelamar yang melamar ke lowongan dengan id tertentu.
 * (Traversal seluruh ListPelamar dan list relasinya)
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Setiap pelamar yang relasinya menunjuk ke lowongan dengan
 *       id_lowongan == id[] dicetak maksimal satu kali (tidak berulang);
 *       LP tidak berubah. */
void PrintPelamarLowongan(ListPelamar LP, char id_lowongan[]);

/* -- M6 --
 * Memeriksa apakah pelamar P sudah pernah melamar ke lowongan id[].
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan true jika ada ElmtRelasi di P dengan
 *       ptrLowongan->info.id_lowongan == id[]; P tidak berubah. */
bool IsAlreadyApplied(AdrPelamar P, char id_lowongan[]);

/* -- M7 --
 * Menghapus semua relasi lamaran yang menunjuk ke lowongan dengan
 * id tertentu dari SEMUA pelamar. Dipanggil sebelum menghapus
 * sebuah lowongan dari ListLowongan.
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Semua ElmtRelasi di seluruh pelamar yang ptrLowongan-nya
 *       menunjuk ke lowongan tersebut dihapus; memori dibebaskan. */
void DeleteRelasiAllPelamar(ListPelamar &LP, char id_lowongan[]);

/* -- M8 --
 * Menghapus seluruh list relasi milik pelamar P.
 * Dipanggil sebelum menghapus node pelamar dari ListPelamar.
 * I.S.: P tidak NULL.
 * F.S.: Semua ElmtRelasi di P->relFirst dihapus; memori dibebaskan;
 *       P->relFirst = NULL. */
void DeleteAllRelasi(AdrPelamar P);

/* ============================================================
 * MODUL 4 — ADT BINARY SEARCH TREE (BST) PELAMAR (B1–B11)
 * KUNCI BST : id_pelamar (perbandingan leksikografis)
 * ============================================================ */

/* -- BAGIAN 1: DEKLARASI NODE & TREE BST -- */
typedef struct NodeBST *AdrBST;

typedef struct NodeBST {
    InfotypePelamar info;   /* salinan data pelamar (key = id_pelamar) */
    AdrBST          left;   /* child kiri  — id lebih kecil (strcmp < 0) */
    AdrBST          right;  /* child kanan — id lebih besar (strcmp > 0) */
} NodeBST;

typedef struct {
    AdrBST root;            /* pointer ke root BST */
} BSTTree;

/* -- BAGIAN 2: PROTOTYPE SUBPROGRAM BST (B1–B6) -- */

/* -- B1 --
 * Menginisialisasi BST sebagai tree kosong.
 * I.S.: T sembarang.
 * F.S.: T.root = NULL; tree siap digunakan. */
void CreateBST(BSTTree &T);

/* -- B2 --
 * Memeriksa apakah BST kosong.
 * I.S.: T terdefinisi.
 * F.S.: Mengembalikan true jika T.root = NULL; T tidak berubah. */
bool IsEmptyBST(BSTTree T);

/* -- B3 --
 * Menyisipkan data pelamar ke dalam BST.
 * I.S.: T terdefinisi; data berisi informasi pelamar yang valid;
 *       tidak ada duplikat id_pelamar di T.
 * F.S.: Node baru disisipkan pada posisi yang tepat sesuai
 *       perbandingan id_pelamar (strcmp); struktur BST tetap valid. */
void InsertBST(BSTTree &T, InfotypePelamar data);

/* -- B4 --
 * Mencari node BST berdasarkan id_pelamar.
 * I.S.: T terdefinisi.
 * F.S.: Mengembalikan pointer ke node dengan id_pelamar == id[];
 *       mengembalikan NULL jika tidak ditemukan; T tidak berubah. */
AdrBST SearchBST(BSTTree T, char id[]);

/* -- B5 --
 * Menghapus node BST berdasarkan id_pelamar.
 * I.S.: T terdefinisi (dapat kosong atau berisi data).
 * F.S.: Jika id[] ditemukan, node dihapus dan memori dibebaskan;
 *       struktur BST tetap valid untuk 3 kasus (daun, 1 anak, 2 anak),
 *       termasuk pembaruan T.root jika node yang dihapus adalah root.
 *       Jika T kosong atau id[] tidak ditemukan, T tidak berubah. */
void DeleteBST(BSTTree &T, char id[]);

/* -- B6 --
 * Mencetak semua node BST secara in-order (urutan id_pelamar naik).
 * I.S.: T terdefinisi.
 * F.S.: Semua node dicetak dalam urutan id_pelamar ascending;
 *       T tidak berubah. */
void PrintInOrderBST(BSTTree T);

/* -- BAGIAN 3: SUBPROGRAM BANTU (HELPER) BST (B7–B11) -- */

/* -- B7 (helper) --
 * Menyisipkan data secara rekursif ke subtree dengan root P.
 * I.S.: data valid; tidak ada duplikat.
 * F.S.: Node baru disisipkan pada posisi yang tepat di subtree P. */
void InsertBSTRek(AdrBST &P, InfotypePelamar data);

/* -- B8 (helper) --
 * Mencari node secara rekursif di subtree dengan root P.
 * I.S.: P adalah root subtree yang diperiksa.
 * F.S.: Mengembalikan pointer ke node dengan id, atau NULL. */
AdrBST SearchBSTRek(AdrBST P, char id[]);

/* -- B9 (helper) --
 * Mencetak in-order secara rekursif mulai dari subtree root P.
 * I.S.: P adalah root subtree yang akan dicetak.
 * F.S.: Semua node di subtree P dicetak secara in-order. */
void PrintInOrderRek(AdrBST P);

/* -- B10 (helper) --
 * Mencari node dengan nilai terkecil di subtree (paling kiri).
 * Digunakan saat menghapus node dengan 2 anak (successor).
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan pointer ke node paling kiri di subtree P;
 *       struktur subtree P tidak berubah. */
AdrBST FindMinBST(AdrBST P);

/* -- B11 (helper) --
 * Menghapus node dengan id_pelamar == id[] secara rekursif pada
 * subtree berakar di P. Parameter reference AdrBST &P memungkinkan
 * pembaruan pointer subtree (termasuk T.root) secara langsung.
 * I.S.: P terdefinisi (bisa NULL); id[] adalah key yang dicari.
 * F.S.: Jika ditemukan, node dihapus dan memori dibebaskan untuk
 *       3 kasus (daun, 1 anak, 2 anak dengan in-order successor)
 *       serta pointer P diperbarui. Jika P == NULL, tidak berubah. */
void DeleteBSTRek(AdrBST &P, char id[]);

#endif /* ADT_H */
