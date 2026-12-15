# 📘 Panduan Kerja Tim — TaskRadar CLI

Dokumen ini berisi informasi lengkap mengenai definisi project, **prototipe tampilan CLI per fitur**, pembagian tugas tim, aturan teknis koding, **GitHub Flow**, dan standar **Conventional Commits** yang wajib diikuti oleh seluruh anggota tim.

---

## 🎯 1. Definisi Project

### Apa itu TaskRadar?
**TaskRadar** adalah aplikasi berbasis CLI (*Command Line Interface*) yang dibuat menggunakan bahasa pemrograman **C++** untuk membantu mahasiswa mengelola serta memprioritaskan tugas kuliah yang menumpuk secara efektif.

Masalah yang diselesaikan: mahasiswa sering bingung menentukan tugas mana yang harus dikerjakan lebih dulu ketika beberapa *deadline* datang bersamaan. TaskRadar menghitung **Skor Urgensi** secara otomatis berdasarkan sisa hari *deadline* dan tingkat kesulitan tugas, lalu mengurutkan daftar tugas dari yang paling darurat hingga yang masih santai.

### Fitur Utama Aplikasi
1. **Tambah Tugas Baru (`Create`):** Mencatat nama tugas, mata kuliah, sisa hari *deadline*, tingkat kesulitan (`1–10`), tanggal catat otomatis, serta menghitung skor dan status urgensi (`DARURAT`, `PENTING`, `SANTAI`).
2. **Lihat Urutan Prioritas Tugas (`Read + Rekursif Sorting`):** Mengurutkan tugas secara otomatis dari skor urgensi tertinggi ke terendah dan menampilkan rekomendasi tugas utama yang harus segera dikerjakan.
3. **Edit Data Tugas (`Update`):** Memperbarui sisa hari *deadline* atau tingkat kesulitan tugas serta menghitung ulang skor urgensinya secara otomatis.
4. **Tandai Tugas Selesai (`Delete`):** Menghapus tugas yang sudah selesai dikerjakan dari daftar aktif.
5. **Cetak Jadwal Prioritas (`.txt`):** Mengekspor daftar prioritas tugas yang sudah terurut rapi ke file `jadwal_prioritas.txt`.
6. **Auto Save & Load Database:** Menyimpan data tugas secara otomatis saat keluar dan memuatnya kembali saat aplikasi dijalankan.

---

## 🖥️ 2. Prototipe Alur Sistem & Tampilan CLI (Acuan Output Tim)

Gunakan prototipe ini sebagai patokan agar tampilan input/output tiap bagian di `main.cpp` seragam dan nyambung dari awal sampai akhir.

### 📌 Menu Utama (`Bagian Orang A`)
Saat aplikasi dijalankan, `muatData()` otomatis membaca data lama dari file, lalu menampilkan menu utama:

```text
=========================================
   TASKRADAR - PRIORITAS TUGAS KULIAH
=========================================
Total Tugas Aktif: 0 Tugas
-----------------------------------------
1. Tambah Tugas Baru
2. Lihat Urutan Prioritas Tugas
3. Edit Data Tugas / Perpanjang Deadline
4. Tandai Tugas Selesai (Hapus)
5. Cetak Jadwal Prioritas ke File (.txt)
0. Simpan & Keluar
=========================================
Pilih menu: _
```

---

### 🔹 Fitur 1: Tambah Tugas Baru (`Bagian Orang B — tambahTugas`)
User menginput nama tugas, mata kuliah, sisa hari *deadline* (`>= 0`), dan tingkat kesulitan (`1–10`). Program menghitung skor pakai `hitungSkor()`, memberi label `tentukanStatus()`, dan mengisi tanggal otomatis lewat `ambilTanggalSekarang()`.

```text
--- TAMBAH TUGAS BARU ---
Nama Tugas           : Projek Akhir Pemdas
Mata Kuliah          : Pemrograman Dasar
Sisa Hari Deadline   : 2
Tingkat Sulit (1-10) : 9

[OK] Tugas berhasil ditambahkan!
     Skor Urgensi : 45
     Status       : [DARURAT - KERJAKAN HARI INI!]
     Dicatat pada : 15/12/2026
```
*(Contoh jika ditambah 2 tugas lagi: `Latihan Soal Kalkulus` [3 hari, sulit 6 -> Skor: 20, `[PENTING - CICIL SEKARANG]`] dan `Makalah Sejarah` [5 hari, sulit 3 -> Skor: 6, `[SANTAI - MASIH AMAN]`]. Jika `sisaHari` diisi `0`, pembaginya memakai `0.5` agar tidak error bagi nol!)*

