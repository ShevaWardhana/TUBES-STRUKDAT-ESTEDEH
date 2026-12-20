#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

/* ===================== KONSTANTA ===================== */
const int MAX_ID  = 15;   // panjang maksimal ID (termasuk '\0')
const int MAX_STR = 50;   // panjang maksimal string biasa (termasuk '\0')

/* ===================== TIPE DATA INFO ===================== */
struct InfotypePelamar {
    char id_pelamar[MAX_ID];
    char nama[MAX_STR];
    int  usia;
    char pendidikan[MAX_STR];
    char keahlian[MAX_STR];
};

struct InfotypeLowongan {
    char id_lowongan[MAX_ID];
    char judul_posisi[MAX_STR];
    char perusahaan[MAX_STR];
    long long gaji;
    char kategori[MAX_STR];
};

/* ===================== TIPE POINTER ===================== */
typedef struct ElmtPelamar  *adrPelamar;
typedef struct ElmtLowongan *adrLowongan;
typedef struct ElmtRelasi   *adrRelasi;
typedef struct NodeBST      *adrBST;

/* ===================== STRUKTUR NODE ===================== */
// Node relasi: hanya menyimpan POINTER ke node lowongan asli (bukan salinan)
struct ElmtRelasi {
    adrLowongan ptrLowongan;
    adrRelasi   next;
};

// Node pelamar (parent pada MLL), relFirst = kepala list relasi milik pelamar
struct ElmtPelamar {
    InfotypePelamar info;
    adrPelamar      next;
    adrRelasi       relFirst;
};

// Node lowongan (child pada MLL)
struct ElmtLowongan {
    InfotypeLowongan info;
    adrLowongan      next;
};

// Node BST: menyimpan SALINAN data pelamar, key = id_pelamar
struct NodeBST {
    InfotypePelamar info;
    adrBST left;
    adrBST right;
};

struct ListPelamar  { adrPelamar  first; };
struct ListLowongan { adrLowongan first; };
struct BSTTree      { adrBST      root;  };

/* ===================== LIST PELAMAR (INSERT LAST) ===================== */
void       CreateListPelamar(ListPelamar &LP);
bool       IsEmptyPelamar(ListPelamar LP);
adrPelamar AlokasiPelamar(InfotypePelamar x);
bool       InsertLastPelamar(ListPelamar &LP, BSTTree &T, InfotypePelamar x);
bool       UbahPelamar(ListPelamar &LP, BSTTree &T, const char *id, InfotypePelamar dataBaru);
bool       DeletePelamarById(ListPelamar &LP, BSTTree &T, const char *id);
void       PrintListPelamar(ListPelamar LP);
adrPelamar FindPelamarById(ListPelamar LP, const char *id);
int        HitungPelamar(ListPelamar LP);
void       DestroyListPelamar(ListPelamar &LP);
void       PrintHeaderPelamar();
void       PrintBarisPelamar(const InfotypePelamar &x);

/* ===================== LIST LOWONGAN (INSERT FIRST) ===================== */
void        CreateListLowongan(ListLowongan &LL);
bool        IsEmptyLowongan(ListLowongan LL);
adrLowongan AlokasiLowongan(InfotypeLowongan x);
bool        InsertFirstLowongan(ListLowongan &LL, InfotypeLowongan x);
bool        DeleteLowonganById(ListLowongan &LL, ListPelamar &LP, const char *id);
void        PrintListLowongan(ListLowongan LL);
adrLowongan FindLowonganById(ListLowongan LL, const char *id);
void        DestroyListLowongan(ListLowongan &LL);
void        PrintHeaderLowongan();
void        PrintBarisLowongan(const InfotypeLowongan &x);

/* ===================== RELASI LAMARAN (MLL-01) ===================== */
adrRelasi CreateRelasi(adrLowongan L);
void      InsertRelasi(adrPelamar P, adrRelasi R);                 // insert first
bool      DeleteRelasi(adrPelamar P, const char *idLowongan);      // batalkan lamaran
void      PrintLamaranPelamar(adrPelamar P);
void      PrintPelamarLowongan(ListPelamar LP, adrLowongan L);
bool      IsAlreadyApplied(adrPelamar P, adrLowongan L);
void      DeleteRelasiAllPelamar(adrPelamar P);                    // hapus semua relasi 1 pelamar
void      DeleteAllRelasi(ListPelamar &LP, adrLowongan L);         // hapus semua relasi ke 1 lowongan
// 0 = berhasil, 1 = pelamar tidak ada, 2 = lowongan tidak ada, 3 = sudah pernah melamar
int       AjukanLamaran(ListPelamar &LP, ListLowongan &LL, const char *idPelamar, const char *idLowongan);

/* ===================== BINARY SEARCH TREE ===================== */
void   CreateBST(BSTTree &T);
bool   IsEmptyBST(BSTTree T);
adrBST AlokasiNodeBST(InfotypePelamar x);
// versi iteratif
bool   InsertBST(BSTTree &T, InfotypePelamar x);
adrBST SearchBST(BSTTree T, const char *id);
bool   DeleteBST(BSTTree &T, const char *id);
void   PrintInOrderBST(BSTTree T);
// versi rekursif
bool   InsertBSTRek(adrBST &node, InfotypePelamar x);
adrBST SearchBSTRek(adrBST node, const char *id);
adrBST FindMinBST(adrBST node);
bool   DeleteBSTRek(adrBST &node, const char *id);
void   PrintInOrderRek(adrBST node);
// pendukung
int    HitungNodeBST(adrBST node);
bool   CekSinkronisasi(ListPelamar LP, BSTTree T);
void   DestroyBST(BSTTree &T);

#endif // TUBES_H_INCLUDED
