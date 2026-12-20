#include "tubes.h"
#include <cstdlib>
#include <cctype>

/* =====================================================================
   FUNGSI BANTU INPUT (validasi input pengguna)
   ===================================================================== */
static bool inputHabis = false;   // true jika input sudah habis (EOF)

static void trim(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
    int i = 0;
    while (s[i] != '\0' && isspace((unsigned char)s[i])) i++;
    if (i > 0) memmove(s, s + i, strlen(s + i) + 1);
}

// Baca string tidak kosong dengan panjang < ukuran
static void bacaString(const char *prompt, char *hasil, int ukuran) {
    char tmp[256];
    while (true) {
        cout << prompt;
        if (!cin.getline(tmp, 256)) {
            if (cin.eof()) { inputHabis = true; hasil[0] = '\0'; return; }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  [!] Input terlalu panjang." << endl;
            continue;
        }
        trim(tmp);
        if (strlen(tmp) == 0) { cout << "  [!] Input tidak boleh kosong." << endl; continue; }
        if ((int)strlen(tmp) >= ukuran) {
            cout << "  [!] Maksimal " << ukuran - 1 << " karakter." << endl;
            continue;
        }
        strcpy(hasil, tmp);
        return;
    }
}

// Baca bilangan bulat pada rentang [minV, maxV]. Jika input habis, kembalikan maxV
// (opsi terakhir pada setiap menu adalah Kembali/Keluar).
static long long bacaAngka(const char *prompt, long long minV, long long maxV) {
    char tmp[256];
    while (true) {
        cout << prompt;
        if (!cin.getline(tmp, 256)) {
            if (cin.eof()) { inputHabis = true; return maxV; }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "  [!] Input tidak valid." << endl;
            continue;
        }
        trim(tmp);
        char *end;
        long long v = strtoll(tmp, &end, 10);
        if (tmp[0] == '\0' || *end != '\0') {
            cout << "  [!] Input harus berupa angka bulat." << endl;
            continue;
        }
        if (v < minV || v > maxV) {
            cout << "  [!] Angka harus antara " << minV << " dan " << maxV << "." << endl;
            continue;
        }
        return v;
    }
}

static void judul(const char *teks) {
    cout << endl << "==============================================" << endl;
    cout << "  " << teks << endl;
    cout << "==============================================" << endl;
}

/* =====================================================================
   SUBMENU 1: KELOLA PELAMAR
   ===================================================================== */
static void tambahPelamar(ListPelamar &LP, BSTTree &T) {
    InfotypePelamar x;
    bacaString("ID Pelamar        : ", x.id_pelamar, MAX_ID);
    if (inputHabis) return;
    if (FindPelamarById(LP, x.id_pelamar) != NULL) {
        cout << "[GAGAL] ID pelamar sudah digunakan." << endl;
        return;
    }
    bacaString("Nama              : ", x.nama, MAX_STR);
    x.usia = (int)bacaAngka("Usia              : ", 1, 100);
    bacaString("Pendidikan        : ", x.pendidikan, MAX_STR);
    bacaString("Keahlian          : ", x.keahlian, MAX_STR);
    if (inputHabis) return;

    if (InsertLastPelamar(LP, T, x)) cout << "[OK] Pelamar ditambahkan (List dan BST sudah sinkron)." << endl;
    else cout << "[GAGAL] Data pelamar tidak valid." << endl;
}

static void ubahPelamar(ListPelamar &LP, BSTTree &T) {
    char id[MAX_ID];
    bacaString("ID pelamar yang diubah : ", id, MAX_ID);
    if (inputHabis) return;
    adrPelamar P = FindPelamarById(LP, id);
    if (P == NULL) { cout << "[GAGAL] Pelamar tidak ditemukan." << endl; return; }

    cout << "Data saat ini:" << endl;
    PrintHeaderPelamar();
    PrintBarisPelamar(P->info);
    cout << "Masukkan data baru (ID tidak dapat diubah):" << endl;

    InfotypePelamar baru;
    strcpy(baru.id_pelamar, id);
    bacaString("Nama baru         : ", baru.nama, MAX_STR);
    baru.usia = (int)bacaAngka("Usia baru         : ", 1, 100);
    bacaString("Pendidikan baru   : ", baru.pendidikan, MAX_STR);
    bacaString("Keahlian baru     : ", baru.keahlian, MAX_STR);
    if (inputHabis) return;

    if (UbahPelamar(LP, T, id, baru)) cout << "[OK] Data pelamar diperbarui di List dan BST." << endl;
    else cout << "[GAGAL] Data tidak valid." << endl;
}

static void hapusPelamar(ListPelamar &LP, BSTTree &T) {
    char id[MAX_ID];
    bacaString("ID pelamar yang dihapus : ", id, MAX_ID);
    if (inputHabis) return;
    if (DeletePelamarById(LP, T, id))
        cout << "[OK] Pelamar beserta seluruh lamarannya dihapus (List dan BST)." << endl;
    else
        cout << "[GAGAL] Pelamar tidak ditemukan." << endl;
}

