# TaskRadar

## Keterangan Project

Aplikasi TaskRadar berbasis CLI C++ untuk membantu mahasiswa mengelola dan memprioritaskan tugas kuliah. Program dapat mencatat daftar tugas beserta deadline dan tingkat kesulitannya, menghitung skor urgensi dan mengurutkan prioritas tugas otomatis, memperbarui atau menghapus tugas, serta menyimpan jadwal ke dalam file teks.

Project ini dibuat untuk memenuhi UAS mata kuliah Pemrograman Dasar.

## Fitur

1. Tambah tugas baru (nama tugas, mata kuliah, sisa hari, tingkat sulit 1-10)
2. Lihat tugas berdasarkan prioritas
3. Perbarui sisa hari dan tingkat sulit tugas
4. Hapus tugas yang sudah selesai
5. Simpan jadwal prioritas ke file teks (`jadwal_prioritas.txt`)
6. Simpan dan muat data otomatis (`data_tugas.txt`)

Skor urgensi dihitung dengan rumus `(tingkatSulit * 10) / sisaHari`. Kalau deadline-nya hari ini atau sudah lewat, pembaginya pakai `0.5` supaya nggak pembagian dengan nol.

Status tugas:

- `DARURAT` kalau skor >= 30
- `PENTING` kalau skor >= 15
- `SANTAI` kalau skor di bawah 15

## Materi Implementasi

Perulangan dan kondisional digunakan untuk menjalankan alur menu utama, memvalidasi input pengguna, menentukan status tingkat urgensi tugas, serta mendukung proses save dan load file. Fungsi digunakan untuk memodularisasi operasi CRUD (Create, Read, Update, Delete) dan perhitungan skor prioritas, sementara File digunakan untuk menyimpan data tugas secara permanen serta mengekspor jadwal prioritas. Array dimanfaatkan untuk menampung dan memanipulasi data tugas sementara selama program berjalan, yang dipadukan dengan struct sebagai template struktur data tugas, pointer untuk mengakses dan memperbarui data secara langsung di memori, serta rekursif untuk mengurutkan daftar tugas secara otomatis berdasarkan skor urgensi tertinggi.

## Struktur File

- `main.cpp` - seluruh kode program
- `data_tugas.txt` - data tugas yang tersimpan otomatis
- `jadwal_prioritas.txt` - hasil ekspor jadwal prioritas
- `docs/PANDUAN_TIM.md` - panduan kerja tim

## Cara Menjalankan

### Linux / Mac / Git Bash

```bash
mkdir -p build
g++ main.cpp -o build/TaskRadar
./build/TaskRadar
```

### Windows (CMD / PowerShell)

```bash
mkdir build
g++ main.cpp -o build/TaskRadar.exe
.\build\TaskRadar.exe
```

## Menu Program

```text
1. Tambah Tugas
2. Lihat Tugas (Urut Prioritas)
3. Perbarui Tugas
4. Hapus Tugas (Tandai Selesai)
5. Simpan Jadwal ke File Teks
0. Simpan Data & Keluar
```

## Format Data

File `data_tugas.txt` pakai pemisah `|`:

```text
jumlah_tugas
nama|matkul|sisaHari|tingkatSulit|skorUrgensi|tanggalCatat
```

## Catatan

- Data disimpan saat keluar lewat menu `0`, lalu dimuat lagi pas program dijalankan.
- `sisaHari` tidak berkurang otomatis tiap hari. Kalau deadline berubah, update lewat menu `3`.
- Nama tugas dan mata kuliah tidak boleh mengandung karakter `|` karena dipakai sebagai pemisah data.

## Anggota Kelompok

| No | Nama | NIM | Bagian |
|---|---|---|---|
| 1 | Muhammad Geral Herpavy | 26051204152 | Konstanta, struct, fungsi bantu, menu utama & `main` |
| 2 | Marson Arya Bagas Prasetyo | 26051204126 | Skor, status, tambah tugas |
| 3 | Achmad Rehan Wijaya Putra | 26051204016 | Pengurutan rekursif, tabel, lihat tugas |
| 4 | Matthew Fernandes Hia | 26051204150 | Perbarui dan hapus tugas |
| 5 | Paksi Dimas Priambodo | 26051204032 | Simpan dan muat data |
| 6 | Bastio Septoaji | 26051204124 | Simpan jadwal ke file teks |
