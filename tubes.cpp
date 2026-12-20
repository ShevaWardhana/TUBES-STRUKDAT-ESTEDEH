#include "tubes.h"

/* =====================================================================
   LIST PELAMAR (Singly Linked List - INSERT LAST)
   ===================================================================== */
void CreateListPelamar(ListPelamar &LP) {
    LP.first = NULL;
}

bool IsEmptyPelamar(ListPelamar LP) {
    return LP.first == NULL;
}

adrPelamar AlokasiPelamar(InfotypePelamar x) {
    adrPelamar P = new ElmtPelamar;
    P->info = x;
    P->next = NULL;
    P->relFirst = NULL;   // belum ada lamaran
    return P;
}

// Tambah pelamar di akhir list + otomatis masuk ke BST.
// Gagal jika ID kosong/duplikat atau usia tidak positif.
bool InsertLastPelamar(ListPelamar &LP, BSTTree &T, InfotypePelamar x) {
    if (strlen(x.id_pelamar) == 0 || x.usia <= 0) return false;
    if (FindPelamarById(LP, x.id_pelamar) != NULL) return false;

    adrPelamar P = AlokasiPelamar(x);
    if (IsEmptyPelamar(LP)) {
        LP.first = P;
    } else {
        adrPelamar Q = LP.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = P;
    }
    InsertBST(T, x);      // sinkronisasi ke BST
    return true;
}

// Ubah data pelamar (ID tidak berubah) di List dan BST sekaligus.
bool UbahPelamar(ListPelamar &LP, BSTTree &T, const char *id, InfotypePelamar dataBaru) {
    adrPelamar P = FindPelamarById(LP, id);
    if (P == NULL || dataBaru.usia <= 0) return false;

    strcpy(dataBaru.id_pelamar, id);   // key tidak boleh berubah
    P->info = dataBaru;

    adrBST N = SearchBST(T, id);
    if (N != NULL) N->info = dataBaru;
    return true;
}

// Hapus pelamar: relasi dihapus dulu, lalu node list, lalu node BST.
bool DeletePelamarById(ListPelamar &LP, BSTTree &T, const char *id) {
    adrPelamar prev = NULL, cur = LP.first;
    while (cur != NULL && strcmp(cur->info.id_pelamar, id) != 0) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return false;

    DeleteRelasiAllPelamar(cur);       // 1. bersihkan semua relasi lamaran
    if (prev == NULL) LP.first = cur->next;
    else prev->next = cur->next;       // 2. lepas dari list
    delete cur;
    DeleteBST(T, id);                  // 3. hapus dari BST
    return true;
}

// Cetak garis pemisah sepanjang n karakter
static void Garis(int n) {
    for (int i = 0; i < n; i++) cout << '-';
    cout << endl;
}

void PrintHeaderPelamar() {
    cout << left << setw(10) << "ID" << setw(22) << "Nama" << setw(6) << "Usia"
         << setw(14) << "Pendidikan" << setw(22) << "Keahlian" << endl;
    Garis(74);
}

void PrintBarisPelamar(const InfotypePelamar &x) {
    cout << left << setw(10) << x.id_pelamar << setw(22) << x.nama << setw(6) << x.usia
         << setw(14) << x.pendidikan << setw(22) << x.keahlian << endl;
}

void PrintListPelamar(ListPelamar LP) {
    if (IsEmptyPelamar(LP)) {
        cout << "Belum ada data pelamar." << endl;
        return;
    }
    PrintHeaderPelamar();
    for (adrPelamar P = LP.first; P != NULL; P = P->next)
        PrintBarisPelamar(P->info);
}

adrPelamar FindPelamarById(ListPelamar LP, const char *id) {
    adrPelamar P = LP.first;
    while (P != NULL && strcmp(P->info.id_pelamar, id) != 0)
        P = P->next;
    return P;
}

int HitungPelamar(ListPelamar LP) {
    int n = 0;
    for (adrPelamar P = LP.first; P != NULL; P = P->next) n++;
    return n;
}

// Bebaskan seluruh node pelamar beserta relasinya (dipanggil saat program selesai)
void DestroyListPelamar(ListPelamar &LP) {
    while (LP.first != NULL) {
        adrPelamar P = LP.first;
        LP.first = P->next;
        DeleteRelasiAllPelamar(P);
        delete P;
    }
}

/* =====================================================================
   LIST LOWONGAN (Singly Linked List - INSERT FIRST)
   ===================================================================== */