static void menuPelamar(ListPelamar &LP, BSTTree &T) {
    int pilih;
    do {
        judul("KELOLA DATA PELAMAR");
        cout << " 1. Tambah pelamar" << endl;
        cout << " 2. Tampilkan seluruh pelamar" << endl;
        cout << " 3. Ubah data pelamar" << endl;
        cout << " 4. Hapus pelamar" << endl;
        cout << " 5. Kembali" << endl;
        pilih = (int)bacaAngka("Pilih menu : ", 1, 5);
        switch (pilih) {
            case 1: tambahPelamar(LP, T); break;
            case 2: PrintListPelamar(LP); break;
            case 3: ubahPelamar(LP, T); break;
            case 4: hapusPelamar(LP, T); break;
        }
    } while (pilih != 5);
}

/* =====================================================================
   SUBMENU 2: KELOLA LOWONGAN
   ===================================================================== */
static void tambahLowongan(ListLowongan &LL) {
    InfotypeLowongan x;
    bacaString("ID Lowongan       : ", x.id_lowongan, MAX_ID);
    if (inputHabis) return;
    if (FindLowonganById(LL, x.id_lowongan) != NULL) {
        cout << "[GAGAL] ID lowongan sudah digunakan." << endl;
        return;
    }
    bacaString("Judul posisi      : ", x.judul_posisi, MAX_STR);
    bacaString("Perusahaan        : ", x.perusahaan, MAX_STR);
    x.gaji = bacaAngka("Gaji (Rp)         : ", 1, 100000000000LL);
    bacaString("Kategori          : ", x.kategori, MAX_STR);
    if (inputHabis) return;

    if (InsertFirstLowongan(LL, x)) cout << "[OK] Lowongan ditambahkan di posisi pertama list." << endl;
    else cout << "[GAGAL] Data lowongan tidak valid." << endl;
}

static void hapusLowongan(ListLowongan &LL, ListPelamar &LP) {
    char id[MAX_ID];
    bacaString("ID lowongan yang dihapus : ", id, MAX_ID);
    if (inputHabis) return;
    if (DeleteLowonganById(LL, LP, id))
        cout << "[OK] Lowongan dihapus dan seluruh relasi lamarannya dibersihkan." << endl;
    else
        cout << "[GAGAL] Lowongan tidak ditemukan." << endl;
}

static void menuLowongan(ListLowongan &LL, ListPelamar &LP) {
    int pilih;
    do {
        judul("KELOLA LOWONGAN PEKERJAAN");
        cout << " 1. Tambah lowongan" << endl;
        cout << " 2. Tampilkan seluruh lowongan" << endl;
        cout << " 3. Hapus lowongan" << endl;
        cout << " 4. Kembali" << endl;
        pilih = (int)bacaAngka("Pilih menu : ", 1, 4);
        switch (pilih) {
            case 1: tambahLowongan(LL); break;
            case 2: PrintListLowongan(LL); break;
            case 3: hapusLowongan(LL, LP); break;
        }
    } while (pilih != 4);
}

/* =====================================================================
   SUBMENU 3: KELOLA LAMARAN
   ===================================================================== */
static void ajukanLamaran(ListPelamar &LP, ListLowongan &LL) {
    if (IsEmptyPelamar(LP) || IsEmptyLowongan(LL)) {
        cout << "[GAGAL] Data pelamar dan lowongan harus tersedia terlebih dahulu." << endl;
        return;
    }
    PrintListPelamar(LP);
    cout << endl;
    PrintListLowongan(LL);
    cout << endl;

    char idP[MAX_ID], idL[MAX_ID];
    bacaString("ID pelamar        : ", idP, MAX_ID);
    bacaString("ID lowongan       : ", idL, MAX_ID);
    if (inputHabis) return;

    switch (AjukanLamaran(LP, LL, idP, idL)) {
        case 0: cout << "[OK] Lamaran berhasil diajukan." << endl; break;
        case 1: cout << "[GAGAL] Pelamar tidak ditemukan." << endl; break;
        case 2: cout << "[GAGAL] Lowongan tidak ditemukan." << endl; break;
        case 3: cout << "[GAGAL] Pelamar sudah pernah melamar lowongan ini." << endl; break;
    }
}

static void lihatLamaranPelamar(ListPelamar &LP) {
    char id[MAX_ID];
    bacaString("ID pelamar : ", id, MAX_ID);
    if (inputHabis) return;
    adrPelamar P = FindPelamarById(LP, id);
    if (P == NULL) cout << "[GAGAL] Pelamar tidak ditemukan." << endl;
    else PrintLamaranPelamar(P);
}

static void lihatPelamarLowongan(ListPelamar &LP, ListLowongan &LL) {
    char id[MAX_ID];
    bacaString("ID lowongan : ", id, MAX_ID);
    if (inputHabis) return;
    adrLowongan L = FindLowonganById(LL, id);
    if (L == NULL) cout << "[GAGAL] Lowongan tidak ditemukan." << endl;
    else PrintPelamarLowongan(LP, L);
}

