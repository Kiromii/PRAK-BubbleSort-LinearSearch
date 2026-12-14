#ifndef SEARCHING_H
#define SEARCHING_H

#include "mahasiswa.h"

/*
 * Linear Search berdasarkan NIM (pencocokan persis).
 * Mengembalikan indeks data, atau -1 bila tidak ditemukan.
 * `perbandingan` (boleh NULL) diisi jumlah perbandingan yang dilakukan.
 */
int linearSearchNIM(const Mahasiswa data[], int n, const char *nim,
                    int *perbandingan);

/*
 * Linear Search berdasarkan Nama (mengandung kata kunci, tidak
 * membedakan huruf besar/kecil). Indeks semua data yang cocok disimpan
 * di `hasil[]`. Mengembalikan jumlah data yang cocok.
 */
int linearSearchNama(const Mahasiswa data[], int n, const char *kataKunci,
                     int hasil[], int *perbandingan);

#endif
