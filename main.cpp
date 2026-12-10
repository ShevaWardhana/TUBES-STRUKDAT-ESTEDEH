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

    int pilihan = -1;

    /* Loop menu utama
     * I.S.: Semua struktur sudah diinisialisasi.
     * F.S.: Program berjalan sampai pengguna memilih keluar. */
    do {
        printHeader();
        printMenuUtama();
        if (scanf("%d", &pilihan) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            pilihan = -1;
        }

        if (pilihan == 1) {
            menuKelolaPelamar(LP, T);
        } else if (pilihan == 2) {
            menuKelolaLowongan(LL, LP);
        } else if (pilihan == 3) {
            menuKelolaLamaran(LP, LL);
        } else if (pilihan == 4) {
            menuPencarian(T);
        } else if (pilihan == 0) {
            printf("Terima kasih. Program selesai.\n");
        } else {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);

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
    if (P != NULL) {
        P->relFirst = NULL;
    }
}

/* -- M2 — INSERT FIRST pada list relasi --
 * I.S.: P tidak NULL; ptrLow valid; belum ada duplikat lamaran.
 * F.S.: ElmtRelasi baru ditambahkan di awal list relasi P. */
void InsertRelasi(AdrPelamar P, AdrLowongan ptrLow) {
    if (P != NULL && ptrLow != NULL) {
        AdrRelasi newNode = new ElmtRelasi;
        newNode->ptrLowongan = ptrLow;
        newNode->next = P->relFirst;
        P->relFirst = newNode;
    }
}

/* -- M3 --
 * I.S.: P tidak NULL; id_lowongan[] valid.
 * F.S.: Jika ditemukan relasi ke id_lowongan[], ElmtRelasi dihapus;
 *       jika tidak ditemukan, list relasi P tidak berubah. */