static void batalkanLamaran(ListPelamar &LP, ListLowongan &LL) {
    char idP[MAX_ID], idL[MAX_ID];
    bacaString("ID pelamar        : ", idP, MAX_ID);
    bacaString("ID lowongan       : ", idL, MAX_ID);
    if (inputHabis) return;

    adrPelamar P = FindPelamarById(LP, idP);
    if (P == NULL) { cout << "[GAGAL] Pelamar tidak ditemukan." << endl; return; }
    if (FindLowonganById(LL, idL) == NULL) { cout << "[GAGAL] Lowongan tidak ditemukan." << endl; return; }

    if (DeleteRelasi(P, idL)) cout << "[OK] Lamaran dibatalkan." << endl;
    else cout << "[GAGAL] Pelamar tidak memiliki lamaran pada lowongan tersebut." << endl;
}

static void menuLamaran(ListPelamar &LP, ListLowongan &LL) {
    int pilih;
    do {
        judul("KELOLA LAMARAN");
        cout << " 1. Ajukan lamaran" << endl;
        cout << " 2. Lihat lowongan yang dilamar pelamar" << endl;
        cout << " 3. Lihat pelamar pada suatu lowongan" << endl;
        cout << " 4. Batalkan lamaran" << endl;
        cout << " 5. Kembali" << endl;
        pilih = (int)bacaAngka("Pilih menu : ", 1, 5);
        switch (pilih) {
            case 1: ajukanLamaran(LP, LL); break;
            case 2: lihatLamaranPelamar(LP); break;
            case 3: lihatPelamarLowongan(LP, LL); break;
            case 4: batalkanLamaran(LP, LL); break;
        }
    } while (pilih != 5);
}

/* =====================================================================
   SUBMENU 4: PENCARIAN BST
   ===================================================================== */
static void cariPelamar(BSTTree &T, bool rekursif) {
    char id[MAX_ID];
    bacaString("ID pelamar yang dicari : ", id, MAX_ID);
    if (inputHabis) return;
    adrBST N = rekursif ? SearchBSTRek(T.root, id) : SearchBST(T, id);
    if (N == NULL) {
        cout << "[TIDAK DITEMUKAN] Pelamar dengan ID " << id << " tidak ada di BST." << endl;
    } else {
        cout << "[DITEMUKAN]" << endl;
        PrintHeaderPelamar();
        PrintBarisPelamar(N->info);
    }
}

static void menuBST(ListPelamar &LP, BSTTree &T) {
    int pilih;
    do {
        judul("PENCARIAN PELAMAR (BST)");
        cout << " 1. Cari pelamar berdasarkan ID (iteratif)" << endl;
        cout << " 2. Cari pelamar berdasarkan ID (rekursif)" << endl;
        cout << " 3. Tampilkan seluruh pelamar ascending (In-Order)" << endl;
        cout << " 4. Cek sinkronisasi List Pelamar dan BST" << endl;
        cout << " 5. Kembali" << endl;
        pilih = (int)bacaAngka("Pilih menu : ", 1, 5);
        switch (pilih) {
            case 1: cariPelamar(T, false); break;
            case 2: cariPelamar(T, true); break;
            case 3: PrintInOrderBST(T); break;
            case 4:
                if (CekSinkronisasi(LP, T)) cout << "[SINKRON] Isi List Pelamar dan BST sama." << endl;
                else cout << "[TIDAK SINKRON] Terdapat perbedaan data!" << endl;
                break;
        }
    } while (pilih != 5);
}

/* =====================================================================
   MAIN
   ===================================================================== */
int main() {
    ListPelamar  LP;
    ListLowongan LL;
    BSTTree      T;

    CreateListPelamar(LP);
    CreateListLowongan(LL);
    CreateBST(T);

    int pilih;
    do {
        cout << endl << "##############################################" << endl;
        cout << "#   JOB PORTAL AND APPLICANT MANAGEMENT SYSTEM   #" << endl;
        cout << "##############################################" << endl;
        cout << " 1. Kelola Data Pelamar" << endl;
        cout << " 2. Kelola Lowongan Pekerjaan" << endl;
        cout << " 3. Kelola Lamaran" << endl;
        cout << " 4. Pencarian Pelamar (BST)" << endl;
        cout << " 5. Keluar" << endl;
        pilih = (int)bacaAngka("Pilih menu : ", 1, 5);
        switch (pilih) {
            case 1: menuPelamar(LP, T); break;
            case 2: menuLowongan(LL, LP); break;
            case 3: menuLamaran(LP, LL); break;
            case 4: menuBST(LP, T); break;
        }
    } while (pilih != 5);

    // Bebaskan seluruh memori sebelum program selesai
    DestroyListPelamar(LP);    // termasuk seluruh node relasi
    DestroyListLowongan(LL);
    DestroyBST(T);

    cout << "Terima kasih. Semua memori telah dibebaskan." << endl;
    return 0;
}
