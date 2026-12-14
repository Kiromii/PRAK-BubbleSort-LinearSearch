#ifndef MAHASISWA_H
#define MAHASISWA_H

#define MAX_DATA 100   /* kapasitas maksimum data      */
#define MAX_NIM  16    /* 15 karakter + '\0'           */
#define MAX_NAMA 31    /* 30 karakter + '\0'           */

typedef struct {
    char  nim[MAX_NIM];
    char  nama[MAX_NAMA];
    float nilai;
} Mahasiswa;

#endif
