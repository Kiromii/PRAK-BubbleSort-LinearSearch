#ifndef SORTING_H
#define SORTING_H

#include "mahasiswa.h"

typedef enum { URUT_NIM = 0, URUT_NAMA, URUT_NILAI } KriteriaUrut;
typedef enum { NAIK = 0, TURUN } ArahUrut;

typedef struct {
    int putaran;       /* jumlah putaran (pass) yang dijalankan */
    int perbandingan;  /* jumlah perbandingan antar elemen      */
    int pertukaran;    /* jumlah pertukaran posisi              */
} StatistikSort;

/*
 * Bubble Sort dengan optimasi early-exit (berhenti bila tidak ada
 * pertukaran dalam satu putaran). Bersifat stabil.
 * Kompleksitas: O(n^2) kasus terburuk/rata-rata, O(n) kasus terbaik.
 */
void bubbleSort(Mahasiswa data[], int n, KriteriaUrut kriteria,
                ArahUrut arah, StatistikSort *stat);

#endif
