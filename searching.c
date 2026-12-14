#include <ctype.h>
#include <string.h>
#include "searching.h"

/* Apakah 'teks' mengandung 'kunci'? */
static int mengandungTeks(const char *teks, const char *kunci)
{
    size_t panjangKunci = strlen(kunci);
    if (panjangKunci == 0)
        return 1;

    for (; *teks; teks++) {
        size_t i = 0;
        while (i < panjangKunci && teks[i] &&
               tolower((unsigned char)teks[i]) ==
               tolower((unsigned char)kunci[i]))
            i++;
        if (i == panjangKunci)
            return 1;
    }
    return 0;
}

int linearSearchNIM(const Mahasiswa data[], int n, const char *nim, int *perbandingan)
{
    int hitung = 0;
    int posisi = -1;

    for (int i = 0; i < n; i++) {
        hitung++;
        if (strcmp(data[i].nim, nim) == 0) {
            posisi = i;
            break;
        }
    }

    if (perbandingan)
        *perbandingan = hitung;
    return posisi;
}

int linearSearchNama(const Mahasiswa data[], int n, const char *kataKunci, int hasil[], int *perbandingan)
{
    int hitung = 0;
    int ditemukan = 0;

    for (int i = 0; i < n; i++) {
        hitung++;
        if (mengandungTeks(data[i].nama, kataKunci))
            hasil[ditemukan++] = i;
    }

    if (perbandingan)
        *perbandingan = hitung;
    return ditemukan;
}
