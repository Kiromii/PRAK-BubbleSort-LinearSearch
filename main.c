/*
 * Sistem Data Mahasiswa
 * Fitur : Sorting (Bubble Sort) dan Searching (Linear Search)
 * Bahasa: C (C99) - dijalankan di terminal
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mahasiswa.h"
#include "sorting.h"
#include "searching.h"

static Mahasiswa data[MAX_DATA];
static int jumlah = 0;

/* ------------------------------------------------------------------ */
/*  Utilitas input                                                     */
/* ------------------------------------------------------------------ */

static void pangkas(char *s)
{
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1]))
        s[--len] = '\0';

    size_t awal = 0;
    while (s[awal] && isspace((unsigned char)s[awal]))
        awal++;
    if (awal > 0)
        memmove(s, s + awal, strlen(s + awal) + 1);
}

/* Membaca satu baris non-kosong dari keyboard. */
static void bacaBaris(const char *prompt, char *buf, size_t ukuran)
{
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, (int)ukuran, stdin) == NULL) {
            printf("\nInput berakhir. Program dihentikan.\n");
            exit(0);
        }

        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        } else {                     /* baris terlalu panjang: buang sisanya */
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }

        pangkas(buf);
        if (buf[0] != '\0')
            return;
        printf("  [!] Input tidak boleh kosong.\n");
    }
}

static int bacaInt(const char *prompt, int min, int max)
{
    char buf[64];
    for (;;) {
        bacaBaris(prompt, buf, sizeof buf);
        char *akhir;
        long v = strtol(buf, &akhir, 10);
        if (*akhir == '\0' && v >= min && v <= max)
            return (int)v;
        printf("  [!] Masukkan angka bulat antara %d dan %d.\n", min, max);
    }
}

static float bacaNilai(const char *prompt)
{
    char buf[64];
    for (;;) {
        bacaBaris(prompt, buf, sizeof buf);
        char *akhir;
        float v = strtof(buf, &akhir);
        if (*akhir == '\0' && v >= 0.0f && v <= 100.0f)
            return v;
        printf("  [!] Nilai harus berupa angka antara 0 dan 100.\n");
    }
}

static void tekanEnter(void)
{
    char buf[16];
    printf("\nTekan Enter untuk kembali ke menu...");
    if (fgets(buf, sizeof buf, stdin) == NULL)
        exit(0);
}

/* ------------------------------------------------------------------ */
/*  Tampilan                                                           */
/* ------------------------------------------------------------------ */

static void garis(void)
{
    printf("+-----+------------------+--------------------------------+--------+\n");
}

static void tampilTabel(const Mahasiswa *d, int n)
{
    garis();
    printf("| %-3s | %-16s | %-30s | %-6s |\n", "No", "NIM", "Nama", "Nilai");
    garis();
    for (int i = 0; i < n; i++)
        printf("| %-3d | %-16s | %-30s | %6.2f |\n",
               i + 1, d[i].nim, d[i].nama, d[i].nilai);
    garis();
}

static void tampilMenu(void)
{
    printf("\n==============================================\n");
    printf("      SISTEM DATA MAHASISWA  (%d/%d data)\n", jumlah, MAX_DATA);
    printf("==============================================\n");
    printf(" 1. Tambah data mahasiswa\n");
    printf(" 2. Tampilkan semua data\n");
    printf(" 3. Urutkan data      (Bubble Sort)\n");
    printf(" 4. Cari data         (Linear Search)\n");
    printf(" 5. Muat data contoh\n");
    printf(" 0. Keluar\n");
    printf("----------------------------------------------\n");
}

/* ------------------------------------------------------------------ */
/*  Fitur                                                              */
/* ------------------------------------------------------------------ */

static void tambahData(void)
{
    if (jumlah >= MAX_DATA) {
        printf("\n[!] Data penuh (maksimum %d).\n", MAX_DATA);
        return;
    }

    char tmp[128];
    Mahasiswa m;

    printf("\n--- Tambah Data Mahasiswa ---\n");

    for (;;) {
        bacaBaris("NIM   : ", tmp, sizeof tmp);
        if (strlen(tmp) >= MAX_NIM)
            printf("  [!] NIM maksimal %d karakter.\n", MAX_NIM - 1);
        else if (strchr(tmp, ' '))
            printf("  [!] NIM tidak boleh mengandung spasi.\n");
        else if (linearSearchNIM(data, jumlah, tmp, NULL) != -1)
            printf("  [!] NIM sudah terdaftar.\n");
        else
            break;
    }
    strcpy(m.nim, tmp);

    for (;;) {
        bacaBaris("Nama  : ", tmp, sizeof tmp);
        if (strlen(tmp) >= MAX_NAMA)
            printf("  [!] Nama maksimal %d karakter.\n", MAX_NAMA - 1);
        else
            break;
    }
    strcpy(m.nama, tmp);

    m.nilai = bacaNilai("Nilai : ");

    data[jumlah++] = m;
    printf("\n[OK] Data berhasil ditambahkan.\n");
}