---

### 🔹 Fitur 2: Lihat Urutan Prioritas Tugas (`Bagian Orang C — lihatPrioritas`)
Program memanggil `urutkanPrioritasRekursif()` untuk mengurutkan array dari skor terbesar ke terkecil, lalu menampilkan tabel rapi beserta rekomendasi tugas nomor 1.

```text
--- URUTAN PRIORITAS TUGAS (TERDARURAT -> SANTAI) ---
No | Tugas                 | Matkul            | Deadline | Sulit | Skor | Status
---------------------------------------------------------------------------------------------------
1  | Projek Akhir Pemdas   | Pemrograman Dasar | 2 hari   | 9/10  | 45   | [DARURAT - KERJAKAN HARI INI!]
2  | Latihan Soal Kalkulus | Kalkulus I        | 3 hari   | 6/10  | 20   | [PENTING - CICIL SEKARANG]
3  | Makalah Sejarah       | Pendidikan Umum   | 5 hari   | 3/10  | 6    | [SANTAI - MASIH AMAN]
---------------------------------------------------------------------------------------------------
Rekomendasi TaskRadar: Segera selesaikan "Projek Akhir Pemdas" terlebih dahulu!
```

---

### 🔹 Fitur 3: Edit Data Tugas / Perpanjang Deadline (`Bagian Orang D — editTugas`)
User memilih nomor tugas dari daftar singkat, lalu memperbarui `sisaHari` dan `tingkatSulit` menggunakan *pointer* `Tugas* t` serta menghitung ulang `skorUrgensi` lewat `hitungSkor()`.

```text
--- EDIT DATA TUGAS ---
1. Projek Akhir Pemdas (Deadline: 2 hari | Sulit: 9/10 | Skor: 45)
2. Latihan Soal Kalkulus (Deadline: 3 hari | Sulit: 6/10 | Skor: 20)
3. Makalah Sejarah (Deadline: 5 hari | Sulit: 3/10 | Skor: 6)

Pilih nomor tugas yang ingin diubah (1-3): 1
Tugas terpilih: Projek Akhir Pemdas

Masukkan sisa hari deadline baru : 7
Masukkan tingkat sulit baru (1-10): 9

[OK] Data tugas berhasil diperbarui!
     Skor Urgensi terbaru: 13 ([SANTAI - MASIH AMAN])
```

---

### 🔹 Fitur 4: Tandai Tugas Selesai (`Bagian Orang D — hapusTugas`)
User memilih nomor tugas yang sudah selesai, melakukan konfirmasi `(y/n)`, lalu data dihapus dengan menggeser elemen array ke kiri.

```text
--- TANDAI TUGAS SELESAI ---
1. Projek Akhir Pemdas (Deadline: 7 hari | Skor: 13)
2. Latihan Soal Kalkulus (Deadline: 3 hari | Skor: 20)
3. Makalah Sejarah (Deadline: 5 hari | Skor: 6)

Pilih nomor tugas yang sudah selesai (1-3): 2
Yakin ingin menghapus "Latihan Soal Kalkulus"? (y/n): y

[OK] Selamat! "Latihan Soal Kalkulus" telah diselesaikan & dihapus dari daftar.
```

---

### 🔹 Fitur 5: Cetak Jadwal Prioritas ke File (`Bagian Orang F — cetakJadwal`)
Program mengurutkan daftar terbaru lewat `urutkanPrioritasRekursif()` lalu menuliskan hasilnya ke file `jadwal_prioritas.txt` lengkap dengan tanggal cetak dari `ambilTanggalSekarang()`.

**Tampilan di CLI:**
```text
--- CETAK JADWAL PRIORITAS ---
[OK] Jadwal berhasil diekspor ke file "jadwal_prioritas.txt"!
```

