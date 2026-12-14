# Sistem Data Mahasiswa (C) — Bubble Sort & Linear Search

Program terminal sederhana untuk mengelola data mahasiswa (NIM, Nama, Nilai)
dengan fitur **pengurutan (Bubble Sort)** dan **pencarian (Linear Search)**.

## Struktur File

| File          | Keterangan                                      |
|---------------|-------------------------------------------------|
| `main.c`      | Menu utama, input/output terminal               |
| `sorting.c/h` | Implementasi Bubble Sort (NIM / Nama / Nilai)   |
| `searching.c/h` | Implementasi Linear Search (NIM / Nama)       |
| `mahasiswa.h` | Definisi struct `Mahasiswa` dan konstanta       |
| `Makefile`    | Build otomatis                                  |

## Cara Kompilasi & Menjalankan

Linux / macOS / MSYS2 / WSL:

```bash
make          # kompilasi
./sistem_mahasiswa
```

Atau tanpa `make` (termasuk Windows dengan MinGW):

```bash
gcc -Wall -std=c99 -o sistem_mahasiswa main.c sorting.c searching.c
./sistem_mahasiswa        # Windows: sistem_mahasiswa.exe
```

## Fitur

1. **Tambah data** — validasi NIM unik, panjang teks, dan nilai 0–100.
2. **Tampilkan data** — dalam bentuk tabel.
3. **Urutkan (Bubble Sort)** — berdasarkan NIM, Nama, atau Nilai; naik atau turun.
   Menampilkan statistik putaran, perbandingan, dan pertukaran.
4. **Cari (Linear Search)** — berdasarkan NIM (persis) atau Nama (mengandung
   kata kunci, tidak membedakan huruf besar/kecil).
5. **Muat data contoh** — 8 data untuk mencoba fitur dengan cepat.

## Kompleksitas

| Algoritma     | Terbaik | Rata-rata / Terburuk |
|---------------|---------|----------------------|
| Bubble Sort*  | O(n)    | O(n²)                |
| Linear Search | O(1)    | O(n)                 |

\* Dengan optimasi *early exit* bila tidak ada pertukaran dalam satu putaran.