static void tampilSemua(void)
{
    printf("\n--- Daftar Mahasiswa ---\n");
    if (jumlah == 0) {
        printf("[!] Belum ada data.\n");
        return;
    }
    tampilTabel(data, jumlah);
    printf("Total: %d data\n", jumlah);
}

static void menuUrutkan(void)
{
    printf("\n--- Urutkan Data (Bubble Sort) ---\n");
    if (jumlah < 2) {
        printf("[!] Minimal harus ada 2 data untuk diurutkan.\n");
        return;
    }

    printf("Urutkan berdasarkan:\n 1. NIM\n 2. Nama\n 3. Nilai\n");
    int k = bacaInt("Pilihan (1-3): ", 1, 3);

    printf("\nArah pengurutan:\n 1. Naik  (Ascending)\n 2. Turun (Descending)\n");
    int a = bacaInt("Pilihan (1-2): ", 1, 2);

    StatistikSort st;
    bubbleSort(data, jumlah, (KriteriaUrut)(k - 1), (ArahUrut)(a - 1), &st);

    printf("\n[OK] Data berhasil diurutkan.\n\n");
    tampilTabel(data, jumlah);
    printf("Statistik: %d putaran, %d perbandingan, %d pertukaran\n",
           st.putaran, st.perbandingan, st.pertukaran);
}

static void menuCari(void)
{
    printf("\n--- Cari Data (Linear Search) ---\n");
    if (jumlah == 0) {
        printf("[!] Belum ada data untuk dicari.\n");
        return;
    }

    printf("Cari berdasarkan:\n 1. NIM  (persis)\n 2. Nama (mengandung kata kunci)\n");
    int pilih = bacaInt("Pilihan (1-2): ", 1, 2);

    char kunci[128];
    int perbandingan = 0;

    if (pilih == 1) {
        bacaBaris("Masukkan NIM: ", kunci, sizeof kunci);
        int idx = linearSearchNIM(data, jumlah, kunci, &perbandingan);

        if (idx == -1) {
            printf("\n[!] NIM \"%s\" tidak ditemukan.\n", kunci);
        } else {
            printf("\n[OK] Data ditemukan pada urutan ke-%d.\n\n", idx + 1);
            tampilTabel(&data[idx], 1);
        }
    } else {
        bacaBaris("Masukkan nama / kata kunci: ", kunci, sizeof kunci);
        int indeks[MAX_DATA];
        int n = linearSearchNama(data, jumlah, kunci, indeks, &perbandingan);

        if (n == 0) {
            printf("\n[!] Tidak ada nama yang mengandung \"%s\".\n", kunci);
        } else {
            Mahasiswa hasil[MAX_DATA];
            for (int i = 0; i < n; i++)
                hasil[i] = data[indeks[i]];
            printf("\n[OK] Ditemukan %d data.\n\n", n);
            tampilTabel(hasil, n);
        }
    }
    printf("Jumlah perbandingan: %d\n", perbandingan);
}

static void muatDataContoh(void)
{
    static const Mahasiswa contoh[] = {
        {"2023010005", "Rina Kartika",    88.50f},
        {"2023010002", "Budi Santoso",    76.00f},
        {"2023010008", "Agus Wijaya",     91.25f},
        {"2023010001", "Dewi Lestari",    67.75f},
        {"2023010004", "Citra Ayu",       82.00f},
        {"2023010007", "Eko Prasetyo",    59.50f},
        {"2023010003", "Fajar Nugroho",   94.00f},
        {"2023010006", "Budi Hartono",    73.25f},
    };
    int total = (int)(sizeof contoh / sizeof contoh[0]);
    int ditambah = 0;

    for (int i = 0; i < total && jumlah < MAX_DATA; i++) {
        if (linearSearchNIM(data, jumlah, contoh[i].nim, NULL) == -1) {
            data[jumlah++] = contoh[i];
            ditambah++;
        }
    }
    printf("\n[OK] %d data contoh dimuat.\n", ditambah);
}

/* ------------------------------------------------------------------ */

int main(void)
{
    int pilihan;

    do {
        tampilMenu();
        pilihan = bacaInt("Pilih menu (0-5): ", 0, 5);

        switch (pilihan) {
        case 1: tambahData();     tekanEnter(); break;
        case 2: tampilSemua();    tekanEnter(); break;
        case 3: menuUrutkan();    tekanEnter(); break;
        case 4: menuCari();       tekanEnter(); break;
        case 5: muatDataContoh(); tekanEnter(); break;
        case 0: printf("\nTerima kasih. Program selesai.\n"); break;
        }
    } while (pilihan != 0);

    return 0;
}
