#include <iostream>
#include <string>
#include <cmath>
#include <ctime>
#include <cstring>
#include <cstdint>
#include <fstream>
using namespace std;

/*
    TaskRadar - A simple task management CLI
*/

/*
    Orang A (Muhammad Geral Herpavy - 26051204152):
    KONSTANTA, STRUCT & FUNGSI BANTU
    (Jangan diubah tanpa diskusi tim)
*/

// Maksimal tugas yang bisa disimpan
const int MAX_TUGAS = 100;

// Struktur data untuk menyimpan informasi tugas
struct Tugas {
    string nama;
    string matkul;
    int32_t sisaHari;
    int32_t tingkatSulit;
    int32_t skorUrgensi;
    string tanggalCatat;
};

// Fungsi untuk mengvalidasi input integer dari pengguna
int32_t inputAngka() {
    int32_t angka;
    while (!(cin >> angka)) {
        cin.clear();
        while (cin.get( ) != '\n');
        cout << "Input tidak valid. Silakan masukkan angka:";
    }
    while (cin.get() != '\n');
    return angka;
}

// Fungsi untuk mengambil tanggal saat ini dalam format "YYYY-MM-DD"
string ambilTanggalSekarang() {
    time_t now = time(0);
    tm* waktuLokal = localtime(&now);
    char buf[25];
    strftime(buf, sizeof(buf), "%d/%m/%Y", waktuLokal);
    return string(buf);
}

// batas bawah orang A


/*
    Orang B (Nama Lengkap - NIM):
    PERHITUNGAN SKOR, STATUS TUGAS, & FITUR TAMBAH TUGAS
*/

// Fungsi untuk menghitung skor urgensi berdasarkan sisa hari dan tingkat kesulitan
int32_t hitungSkor(int32_t sisaHari, int32_t tingkatSulit) {
    // TODO (Orang B):
    // Hitung skor urgensi pakai round() dari <cmath>
    // Jika sisaHari <= 0 (Hari H), pakai pembagi 0.5 atau 1 agar tidak error bagi nol!
    // Contoh rumus: round((tingkatSulit * 10.0) / (sisaHari <= 0 ? 0.5 : sisaHari))
    return 0;
}

// Fungsi untuk menentukan status tugas berdasarkan skor urgensi
string tentukanStatus(int32_t skor) {
    // TODO (Orang B):
    // Jika skor >= 30 return "[DARURAT - KERJAKAN HARI INI!]"
    // Jika skor >= 15 return "[PENTING - CICIL SEKARANG]"
    // Selainnya       return "[SANTAI - MASIH AMAN]"
    return "[BELUM DIATUR]";
}

// Fungsi untuk menambahkan tugas baru ke daftar
void tambahTugas(Tugas* daftar, int* jmlTugas) {
    // TODO (Orang B - Create):
    // 1. Cek jika *jmlTugas >= MAX_TUGAS, tampilkan pesan penuh & return
    // 2. Input nama tugas & mata kuliah pakai getline(cin, ...)
    // 3. Input sisaHari (validasi tidak boleh < 0) & tingkatSulit (validasi harus 1 - 10)
    // 4. Isi skorUrgensi = hitungSkor(...) dan tanggalCatat = ambilTanggalSekarang()
    // 5. Tambah *jmlTugas dengan 1, lalu tampilkan pesan sukses + skor & statusnya
    cout << "[Info] Fitur Tambah Tugas (Kavling Orang B) belum diisi." << endl;
}

// batas bawah orang B


/*
    Orang C (Nama Lengkap - NIM):
   REKURSIF SORTING & LIHAT TUGAS BERDASARKAN PRIORITAS
*/

// Fungsi untuk menukar dua tugas menggunakan pointer
void swapTugas(Tugas* a, Tugas* b) {
    // TODO (Orang C - Pointer):
    // Tukar isi *a dan *b menggunakan variabel sementara Tugas temp
}

// Fungsi untuk mengurutkan daftar tugas berdasarkan skor urgensi secara rekursif (Bubble Sort)
void urutkanPrioritasRekursif(Tugas* daftar, int n) {
    // TODO (Orang C - Rekursif):
    // Implementasi Bubble Sort Rekursif (urutkan skorUrgensi terbesar -> terkecil)
    // Base case: if (n <= 1) return;
    // Loop i dari 0 sampai n - 2: jika daftar[i].skorUrgensi < daftar[i + 1].skorUrgensi, panggil swapTugas(&daftar[i], &daftar[i + 1])
    // Recursive call: urutkanPrioritasRekursif(daftar, n - 1);
}

// Fungsi untuk menampilkan daftar tugas yang sudah diurutkan berdasarkan prioritas
void lihatTugasPrioritas(Tugas* daftar, int jmlTugas) {
    // TODO (Orang C - Read):
    // 1. Cek jika jmlTugas == 0, tampilkan pesan masih kosong & return
    // 2. Panggil urutkanPrioritasRekursif(daftar, jmlTugas)
    // 3. Tampilkan daftar tugas berurutan lengkap dengan skor dan tentukanStatus(daftar[i].skorUrgensi)
    // 4. Tampilkan rekomendasi utama: tugas urutan ke-1 (daftar[0].nama)
    cout << "[Info] Fitur Lihat Tugas Berdasarkan Prioritas (Kavling Orang C) belum diisi." << endl;
}

// batas bawah orang C


/*
    Orang D (Nama Lengkap - NIM):
    EDIT TUGAS & HAPUS TUGAS (UPDATE & DELETE)
*/