void DeleteRelasi(AdrPelamar P, char id_lowongan[]) {
    if (P == NULL) {
        return;
    }

    AdrRelasi prev = NULL;
    AdrRelasi curr = P->relFirst;
    bool ketemu = false;

    while (curr != NULL && !ketemu) {
        if (curr->ptrLowongan != NULL &&
            strcmp(curr->ptrLowongan->info.id_lowongan, id_lowongan) == 0) {
            ketemu = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (ketemu && curr != NULL) {
        if (curr == P->relFirst) {
            P->relFirst = curr->next;
        } else {
            prev->next = curr->next;
        }
        curr->next = NULL;
        curr->ptrLowongan = NULL;
        delete curr;
    }
}

/* -- M4 --
 * I.S.: P tidak NULL.
 * F.S.: Semua lowongan yang dilamar P dicetak. */
void PrintLamaranPelamar(AdrPelamar P) {
    if (P == NULL) {
        return;
    }

    printf("Lamaran dari %s:\n", P->info.nama);
    if (P->relFirst == NULL) {
        printf("Belum ada lamaran.\n");
    } else {
        AdrRelasi curr = P->relFirst;
        while (curr != NULL) {
            if (curr->ptrLowongan != NULL) {
                printf("ID        : %s\n", curr->ptrLowongan->info.id_lowongan);
                printf("Posisi    : %s\n", curr->ptrLowongan->info.judul_posisi);
                printf("Perusahaan: %s\n", curr->ptrLowongan->info.perusahaan);
                printf("Gaji      : %d\n", curr->ptrLowongan->info.gaji);
                printf("Kategori  : %s\n", curr->ptrLowongan->info.kategori);
                printf("--------\n");
            }
            curr = curr->next;
        }
    }
}

/* -- M5 --
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Setiap pelamar yang melamar ke id_lowongan[] dicetak maksimal satu kali. */
void PrintPelamarLowongan(ListPelamar LP, char id_lowongan[]) {
    printf("Pelamar untuk lowongan %s:\n", id_lowongan);
    AdrPelamar currP = LP.First;
    bool adaPelamar = false;

    while (currP != NULL) {
        bool ketemu = false;
        AdrRelasi currR = currP->relFirst;

        while (currR != NULL && !ketemu) {
            if (currR->ptrLowongan != NULL &&
                strcmp(currR->ptrLowongan->info.id_lowongan, id_lowongan) == 0) {
                ketemu = true;
            } else {
                currR = currR->next;
            }
        }

        if (ketemu) {
            adaPelamar = true;
            printf("ID     : %s\n", currP->info.id_pelamar);
            printf("Nama   : %s\n", currP->info.nama);
            printf("Usia   : %d\n", currP->info.usia);
            printf("Pend.  : %s\n", currP->info.pendidikan);
            printf("Ahli   : %s\n", currP->info.keahlian);
            printf("--------\n");
        }

        currP = currP->next;
    }

    if (!adaPelamar) {
        printf("Belum ada pelamar untuk lowongan ini.\n");
    }
}

/* -- M6 --
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan true jika P sudah melamar ke id_lowongan[]. */
bool IsAlreadyApplied(AdrPelamar P, char id_lowongan[]) {
    AdrRelasi curr = (P != NULL) ? P->relFirst : NULL;
    bool hasil = false;

    while (curr != NULL && !hasil) {
        if (curr->ptrLowongan != NULL &&
            strcmp(curr->ptrLowongan->info.id_lowongan, id_lowongan) == 0) {
            hasil = true;
        } else {
            curr = curr->next;
        }
    }

    return hasil;
}

/* -- M7 --
 * I.S.: LP terdefinisi; id_lowongan[] valid.
 * F.S.: Semua ElmtRelasi yang menunjuk ke lowongan tersebut dihapus. */
void DeleteRelasiAllPelamar(ListPelamar &LP, char id_lowongan[]) {
    AdrPelamar currP = LP.First;

    while (currP != NULL) {
        AdrRelasi prevR = NULL;
        AdrRelasi currR = currP->relFirst;

        while (currR != NULL) {
            AdrRelasi nextR = currR->next;

            if (currR->ptrLowongan != NULL &&
                strcmp(currR->ptrLowongan->info.id_lowongan, id_lowongan) == 0) {
                if (currR == currP->relFirst) {
                    currP->relFirst = nextR;
                } else {
                    prevR->next = nextR;
                }
                currR->next = NULL;
                currR->ptrLowongan = NULL;
                delete currR;
                currR = nextR;
            } else {
                prevR = currR;
                currR = nextR;
            }
        }

        currP = currP->next;
    }
}

/* -- M8 --
 * I.S.: P tidak NULL.
 * F.S.: Semua ElmtRelasi milik P dihapus; P->relFirst = NULL. */
void DeleteAllRelasi(AdrPelamar P) {
    if (P == NULL) {
        return;
    }

    AdrRelasi curr = P->relFirst;
    AdrRelasi nextNode = NULL;
    P->relFirst = NULL;

    while (curr != NULL) {
        nextNode = curr->next;
        curr->next = NULL;
        curr->ptrLowongan = NULL;
        delete curr;
        curr = nextNode;
    }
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
    return SearchBSTRek(T.root, id);
}

/* -- B5 (wrapper) --
 * I.S.: T terdefinisi.
 * F.S.: Jika id[] ditemukan, node dihapus (termasuk bila root) dan
 *       struktur BST tetap valid. Jika tidak ditemukan, T tidak berubah. */
void DeleteBST(BSTTree &T, char id[]) {
    DeleteBSTRek(T.root, id);
}

/* -- B6 (wrapper) --
 * I.S.: T terdefinisi.
 * F.S.: Semua node dicetak in-order. */
void PrintInOrderBST(BSTTree T) {
    PrintInOrderRek(T.root);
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
    if (P == NULL) {
        return NULL;
    }

    int cmp = strcmp(id, P->info.id_pelamar);
    if (cmp == 0) {
        return P;
    } else if (cmp < 0) {
        return SearchBSTRek(P->left, id);
    } else {
        return SearchBSTRek(P->right, id);
    }
}

/* -- B9 — Rekursif --
 * I.S.: P adalah root subtree yang akan dicetak.
 * F.S.: Semua node di subtree P dicetak secara in-order. */
void PrintInOrderRek(AdrBST P) {
    if (P == NULL) {
        return;
    }

    PrintInOrderRek(P->left);
    printf("ID     : %s\n", P->info.id_pelamar);
    printf("Nama   : %s\n", P->info.nama);
    printf("Usia   : %d\n", P->info.usia);
    printf("Pend.  : %s\n", P->info.pendidikan);
    printf("Ahli   : %s\n", P->info.keahlian);
    printf("--------\n");
    PrintInOrderRek(P->right);
}

/* -- B10 --
 * I.S.: P tidak NULL.
 * F.S.: Mengembalikan pointer ke node paling kiri (nilai terkecil). */
AdrBST FindMinBST(AdrBST P) {
    AdrBST curr = P;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

/* -- B11 — Rekursif --
 * I.S.: P terdefinisi (bisa NULL); id[] adalah key yang dicari.
 * F.S.: Node dengan id_pelamar == id[] dihapus dan memori dibebaskan;
 *       pointer P diperbarui langsung (termasuk jika P adalah T.root). */
void DeleteBSTRek(AdrBST &P, char id[]) {
    if (P == NULL) {
        return;
    }

    int cmp = strcmp(id, P->info.id_pelamar);
    if (cmp < 0) {
        DeleteBSTRek(P->left, id);
    } else if (cmp > 0) {
        DeleteBSTRek(P->right, id);
    } else {
        if (P->left == NULL && P->right == NULL) {
            AdrBST temp = P;
            P = NULL;
            delete temp;
        } else if (P->left == NULL || P->right == NULL) {
            AdrBST temp = P;
            P = (P->left != NULL) ? P->left : P->right;
            delete temp;
        } else {
            AdrBST succ = FindMinBST(P->right);
            char succId[10];
            strcpy(succId, succ->info.id_pelamar);
            P->info = succ->info;
            DeleteBSTRek(P->right, succId);
        }
    }
}

/* ============================================================
 * IMPLEMENTASI SUBPROGRAM MENU
 * ============================================================ */

void printHeader() {
    /* I.S.: -
     * F.S.: Header tercetak. */
    printf("\n============================================\n");
    printf("  JOB PORTAL AND APPLICANT MANAGEMENT SYSTEM\n");
    printf("============================================\n");
}

void printMenuUtama() {
    /* I.S.: -
     * F.S.: Menu utama tercetak. */
    printf("\n1. Kelola Pelamar\n");
    printf("2. Kelola Lowongan\n");
    printf("3. Kelola Lamaran\n");
    printf("4. Pencarian Pelamar\n");
    printf("0. Keluar\n");
    printf("Masukkan pilihan: ");
}

void menuKelolaPelamar(ListPelamar &LP, BSTTree &T) {
    /* I.S.: LP dan T terdefinisi.
     * F.S.: Operasi pelamar dijalankan sesuai sub-pilihan dengan
     *       menjaga sinkronisasi LP dan T. */
    int pilihan = -1;
    int ch;

    do {
        printf("\n--- KELOLA PELAMAR ---\n");
        printf("1. Tambah Pelamar\n");
        printf("2. Tampilkan Semua Pelamar\n");
        printf("3. Ubah Data Pelamar\n");
        printf("4. Hapus Pelamar\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            pilihan = -1;
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        if (pilihan == 1) {
            InfotypePelamar data;
            printf("ID Pelamar  : ");
            scanf(" %9s", data.id_pelamar);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            if (FindPelamarById(LP, data.id_pelamar) != NULL) {
                printf("ID pelamar sudah terdaftar. Penambahan dibatalkan.\n");
            } else {
                printf("Nama        : ");
                scanf(" %49[^\n]", data.nama);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                do {
                    printf("Usia        : ");
                    if (scanf("%d", &data.usia) != 1) {
                        data.usia = 0;
                    }
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    if (data.usia <= 0) {
                        printf("Usia harus berupa bilangan bulat positif (> 0). Silakan coba lagi.\n");
                    }
                } while (data.usia <= 0);

                printf("Pendidikan  : ");
                scanf(" %19[^\n]", data.pendidikan);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                printf("Keahlian    : ");
                scanf(" %49[^\n]", data.keahlian);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                InsertLastPelamar(LP, data);
                InsertBST(T, data);
                printf("Pelamar berhasil ditambahkan.\n");
            }
        } else if (pilihan == 2) {
            PrintListPelamar(LP);
        } else if (pilihan == 3) {
            char id[10];
            printf("Masukkan ID Pelamar yang akan diubah: ");
            scanf(" %9s", id);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrPelamar P = FindPelamarById(LP, id);
            if (P == NULL) {
                printf("Pelamar dengan ID %s tidak ditemukan.\n", id);
            } else {
                printf("Data ditemukan (ID %s dipertahankan).\n", P->info.id_pelamar);
                printf("Nama baru       : ");
                scanf(" %49[^\n]", P->info.nama);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                do {
                    printf("Usia baru       : ");
                    if (scanf("%d", &P->info.usia) != 1) {
                        P->info.usia = 0;
                    }
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    if (P->info.usia <= 0) {
                        printf("Usia harus berupa bilangan bulat positif (> 0). Silakan coba lagi.\n");
                    }
                } while (P->info.usia <= 0);

                printf("Pendidikan baru : ");
                scanf(" %19[^\n]", P->info.pendidikan);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                printf("Keahlian baru   : ");
                scanf(" %49[^\n]", P->info.keahlian);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                DeleteBST(T, P->info.id_pelamar);
                InsertBST(T, P->info);
                printf("Data pelamar berhasil diperbarui.\n");
            }
        } else if (pilihan == 4) {
            char id[10];
            printf("Masukkan ID Pelamar yang akan dihapus: ");
            scanf(" %9s", id);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrPelamar P = FindPelamarById(LP, id);
            if (P == NULL) {
                printf("Pelamar dengan ID %s tidak ditemukan.\n", id);
            } else {
                InfotypePelamar out;
                DeleteAllRelasi(P);
                DeletePelamarById(LP, id, out);
                DeleteBST(T, id);
                printf("Pelamar %s (%s) berhasil dihapus.\n", out.nama, out.id_pelamar);
            }
        } else if (pilihan != 0) {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);
}

void menuKelolaLowongan(ListLowongan &LL, ListPelamar &LP) {
    /* I.S.: LL dan LP terdefinisi.
     * F.S.: Operasi lowongan dijalankan sesuai sub-pilihan. */
    int pilihan = -1;
    int ch;

    do {
        printf("\n--- KELOLA LOWONGAN ---\n");
        printf("1. Tambah Lowongan\n");
        printf("2. Tampilkan Semua Lowongan\n");
        printf("3. Hapus Lowongan\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            pilihan = -1;
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        if (pilihan == 1) {
            InfotypeLowongan data;
            printf("ID Lowongan   : ");
            scanf(" %9s", data.id_lowongan);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            if (FindLowonganById(LL, data.id_lowongan) != NULL) {
                printf("ID lowongan sudah terdaftar. Penambahan dibatalkan.\n");
            } else {
                printf("Judul Posisi  : ");
                scanf(" %49[^\n]", data.judul_posisi);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                printf("Perusahaan    : ");
                scanf(" %49[^\n]", data.perusahaan);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                do {
                    printf("Gaji          : ");
                    if (scanf("%d", &data.gaji) != 1) {
                        data.gaji = 0;
                    }
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    if (data.gaji <= 0) {
                        printf("Gaji harus berupa bilangan bulat positif (> 0). Silakan coba lagi.\n");
                    }
                } while (data.gaji <= 0);

                printf("Kategori      : ");
                scanf(" %29[^\n]", data.kategori);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                InsertFirstLowongan(LL, data);
                printf("Lowongan berhasil ditambahkan.\n");
            }
        } else if (pilihan == 2) {
            PrintListLowongan(LL);
        } else if (pilihan == 3) {
            char id[10];
            printf("Masukkan ID Lowongan yang akan dihapus: ");
            scanf(" %9s", id);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            if (FindLowonganById(LL, id) == NULL) {
                printf("Lowongan dengan ID %s tidak ditemukan.\n", id);
            } else {
                InfotypeLowongan out;
                DeleteRelasiAllPelamar(LP, id);
                DeleteLowonganById(LL, id, out);
                printf("Lowongan %s (%s) berhasil dihapus.\n", out.judul_posisi, out.id_lowongan);
            }
        } else if (pilihan != 0) {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);
}

void menuKelolaLamaran(ListPelamar &LP, ListLowongan &LL) {
    /* I.S.: LP dan LL terdefinisi.
     * F.S.: Operasi lamaran dijalankan sesuai sub-pilihan. */
    int pilihan = -1;
    int ch;

    do {
        printf("\n--- KELOLA LAMARAN ---\n");
        printf("1. Tambah Lamaran\n");
        printf("2. Tampilkan Lamaran Berdasarkan Pelamar\n");
        printf("3. Tampilkan Pelamar Berdasarkan Lowongan\n");
        printf("4. Hapus Lamaran\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            pilihan = -1;
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        if (pilihan == 1) {
            char idPelamar[10];
            char idLowongan[10];

            printf("Masukkan ID Pelamar  : ");
            scanf(" %9s", idPelamar);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            printf("Masukkan ID Lowongan : ");
            scanf(" %9s", idLowongan);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrPelamar P = FindPelamarById(LP, idPelamar);
            AdrLowongan L = FindLowonganById(LL, idLowongan);

            if (P == NULL || L == NULL) {
                if (P == NULL) {
                    printf("Pelamar dengan ID %s tidak ditemukan.\n", idPelamar);
                }
                if (L == NULL) {
                    printf("Lowongan dengan ID %s tidak ditemukan.\n", idLowongan);
                }
                printf("Pengajuan lamaran dibatalkan.\n");
            } else if (IsAlreadyApplied(P, idLowongan)) {
                printf("Pelamar %s sudah pernah melamar ke lowongan %s.\n",
                       P->info.id_pelamar, L->info.id_lowongan);
            } else {
                InsertRelasi(P, L);
                printf("Lamaran berhasil ditambahkan.\n");
            }
        } else if (pilihan == 2) {
            char idPelamar[10];
            printf("Masukkan ID Pelamar: ");
            scanf(" %9s", idPelamar);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrPelamar P = FindPelamarById(LP, idPelamar);
            if (P == NULL) {
                printf("Pelamar dengan ID %s tidak ditemukan.\n", idPelamar);
            } else {
                PrintLamaranPelamar(P);
            }
        } else if (pilihan == 3) {
            char idLowongan[10];
            printf("Masukkan ID Lowongan: ");
            scanf(" %9s", idLowongan);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrLowongan L = FindLowonganById(LL, idLowongan);
            if (L == NULL) {
                printf("Lowongan dengan ID %s tidak ditemukan.\n", idLowongan);
            } else {
                PrintPelamarLowongan(LP, idLowongan);
            }
        } else if (pilihan == 4) {
            char idPelamar[10];
            char idLowongan[10];

            printf("Masukkan ID Pelamar  : ");
            scanf(" %9s", idPelamar);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrPelamar P = FindPelamarById(LP, idPelamar);
            if (P == NULL) {
                printf("Pelamar dengan ID %s tidak ditemukan.\n", idPelamar);
            } else {
                printf("Masukkan ID Lowongan : ");
                scanf(" %9s", idLowongan);
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                if (!IsAlreadyApplied(P, idLowongan)) {
                    printf("Relasi lamaran ke lowongan %s tidak ditemukan.\n", idLowongan);
                } else {
                    DeleteRelasi(P, idLowongan);
                    printf("Lamaran berhasil dihapus.\n");
                }
            }
        } else if (pilihan != 0) {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);
}

void menuPencarian(BSTTree T) {
    /* I.S.: T terdefinisi.
     * F.S.: Hasil pencarian ditampilkan. */
    int pilihan = -1;
    int ch;

    do {
        printf("\n--- PENCARIAN PELAMAR (BST) ---\n");
        printf("1. Cari Pelamar Berdasarkan ID\n");
        printf("2. Tampilkan Seluruh Pelamar Berdasarkan Urutan ID\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("Masukkan pilihan: ");

        if (scanf("%d", &pilihan) != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            pilihan = -1;
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }

        if (pilihan == 1) {
            char id[10];
            printf("Masukkan ID Pelamar: ");
            scanf(" %9s", id);
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            AdrBST hasil = SearchBST(T, id);
            if (hasil == NULL) {
                printf("Pelamar dengan ID %s tidak ditemukan.\n", id);
            } else {
                printf("Data pelamar ditemukan:\n");
                printf("ID     : %s\n", hasil->info.id_pelamar);
                printf("Nama   : %s\n", hasil->info.nama);
                printf("Usia   : %d\n", hasil->info.usia);
                printf("Pend.  : %s\n", hasil->info.pendidikan);
                printf("Ahli   : %s\n", hasil->info.keahlian);
            }
        } else if (pilihan == 2) {
            if (IsEmptyBST(T)) {
                printf("Data pelamar pada BST kosong.\n");
            } else {
                PrintInOrderBST(T);
            }
        } else if (pilihan != 0) {
            printf("Pilihan tidak valid. Silakan coba lagi.\n");
        }
    } while (pilihan != 0);
}