void CreateListLowongan(ListLowongan &LL) {
    LL.first = NULL;
}

bool IsEmptyLowongan(ListLowongan LL) {
    return LL.first == NULL;
}

adrLowongan AlokasiLowongan(InfotypeLowongan x) {
    adrLowongan L = new ElmtLowongan;
    L->info = x;
    L->next = NULL;
    return L;
}

// Tambah lowongan di awal list. Gagal jika ID kosong/duplikat atau gaji <= 0.
bool InsertFirstLowongan(ListLowongan &LL, InfotypeLowongan x) {
    if (strlen(x.id_lowongan) == 0 || x.gaji <= 0) return false;
    if (FindLowonganById(LL, x.id_lowongan) != NULL) return false;

    adrLowongan L = AlokasiLowongan(x);
    L->next = LL.first;
    LL.first = L;
    return true;
}

// Hapus lowongan: semua relasi yang menunjuk ke lowongan dibersihkan lebih dulu.
bool DeleteLowonganById(ListLowongan &LL, ListPelamar &LP, const char *id) {
    adrLowongan prev = NULL, cur = LL.first;
    while (cur != NULL && strcmp(cur->info.id_lowongan, id) != 0) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return false;

    DeleteAllRelasi(LP, cur);          // bersihkan relasi agar tidak ada dangling pointer
    if (prev == NULL) LL.first = cur->next;
    else prev->next = cur->next;
    delete cur;
    return true;
}

void PrintHeaderLowongan() {
    cout << left << setw(10) << "ID" << setw(24) << "Posisi" << setw(20) << "Perusahaan"
         << setw(16) << "Gaji (Rp)" << setw(16) << "Kategori" << endl;
    Garis(86);
}

void PrintBarisLowongan(const InfotypeLowongan &x) {
    cout << left << setw(10) << x.id_lowongan << setw(24) << x.judul_posisi
         << setw(20) << x.perusahaan << setw(16) << x.gaji << setw(16) << x.kategori << endl;
}

void PrintListLowongan(ListLowongan LL) {
    if (IsEmptyLowongan(LL)) {
        cout << "Belum ada data lowongan." << endl;
        return;
    }
    PrintHeaderLowongan();
    for (adrLowongan L = LL.first; L != NULL; L = L->next)
        PrintBarisLowongan(L->info);
}

adrLowongan FindLowonganById(ListLowongan LL, const char *id) {
    adrLowongan L = LL.first;
    while (L != NULL && strcmp(L->info.id_lowongan, id) != 0)
        L = L->next;
    return L;
}

void DestroyListLowongan(ListLowongan &LL) {
    while (LL.first != NULL) {
        adrLowongan L = LL.first;
        LL.first = L->next;
        delete L;
    }
}

/* =====================================================================
   RELASI LAMARAN (Multi Linked List MLL-01, many-to-many)
   Pelamar --relFirst--> [Relasi] --ptrLowongan--> node Lowongan asli
   ===================================================================== */
adrRelasi CreateRelasi(adrLowongan L) {
    adrRelasi R = new ElmtRelasi;
    R->ptrLowongan = L;    // pointer ke node asli, bukan salinan
    R->next = NULL;
    return R;
}

// INSERT FIRST pada list relasi milik pelamar P
void InsertRelasi(adrPelamar P, adrRelasi R) {
    R->next = P->relFirst;
    P->relFirst = R;
}

// Batalkan lamaran pelamar P ke lowongan dengan id tertentu
bool DeleteRelasi(adrPelamar P, const char *idLowongan) {
    adrRelasi prev = NULL, cur = P->relFirst;
    while (cur != NULL && strcmp(cur->ptrLowongan->info.id_lowongan, idLowongan) != 0) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return false;

    if (prev == NULL) P->relFirst = cur->next;
    else prev->next = cur->next;
    delete cur;
    return true;
}

// Tampilkan semua lowongan yang dilamar oleh pelamar P
void PrintLamaranPelamar(adrPelamar P) {
    cout << "Lamaran milik " << P->info.nama << " (" << P->info.id_pelamar << "):" << endl;
    if (P->relFirst == NULL) {
        cout << "  Pelamar ini belum melamar lowongan apa pun." << endl;
        return;
    }
    PrintHeaderLowongan();
    for (adrRelasi R = P->relFirst; R != NULL; R = R->next)
        PrintBarisLowongan(R->ptrLowongan->info);
}