// Fungsi untuk mengedit tugas yang sudah ada
void editTugas(Tugas* daftar, int jmlTugas) {
    // TODO (Orang D - Update + Pointer):
    // 1. Cek jika jmlTugas == 0, tampilkan pesan kosong & return
    // 2. Tampilkan daftar singkat tugas (nomor 1..jmlTugas) & minta user pilih nomor
    // 3. Validasi nomor (1..jmlTugas), lalu buat pointer: Tugas* t = &daftar[nomor - 1];
    // 4. Minta input sisaHari baru (>= 0) & tingkatSulit baru (1..10)
    // 5. Update t->sisaHari, t->tingkatSulit, dan hitung ulang t->skorUrgensi = hitungSkor(...)
    cout << "[Info] Fitur Edit Tugas (Kavling Orang D) belum diisi." << endl;
}

// Fungsi untuk menghapus tugas yang sudah selesai
void hapusTugas(Tugas* daftar, int* jmlTugas) {
    // TODO (Orang D - Delete):
    // 1. Cek jika *jmlTugas == 0, tampilkan pesan kosong & return
    // 2. Tampilkan daftar singkat tugas & minta user pilih nomor tugas yang selesai
    // 3. Validasi nomor & minta konfirmasi (y/n)
    // 4. Jika 'y', geser elemen array ke kiri mulai dari idx hingga *jmlTugas - 2, lalu (*jmlTugas)--
    cout << "[Info] Fitur Hapus Tugas (Kavling Orang D) belum diisi." << endl;
}

// batas bawah orang D


/*
    Orang E (Nama Lengkap - NIM):
    SIMPAN DATA KE FILE & BACA DATA DARI FILE (<fstream>)
*/

// Fungsi untuk menyimpan daftar tugas ke file "data_tugas.txt"
void simpanData(Tugas* daftar, int jmlTugas) {
    // TODO (Orang E - Save):
    // 1. Buka file "data_tugas.txt" pakai ofstream
    // 2. Baris pertama: tulis jmlTugas lalu endl
    // 3. Loop 0..jmlTugas-1: tulis dengan pemisah '|' ->
    //    nama|matkul|sisaHari|tingkatSulit|skorUrgensi|tanggalCatat
    cout << "[Info] Fitur Simpan Data (Kavling Orang E) belum diisi." << endl;
}

// Fungsi untuk memuat daftar tugas dari file "data_tugas.txt"
void muatData(Tugas* daftar, int* jmlTugas) {
    // TODO (Orang E - Load):
    // 1. Buka file "data_tugas.txt" pakai ifstream (jika gagal/belum ada, langsung return)
    // 2. Baca baris pertama untuk jumlah data (pakai getline & stoi), pastikan <= MAX_TUGAS
    // 3. Loop sebanyak jumlah data: baca tiap kolom pakai getline(file, temp, '|') dan stoi(),
    //    kecuali kolom terakhir (tanggalCatat) pakai getline(file, daftar[i].tanggalCatat) tanpa '|'
}

// batas bawah orang E


/*
    Orang F (Nama Lengkap - NIM):
    EKSPOR JADWAL KE FILE (.txt)
*/

// Fungsi untuk mencetak jadwal tugas ke file "jadwal_prioritas.txt"
void cetakJadwal(Tugas* daftar, int jmlTugas) {
    // TODO (Orang F - Export):
    // 1. Cek jika jmlTugas == 0, tampilkan pesan kosong & return
    // 2. Panggil urutkanPrioritasRekursif(daftar, jmlTugas) agar isi file rapi terurut
    // 3. Buka "jadwal_prioritas.txt" pakai ofstream
    // 4. Tulis judul & tanggal cetak pakai ambilTanggalSekarang()
    // 5. Loop daftar tugas, tulis ke file lengkap dengan tentukanStatus(daftar[i].skorUrgensi)
    // 6. Tutup file & beritahu user file berhasil dibuat!
    cout << "[Info] Fitur Cetak Jadwal (Kavling Orang F) belum diisi." << endl;
}

// batas bawah orang F


/* 
    Orang A (Muhammad Geral Herpavy - 26051204152):
    MENU UTAMA & PROGRAM UTAMA
*/

int main() {
    Tugas daftarTugas[MAX_TUGAS];
    int jmlTugas = 0;
    int pilihan;

    muatData(daftarTugas, &jmlTugas);

    do {
        cout << "\n=== TaskRadar - A Simple Task Management CLI ===" << "\n";
        cout << "1. Tambah Tugas Baru" << "\n";
        cout << "2. Lihat Tugas Berdasarkan Prioritas" << "\n";
        cout << "3. Edit Tugas" << "\n";
        cout << "4. Tandai Tugas Selesai (Hapus)" << "\n";
        cout << "5. Cetak Jadwal Prioritas ke File (jadwal_prioritas.txt)" << "\n";
        cout << "0. Simpan Data & Keluar" << "\n";
        cout << "Pilih opsi: ";
        cin >> pilihan;
        pilihan = inputAngka(); 

        switch (pilihan) {
            case 1:
                tambahTugas(daftarTugas, &jmlTugas);
                break;
             case 2:
                lihatTugasPrioritas(daftarTugas, jmlTugas);
                break;
            case 3:
                editTugas(daftarTugas, jmlTugas);
                break;
            case 4:
                hapusTugas(daftarTugas, &jmlTugas);
                break;
            case 5:
                cetakJadwal(daftarTugas, jmlTugas);
                break;
            case 0:
                simpanData(daftarTugas, jmlTugas);
                cout << "Data tersimpan. Keluar dari program." << endl;
                break;
            default:
                cout << "Opsi tidak valid. Silakan pilih lagi." << endl;
        }
    } while (pilihan != 0);

    return 0;
}