**Contoh Isi File `jadwal_prioritas.txt` yang Terbuat:**
```text
=== JADWAL PRIORITAS TUGAS (Dicetak: 15/12/2026) ===
1. [SANTAI - MASIH AMAN] Projek Akhir Pemdas (Pemrograman Dasar) - Deadline: 7 hari | Sulit: 9/10 | Skor: 13
2. [SANTAI - MASIH AMAN] Makalah Sejarah (Pendidikan Umum) - Deadline: 5 hari | Sulit: 3/10 | Skor: 6
```

---

### 🔹 Menu 0: Simpan & Keluar (`Bagian Orang E — simpanData & muatData`)
Saat user memilih `0`, `simpanData()` menulis seluruh tugas tersisa ke `data_tugas.txt` agar bisa dimuat lagi oleh `muatData()` ketika program dibuka kembali.

**Tampilan di CLI:**
```text
[OK] Data berhasil disimpan ke "data_tugas.txt".
Terima kasih telah menggunakan TaskRadar!
```

**Contoh Isi File `data_tugas.txt` (Format Simpan untuk Orang E):**
```text
2
Projek Akhir Pemdas|Pemrograman Dasar|7|9|13|15/12/2026
Makalah Sejarah|Pendidikan Umum|5|3|6|15/12/2026
```

---

## ⚠️ 3. Aturan Teknis Penting (Wajib Ditaati!)

Karena ini adalah proyek mata kuliah Pemrograman Dasar, seluruh kode berada di **1 file tunggal (`main.cpp`)** dengan aturan ketat berikut:
* **Library yang BOLEH dipakai hanya:** `<iostream>`, `<string>`, `<cmath>`, `<ctime>`, `<cstring>`, `<cstdint>`, dan `<fstream>`.
* **DILARANG KERAS** menambahkan header STL lain seperti `<vector>`, `<algorithm>`, `<iomanip>`, `<sstream>`, `<limits>`, atau `<cstdlib>`. *(Fungsi pembantu dan struct sudah disiapkan oleh Ketua di bagian atas `main.cpp`).*
* **Disiplin Wilayah Kerja:** Setiap anggota **HANYA boleh mengedit kode di dalam batas komentar bagian miliknya sendiri** di `main.cpp` agar tidak merusak pekerjaan teman dan terhindar dari *Merge Conflict*.
* **Materi Wajib & Bonus yang Diterapkan:** Kondisional, Perulangan, Array, Fungsi, File (`<fstream>`), Struct, Pointer, dan Rekursif.

---

## 👥 4. Daftar Anggota & Pembagian Tugas

*(Catatan: Tugas di luar Ketua dibagi secara acak dan dipetakan langsung ke bagian fungsi di dalam `main.cpp`)*

| No | NIM & Nama Lengkap | Alias | Peran & Wilayah di `main.cpp` | Tugas Spesifik yang Dikerjakan | Branch GitHub |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | `[Isi NIM]` - `[Isi Nama Lengkap]` | **Gerrawr** | **Orang A (Ketua / Integrator)**<br>*Zona Atas & Bawah (`main`)* | Setup repo GitHub & `.gitignore`, membuat `struct Tugas`, `inputAngka()`, `ambilTanggalSekarang()`, menu `main()`, serta me-*review* & me-*merge* Pull Request. | `main` *(setup awal)* / `fix/menu-utama` |
| 2 | `[Isi NIM]` - `[Isi Nama Lengkap]` | **Eita** | **Bagian Orang B**<br>*Skor & Tambah Tugas* | Mengisi fungsi `hitungSkor()` (pakai `round()` dari `<cmath>` & jaga `sisaHari <= 0`), `tentukanStatus()`, dan `tambahTugas()` *(Create)*. | `feat/tambah-tugas` |
| 3 | `[Isi NIM]` - `[Isi Nama Lengkap]` | **Hanmanuk** | **Bagian Orang C**<br>*Rekursif Sort & Lihat* | Mengisi fungsi `swapTugas()` (pakai Pointer), `urutkanPrioritasRekursif()` (*Bubble Sort Rekursif*), dan `lihatPrioritas()` *(Read)*. | `feat/prioritas-rekursif` |
| 4 | `[Isi NIM]` - `[Isi Nama Lengkap]` | **Meph** | **Bagian Orang D**<br>*Edit & Hapus Tugas* | Mengisi fungsi `editTugas()` *(Update via Pointer & hitung ulang skor)* dan `hapusTugas()` *(Delete dengan pergeseran array)*. | `feat/edit-hapus-tugas` |
| 5 | `[Isi NIM]` - `[Isi Nama Lengkap]` | **SeeD** | **Bagian Orang E**<br>*Save & Load File* | Mengisi fungsi `simpanData()` (`ofstream` ke `data_tugas.txt` dengan pemisah tanda pipa/pipe) dan `muatData()` (`ifstream`, `getline`, `stoi`). | `feat/save-load-file` |
| 6 | `[Isi NIM]` - `[Isi Nama Lengkap]` | **BasBot** | **Bagian Orang F**<br>*Ekspor, QA & Docs* | Mengisi fungsi `cetakJadwal()` (ekspor ke `jadwal_prioritas.txt`), membuat `README.md`, dan memimpin uji coba cari *bug* (*QA Testing*) sebelum demo. | `feat/ekspor-jadwal` |