// Tampilkan semua pelamar yang melamar lowongan L (tiap pelamar maksimal 1 kali)
void PrintPelamarLowongan(ListPelamar LP, adrLowongan L) {
    cout << "Pelamar pada lowongan " << L->info.judul_posisi << " - "
         << L->info.perusahaan << " (" << L->info.id_lowongan << "):" << endl;
    int jumlah = 0;
    for (adrPelamar P = LP.first; P != NULL; P = P->next) {
        // IsAlreadyApplied hanya mengembalikan true/false, jadi 1 pelamar = 1 baris
        if (IsAlreadyApplied(P, L)) {
            if (jumlah == 0) PrintHeaderPelamar();
            PrintBarisPelamar(P->info);
            jumlah++;
        }
    }
    if (jumlah == 0) cout << "  Belum ada pelamar pada lowongan ini." << endl;
    else cout << "Total pelamar: " << jumlah << endl;
}

bool IsAlreadyApplied(adrPelamar P, adrLowongan L) {
    for (adrRelasi R = P->relFirst; R != NULL; R = R->next)
        if (R->ptrLowongan == L) return true;
    return false;
}

// Hapus SEMUA relasi milik satu pelamar
void DeleteRelasiAllPelamar(adrPelamar P) {
    while (P->relFirst != NULL) {
        adrRelasi R = P->relFirst;
        P->relFirst = R->next;
        delete R;
    }
}

// Hapus SEMUA relasi (milik semua pelamar) yang menunjuk ke lowongan L
void DeleteAllRelasi(ListPelamar &LP, adrLowongan L) {
    for (adrPelamar P = LP.first; P != NULL; P = P->next) {
        adrRelasi prev = NULL, cur = P->relFirst;
        while (cur != NULL) {
            adrRelasi nextR = cur->next;
            if (cur->ptrLowongan == L) {
                if (prev == NULL) P->relFirst = nextR;
                else prev->next = nextR;
                delete cur;
            } else {
                prev = cur;
            }
            cur = nextR;
        }
    }
}

int AjukanLamaran(ListPelamar &LP, ListLowongan &LL, const char *idPelamar, const char *idLowongan) {
    adrPelamar P = FindPelamarById(LP, idPelamar);
    if (P == NULL) return 1;
    adrLowongan L = FindLowonganById(LL, idLowongan);
    if (L == NULL) return 2;
    if (IsAlreadyApplied(P, L)) return 3;
    InsertRelasi(P, CreateRelasi(L));
    return 0;
}

/* =====================================================================
   BINARY SEARCH TREE (key = id_pelamar, dibandingkan dengan strcmp)
   ===================================================================== */
void CreateBST(BSTTree &T) {
    T.root = NULL;
}

bool IsEmptyBST(BSTTree T) {
    return T.root == NULL;
}

adrBST AlokasiNodeBST(InfotypePelamar x) {
    adrBST N = new NodeBST;
    N->info = x;           // BST menyimpan SALINAN data
    N->left = NULL;
    N->right = NULL;
    return N;
}

/* ---------- Versi Iteratif ---------- */
bool InsertBST(BSTTree &T, InfotypePelamar x) {
    if (T.root == NULL) {
        T.root = AlokasiNodeBST(x);
        return true;
    }
    adrBST cur = T.root, parent = NULL;
    while (cur != NULL) {
        int c = strcmp(x.id_pelamar, cur->info.id_pelamar);
        if (c == 0) return false;     // ID duplikat
        parent = cur;
        cur = (c < 0) ? cur->left : cur->right;
    }
    adrBST N = AlokasiNodeBST(x);
    if (strcmp(x.id_pelamar, parent->info.id_pelamar) < 0) parent->left = N;
    else parent->right = N;
    return true;
}

adrBST SearchBST(BSTTree T, const char *id) {
    adrBST cur = T.root;
    while (cur != NULL) {
        int c = strcmp(id, cur->info.id_pelamar);
        if (c == 0) return cur;
        cur = (c < 0) ? cur->left : cur->right;
    }
    return NULL;
}

