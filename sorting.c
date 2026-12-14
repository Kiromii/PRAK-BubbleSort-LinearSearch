#include <ctype.h>
#include <string.h>
#include "sorting.h"

/* Perbandingan string tanpa membedakan huruf besar/kecil */
static int bandingkanTeks(const char *a, const char *b)
{
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb)
            return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

/* Mengembalikan <0 bila a < b, 0 bila sama, >0 bila a > b */
static int bandingkan(const Mahasiswa *a, const Mahasiswa *b, KriteriaUrut k)
{
    switch (k) {
    case URUT_NIM:
        return strcmp(a->nim, b->nim);
    case URUT_NAMA:
        return bandingkanTeks(a->nama, b->nama);
    case URUT_NILAI:
        return (a->nilai > b->nilai) - (a->nilai < b->nilai);
    }
    return 0;
}

void bubbleSort(Mahasiswa data[], int n, KriteriaUrut kriteria,
                ArahUrut arah, StatistikSort *stat)
{
    stat->putaran = 0;
    stat->perbandingan = 0;
    stat->pertukaran = 0;

    for (int i = 0; i < n - 1; i++) {
        int adaTukar = 0;
        stat->putaran++;

        for (int j = 0; j < n - 1 - i; j++) {
            stat->perbandingan++;
            int hasil = bandingkan(&data[j], &data[j + 1], kriteria);
            int harusTukar = (arah == NAIK) ? (hasil > 0) : (hasil < 0);

            if (harusTukar) {
                Mahasiswa temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
                stat->pertukaran++;
                adaTukar = 1;
            }
        }

        if (!adaTukar)   /* data sudah terurut, hentikan lebih awal */
            break;
    }
}