> **Urutan Ketergantungan (Info Penting):**
> Fungsi milik **Eita (Bagian B)** dipakai oleh **Hanmanuk (Bagian C)** dan **Meph (Bagian D)**, sedangkan fungsi **Hanmanuk (Bagian C)** dipakai oleh **BasBot (Bagian F)**. Karena letaknya sudah disusun berurutan dari atas ke bawah di `main.cpp`, kalian tetap bisa ngoding paralel dan melakukan *update* setelah Pull Request teman sebelumnya di-*merge* ke `main`.

---

## 🔄 5. Alur Kerja GitHub (GitHub Flow untuk Pemula)

**Aturan Emas:** **DILARANG *push* langsung ke branch `main`!** Semua perubahan dari anggota wajib lewat **Branch sendiri** lalu **Pull Request (PR)**.

Ikuti 7 langkah sederhana ini dari awal sampai selesai:

### Langkah 1: Terima Undangan & Unduh Repo (Cukup 1x di Awal)
1. Buka email atau notifikasi GitHub, klik **Accept Invitation** sebagai *Collaborator*.
2. Buka terminal / Git Bash di folder laptopmu, lalu *clone* repo:
   ```bash
   git clone https://github.com/USERNAME_KETUA/TaskRadar-CLI.git
   cd TaskRadar-CLI
   ```

### Langkah 2: Pastikan Branch `main` Selalu Paling Baru
Setiap kali mau mulai ngoding, pastikan kamu menarik versi terbaru dari GitHub:
```bash
git checkout main
git pull origin main
```

### Langkah 3: Buat Branch Khusus Tugasmu
Pindah ke jalur kerjamu sendiri sesuai nama branch di tabel di atas (contoh untuk Eita):
```bash
git checkout -b feat/tambah-tugas
```
*(Jika branch sudah pernah dibuat sebelumnya, cukup ketik `git checkout feat/tambah-tugas` tanpa `-b` lagi).*

### Langkah 4: Ngoding & Wajib Tes Compile ke Folder `build/`!
* Buka `main.cpp` dan isi **hanya** bagian di dalam batas komentar wilayah tugasmu (jangan hapus batas komentarnya!).
* Sebelum di-upload, **wajib tes compile dan jalankan program** di laptopmu. Supaya file hasil *compile* (terutama di Linux) rapi dan otomatis terabaikan oleh `.gitignore`, arahkan hasil *compile* ke dalam folder `build/`:
  * **Untuk Linux / Mac / Git Bash:**
    ```bash
    mkdir -p build
    g++ main.cpp -o build/TaskRadar
    ./build/TaskRadar
    ```
  * **Untuk Windows (CMD / PowerShell):**
    ```bash
    mkdir build
    g++ main.cpp -o build/TaskRadar.exe
    .\build\TaskRadar.exe
    ```
  *(Catatan: Folder `build/` memang tidak ada di GitHub karena di-ignore, jadi cukup buat sekali di laptop masing-masing. Jika pakai tombol **Run** di VS Code/Dev-C++, pastikan nama file output-nya tetap ter-ignore seperti `main` atau `TaskRadar`).*