// Hapus node: 3 kasus (daun, satu anak, dua anak -> In-Order Successor)
bool DeleteBST(BSTTree &T, const char *id) {
    adrBST parent = NULL, cur = T.root;
    while (cur != NULL && strcmp(id, cur->info.id_pelamar) != 0) {
        parent = cur;
        cur = (strcmp(id, cur->info.id_pelamar) < 0) ? cur->left : cur->right;
    }
    if (cur == NULL) return false;

    // Kasus 3: dua anak -> salin data successor, lalu hapus node successor
    if (cur->left != NULL && cur->right != NULL) {
        adrBST sParent = cur, succ = cur->right;
        while (succ->left != NULL) {
            sParent = succ;
            succ = succ->left;
        }
        cur->info = succ->info;
        parent = sParent;
        cur = succ;               // node yang akan dibuang (maksimal 1 anak kanan)
    }

    // Kasus 1 dan 2: daun atau satu anak
    adrBST child = (cur->left != NULL) ? cur->left : cur->right;
    if (parent == NULL) T.root = child;
    else if (parent->left == cur) parent->left = child;
    else parent->right = child;
    delete cur;
    return true;
}

void PrintInOrderBST(BSTTree T) {
    if (IsEmptyBST(T)) {
        cout << "BST kosong." << endl;
        return;
    }
    PrintHeaderPelamar();
    PrintInOrderRek(T.root);
}

/* ---------- Versi Rekursif ---------- */
bool InsertBSTRek(adrBST &node, InfotypePelamar x) {
    if (node == NULL) {
        node = AlokasiNodeBST(x);
        return true;
    }
    int c = strcmp(x.id_pelamar, node->info.id_pelamar);
    if (c == 0) return false;
    if (c < 0) return InsertBSTRek(node->left, x);
    return InsertBSTRek(node->right, x);
}

adrBST SearchBSTRek(adrBST node, const char *id) {
    if (node == NULL) return NULL;
    int c = strcmp(id, node->info.id_pelamar);
    if (c == 0) return node;
    if (c < 0) return SearchBSTRek(node->left, id);
    return SearchBSTRek(node->right, id);
}

// Node paling kiri = ID terkecil
adrBST FindMinBST(adrBST node) {
    if (node == NULL) return NULL;
    while (node->left != NULL) node = node->left;
    return node;
}

bool DeleteBSTRek(adrBST &node, const char *id) {
    if (node == NULL) return false;
    int c = strcmp(id, node->info.id_pelamar);
    if (c < 0) return DeleteBSTRek(node->left, id);
    if (c > 0) return DeleteBSTRek(node->right, id);

    // node ditemukan
    if (node->left == NULL && node->right == NULL) {        // kasus 1: daun
        delete node;
        node = NULL;
    } else if (node->left == NULL) {                        // kasus 2: anak kanan saja
        adrBST temp = node;
        node = node->right;
        delete temp;
    } else if (node->right == NULL) {                       // kasus 2: anak kiri saja
        adrBST temp = node;
        node = node->left;
        delete temp;
    } else {                                                // kasus 3: dua anak
        adrBST succ = FindMinBST(node->right);
        char kunci[MAX_ID];
        strcpy(kunci, succ->info.id_pelamar);               // simpan dulu sebelum node dihapus
        node->info = succ->info;
        DeleteBSTRek(node->right, kunci);
    }
    return true;
}

// In-Order: kiri -> akar -> kanan  (ascending berdasarkan ID)
void PrintInOrderRek(adrBST node) {
    if (node != NULL) {
        PrintInOrderRek(node->left);
        PrintBarisPelamar(node->info);
        PrintInOrderRek(node->right);
    }
}

/* ---------- Pendukung ---------- */
int HitungNodeBST(adrBST node) {
    if (node == NULL) return 0;
    return 1 + HitungNodeBST(node->left) + HitungNodeBST(node->right);
}

// BST dianggap sinkron jika jumlah node sama dan setiap pelamar di list
// ada di BST dengan isi data yang sama.
bool CekSinkronisasi(ListPelamar LP, BSTTree T) {
    if (HitungPelamar(LP) != HitungNodeBST(T.root)) return false;
    for (adrPelamar P = LP.first; P != NULL; P = P->next) {
        adrBST N = SearchBST(T, P->info.id_pelamar);
        if (N == NULL) return false;
        if (strcmp(N->info.nama, P->info.nama) != 0 ||
            N->info.usia != P->info.usia ||
            strcmp(N->info.pendidikan, P->info.pendidikan) != 0 ||
            strcmp(N->info.keahlian, P->info.keahlian) != 0) return false;
    }
    return true;
}

static void HapusSubtree(adrBST &node) {
    if (node != NULL) {
        HapusSubtree(node->left);
        HapusSubtree(node->right);
        delete node;
        node = NULL;
    }
}

void DestroyBST(BSTTree &T) {
    HapusSubtree(T.root);
}