### Langkah 5: Cek Status & Simpan Perubahan (Add & Commit)
Selalu cek `git status` dulu untuk memastikan tidak ada file hasil *compile* yang ikut terselip, lalu simpan dengan **Conventional Commits** (lihat Bagian 6):
```bash
git status
git add main.cpp
git commit -m "feat: implementasi fungsi tambahTugas dan hitungSkor"
```

### Langkah 6: Kirim ke GitHub (Push)
Upload branch kamu ke GitHub:
```bash
git push origin feat/tambah-tugas
```

### Langkah 7: Buat Pull Request (PR)
1. Buka halaman repository di website GitHub.
2. Klik tombol hijau **Compare & pull request** yang muncul.
3. Tulis judul PR yang jelas (misal: `feat: tambah fitur hitungSkor dan tambahTugas`), lalu klik **Create pull request**.
4. Kabari **Gerrawr (Ketua)** di grup agar PR kamu dicek dan di-*merge* ke `main`.
5. Setelah PR di-*merge*, ulangi **Langkah 2** sebelum mengerjakan perbaikan atau tugas berikutnya.

---

## 📝 6. Standar Conventional Commits

Setiap melakukan `git commit`, pesan **wajib** diawali dengan label tipe berikut agar riwayat kerja tim rapi dan jelas:

Format: `<tipe>: <penjelasan singkat dengan kata kerja aktif>`

### Tipe yang Dipakai Tim Kita
* `feat:` — Menambah atau mengisi fitur/fungsi baru.
* `fix:` — Memperbaiki *bug*, error *compile*, atau *merge conflict*.
* `docs:` — Menambah atau mengubah dokumentasi (`README.md` / panduan tim).
* `chore:` — Urusan setup proyek (`.gitignore`, kerangka awal, konfigurasi).
* `refactor:` — Merapikan tampilan/struktur kode tanpa mengubah fungsi utamanya.

### Contoh Commit yang BENAR vs SALAH
* ❌ **Salah:** `"update"`, `"benerin dikit"`, `"tugas selesai"`, `"asdfgh"`
* ✅ **Benar (sesuai tugas masing-masing):**
  * **Gerrawr:** `chore: setup gitignore dan kerangka main.cpp`
  * **Gerrawr:** `fix: perbarui gitignore untuk folder build dan hapus binary Linux`
  * **Eita:** `feat: tambah fungsi hitungSkor, tentukanStatus, dan tambahTugas`
  * **Hanmanuk:** `feat: implementasi swapTugas dan urutkanPrioritasRekursif`
  * **Meph:** `feat: tambah fitur editTugas via pointer dan hapusTugas`
  * **SeeD:** `feat: implementasi simpanData dan muatData ke file database`
  * **BasBot:** `feat: tambah fitur cetakJadwal ke file jadwal_prioritas`
  * **BasBot:** `docs: lengkapi panduan penggunaan di README`
  * **Siapa saja (jika ada perbaikan):** `fix: cegah pembagian dengan nol saat sisaHari bernilai 0`

---

## ✅ 7. Checklist Wajib Sebelum Membuat Pull Request

Sebelum menekan tombol *Create Pull Request* di GitHub, pastikan 5 hal ini sudah aman:
- [ ] Kode sudah berhasil di-*compile* dan dijalankan tanpa error di laptop sendiri.
- [ ] Hanya mengedit kode di dalam bagian tugas sendiri (tidak menyentuh bagian teman).
- [ ] Tidak memakai library terlarang (`<vector>`, `<algorithm>`, `<iomanip>`, `<sstream>`, `<limits>`, `<cstdlib>`).
- [ ] Pesan `git commit` sudah memakai standar **Conventional Commits**.
- [ ] Sudah cek `git status` — folder `build/`, file *binary* (`main`, `TaskRadar`, `*.exe`, `*.out`), serta `data_tugas.txt` tidak ikut masuk ke dalam *commit*.

---

## 🤝 8. Persiapan Demo (Wajib Untuk Semua!)
Setelah semua fitur tergabung di `main`, seluruh anggota wajib meluangkan waktu **15 menit bersama** untuk membaca `main.cpp` dari atas ke bawah dan saling menjelaskan bagian kode temannya. Tujuannya agar saat presentasi nanti, **semua 6 anggota memahami cara kerja sistem secara utuh** jika ditanya dosen secara acak!