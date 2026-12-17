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
    Orang A (Gerrawr):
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
        cout << "Input tidak valid. Silakan masukkan angka: ";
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
    Orang B (Marson Arya Bagas Prasetyo - 26051204126):
    PERHITUNGAN SKOR, STATUS TUGAS, & FITUR TAMBAH TUGAS
*/

// Fungsi untuk menghitung skor urgensi berdasarkan sisa hari dan tingkat kesulitan
int32_t hitungSkor(int32_t sisaHari, int32_t tingkatSulit) {
    double pembagi = sisaHari;

    // Kalau deadline-nya hari ini atau sudah lewat, pakai 0.5 biar ga bagi nol
    if (sisaHari <= 0) {
        pembagi = 0.5;
    }

    double skor = (tingkatSulit * 10.0) / pembagi;
    return round(skor);
}

// Fungsi untuk menentukan status tugas berdasarkan skor urgensi
string tentukanStatus(int32_t skor) {
    if (skor >= 30) {
        return "[DARURAT - KERJAKAN HARI INI!]";
    } else if (skor >= 15) {
        return "[PENTING - CICIL SEKARANG]";
    } else {
        return "[SANTAI - MASIH AMAN]";
    }
}

// Fungsi untuk menambahkan tugas baru ke daftar
void tambahTugas(Tugas* daftar, int* jmlTugas) {
    cout << "\n--- TAMBAH TUGAS BARU ---" << endl;

    if (*jmlTugas >= MAX_TUGAS) {
        cout << "[!] Daftar tugas sudah penuh, tidak bisa menambah lagi." << endl;
        return;
    }

    Tugas tugasBaru;

    cout << "Nama Tugas           : ";
    getline(cin, tugasBaru.nama);

    cout << "Mata Kuliah          : ";
    getline(cin, tugasBaru.matkul);

    cout << "Sisa Hari Deadline   : ";
    tugasBaru.sisaHari = inputAngka();
    while (tugasBaru.sisaHari < 0) {
        cout << "Sisa hari tidak boleh minus. Masukkan lagi: ";
        tugasBaru.sisaHari = inputAngka();
    }

    cout << "Tingkat Sulit (1-10) : ";
    tugasBaru.tingkatSulit = inputAngka();
    while (tugasBaru.tingkatSulit < 1 || tugasBaru.tingkatSulit > 10) {
        cout << "Tingkat sulit harus 1 sampai 10. Masukkan lagi: ";
        tugasBaru.tingkatSulit = inputAngka();
    }

    tugasBaru.skorUrgensi = hitungSkor(tugasBaru.sisaHari, tugasBaru.tingkatSulit);
    tugasBaru.tanggalCatat = ambilTanggalSekarang();

    daftar[*jmlTugas] = tugasBaru;
    *jmlTugas = *jmlTugas + 1;

    cout << "\n[OK] Tugas berhasil ditambahkan!" << endl;
    cout << "     Skor Urgensi : " << tugasBaru.skorUrgensi << endl;
    cout << "     Status       : " << tentukanStatus(tugasBaru.skorUrgensi) << endl;
    cout << "     Dicatat pada : " << tugasBaru.tanggalCatat << endl;
}

// batas bawah orang B


/*
    Orang C (Achmad Rehan Wijaya Putra - 26051204016):
   REKURSIF SORTING & LIHAT TUGAS BERDASARKAN PRIORITAS
*/

// Fungsi bantu: menambahkan spasi di belakang teks sampai sepanjang "lebar"
string kolom(string teks, int lebar) {
    while ((int)teks.length() < lebar) {
        teks += ' ';
    }
    return teks;
}

// Fungsi untuk menukar dua tugas menggunakan pointer
void swapTugas(Tugas* a, Tugas* b) {
    Tugas temp = *a;
    *a = *b;
    *b = temp;
}

// Fungsi untuk mengurutkan daftar tugas berdasarkan skor urgensi secara rekursif (Bubble Sort)
void urutkanPrioritasRekursif(Tugas* daftar, int n) {
    // Base case: array dengan 0 atau 1 elemen sudah terurut
    if (n <= 1) return;

    // Satu putaran bubble sort: skor terkecil "tenggelam" ke posisi paling akhir
    for (int i = 0; i < n - 1; i++) {
        if (daftar[i].skorUrgensi < daftar[i + 1].skorUrgensi) {
            swapTugas(&daftar[i], &daftar[i + 1]);
        }
    }

    // Recursive call: urutkan sisa elemen (tanpa elemen terakhir)
    urutkanPrioritasRekursif(daftar, n - 1);
}

// Fungsi untuk menampilkan daftar tugas yang sudah diurutkan berdasarkan prioritas
void lihatTugasPrioritas(Tugas* daftar, int jmlTugas) {
    // 1. Cek jika daftar kosong
    if (jmlTugas == 0) {
        cout << "\n[!] Daftar tugas masih kosong." << endl;
        return;
    }

    // 2. Urutkan berdasarkan skor urgensi (terbesar -> terkecil)
    urutkanPrioritasRekursif(daftar, jmlTugas);

    // 3. Tampilkan tabel
    cout << "\n--- URUTAN PRIORITAS TUGAS (TERDARURAT -> SANTAI) ---" << endl;

    cout << kolom("No", 2)       << " | "
         << kolom("Tugas", 21)   << " | "
         << kolom("Matkul", 17)  << " | "
         << kolom("Deadline", 8) << " | "
         << kolom("Sulit", 5)    << " | "
         << kolom("Skor", 4)     << " | "
         << "Status" << endl;

    cout << string(105, '-') << endl;

    for (int i = 0; i < jmlTugas; i++) {
        string deadline = to_string(daftar[i].sisaHari) + " hari";
        string sulit    = to_string(daftar[i].tingkatSulit) + "/10";

        cout << kolom(to_string(i + 1), 2)                 << " | "
             << kolom(daftar[i].nama, 21)                  << " | "
             << kolom(daftar[i].matkul, 17)                << " | "
             << kolom(deadline, 8)                         << " | "
             << kolom(sulit, 5)                            << " | "
             << kolom(to_string(daftar[i].skorUrgensi), 4) << " | "
             << tentukanStatus(daftar[i].skorUrgensi) << endl;
    }

    cout << string(105, '-') << endl;

    // 4. Rekomendasi utama: tugas urutan pertama
    cout << "Rekomendasi TaskRadar: Segera selesaikan \"" << daftar[0].nama
         << "\" terlebih dahulu!" << endl;
}

// batas bawah orang C


/*
    Orang D (Matthew Fernandes Hia - 26051204150):
    EDIT TUGAS & HAPUS TUGAS (UPDATE & DELETE)
*/

// Fungsi untuk mengedit tugas yang sudah ada
void editTugas(Tugas* daftar, int jmlTugas) {
    // 1. Cek jika jmlTugas == 0, tampilkan pesan kosong & return 
    if (jmlTugas == 0) {
        cout << "[!] Daftar tugas kosong, tidak ada yang bisa diedit." << "\n";
        return;
    }
    // 2. Tampilkan daftar singkat tugas (nomor 1..jmlTugas) & minta user pilih nomor
    cout << "\n--- EDIT TUGAS ---" << "\n";
    for (int i = 0; i < jmlTugas; i++) {
        cout << (i + 1) << ". " << daftar[i].nama
        << " (Deadline: " << daftar[i].sisaHari << " hari | Sulit: " << daftar[i].tingkatSulit << "/10 | Skor: " 
        << daftar[i].skorUrgensi << ")" << "\n";
    }
    int nomor; 
    cout << "Pilih nomor tugas yang ingin diedit (1-" << jmlTugas << "): ";
    nomor = inputAngka();

    // 3. Validasi nomor (1..jmlTugas), lalu buat pointer: Tugas* t = &daftar[nomor - 1];
    while (nomor < 1 || nomor > jmlTugas) {
        cout << "Nomor tidak valid. Masukkan lagi (1-" << jmlTugas << "): ";
        nomor = inputAngka();
    }

    Tugas* t = &daftar[nomor - 1];

    // 4. Minta input sisaHari baru (>= 0) & tingkatSulit baru (1..10)
    int sisaHariBaru;
    int tingkatSulitBaru;

    do {
        cout << "Masukkan sisa hari deadline baru: ";
        sisaHariBaru = inputAngka();
    } while (sisaHariBaru < 0);

    do {
        cout << "Masukkan tingkat kesulitan baru: ";
        tingkatSulitBaru = inputAngka();
    } while (tingkatSulitBaru < 1 || tingkatSulitBaru > 10);

    // 5. Update t->sisaHari, t->tingkatSulit, dan hitung ulang t->skorUrgensi = hitungSkor(...)
    t->sisaHari = sisaHariBaru;
    t->tingkatSulit = tingkatSulitBaru;
    t->skorUrgensi = hitungSkor(t->sisaHari, t->tingkatSulit);

    cout << "[Info] Tugas " << t->nama << " berhasil diedit" << "\n";
}

// Fungsi untuk menghapus tugas yang sudah selesai
void hapusTugas(Tugas* daftar, int* jmlTugas) {
    // TODO (Orang D - Delete):

    // 1. Cek jika *jmlTugas == 0, tampilkan pesan kosong & return
    if (*jmlTugas == 0) {
        cout << "\n[!] Daftar tugas kosong, tidak ada yang bisa dihapus." << "\n";
        return;
    }

    // 2. Tampilkan daftar singkat tugas & minta user pilih nomor tugas yang selesai
    cout << "\n--- HAPUS TUGAS ---" << "\n";
    for (int i = 0; i < *jmlTugas; i++) {
        cout << (i + 1) << ". " << daftar[i].nama
        << " (Deadline: " << daftar[i].sisaHari << " hari | Sulit: " << daftar[i].tingkatSulit << "/10 | Skor: " 
        << daftar[i].skorUrgensi << ")" << "\n";
    }
    int nomor; 
    cout << "Pilih nomor tugas yang ingin ditandai selesai (hapus) (1-" << *jmlTugas << "): ";
    nomor = inputAngka();

    // 3. Validasi nomor & minta konfirmasi (y/n)
    while (nomor < 1 || nomor > *jmlTugas) {
        cout << "Nomor tugas yang terpilih tidak ada. Masukkan lagi (1-" << *jmlTugas << "): ";
        nomor = inputAngka(); 
    }

    int index = nomor - 1;
    string konfirmasi;
    cout << "Apakah Anda yakin ingin menghapus tugas [" << daftar[index].nama << "]? (y/n): "; 
    getline(cin, konfirmasi);
    while (konfirmasi != "y" && konfirmasi != "Y" && konfirmasi != "n" && konfirmasi != "N") {
        cout << "Input tidak valid. Masukkan 'y' untuk ya atau 'n' untuk tidak: ";
        getline(cin, konfirmasi);
    }

    // 4. Jika 'y', geser elemen array ke kiri mulai dari idx hingga *jmlTugas - 2, lalu (*jmlTugas)--
    if (konfirmasi == "y" || konfirmasi == "Y") {
        for (int i = index; i < *jmlTugas - 1; i++) {
            daftar[i] = daftar[i + 1];
        } 
        (*jmlTugas)--;
        cout << "[Info] Tugas berhasil dihapus." << "\n";
    } else {
        cout << "[Info] Penghapusan tugas dibatalkan." << "\n";
    } 
}

// batas bawah orang D


/*
    Orang E (Paksi Dimas Priambodo - 26051204032):
    SIMPAN DATA KE FILE & BACA DATA DARI FILE (<fstream>)
*/

// Fungsi untuk menyimpan daftar tugas ke file "data_tugas.txt"
void simpanData(Tugas* daftar, int jmlTugas) {
    // TODO (Orang E - Save):
    // 1. Buka file "data_tugas.txt" pakai ofstream
    ofstream file("data_tugas.txt");

    // 2. Baris pertama: tulis jmlTugas lalu endl
    file << jmlTugas << endl;

    // 3. Loop 0..jmlTugas-1: tulis dengan pemisah '|' ->

    //    nama|matkul|sisaHari|tingkatSulit|skorUrgensi|tanggalCatat
    for (int i = 0; i < jmlTugas; i++) {
        file << daftar[i].nama << "|" 
             << daftar[i].matkul << "|"
             << daftar[i].sisaHari << "|"
             << daftar[i].tingkatSulit << "|"
             << daftar[i].skorUrgensi << "|"
             << daftar[i].tanggalCatat << endl;
    }
    cout << "[Info] Data berhasil disimpan ke file 'data_tugas.txt'." << endl;
    file.close();
}

// Fungsi untuk memuat daftar tugas dari file "data_tugas.txt"
void muatData(Tugas* daftar, int* jmlTugas) {
    // TODO (Orang E - Load):

    // 1. Buka file "data_tugas.txt" pakai ifstream (jika gagal/belum ada, langsung return)
    ifstream file("data_tugas.txt");
    if (!file.is_open()) {
        return;
    }
    
    // 2. Baca baris pertama untuk jumlah data (pakai getline & stoi), pastikan <= MAX_TUGAS
    string baris;
    getline(file, baris);
    *jmlTugas = stoi(baris);

    // 3. Loop sebanyak jumlah data: baca tiap kolom pakai getline(file, temp, '|') dan stoi(),
    for (int i = 0; i < *jmlTugas; i++) {
        getline(file, daftar[i].nama, '|');
        getline(file, daftar[i].matkul, '|');

        string temp;
        getline(file, temp, '|');
        daftar[i].sisaHari = stoi(temp);

        getline(file, temp, '|');
        daftar[i].tingkatSulit = stoi(temp);

        getline(file, temp, '|');
        daftar[i].skorUrgensi = stoi(temp);

        getline(file, daftar[i].tanggalCatat);
    }
    file.close();

    //    kecuali kolom terakhir (tanggalCatat) pakai getline(file, daftar[i].tanggalCatat) tanpa '|'
}

// batas bawah orang E


/*
    Orang F (Bastio Septoaji - 26051204124):
    EKSPOR JADWAL KE FILE (.txt)
*/

// Fungsi untuk mencetak jadwal tugas ke file "jadwal_prioritas.txt"
void cetakJadwal(Tugas* daftar, int jmlTugas) {
    cout << "\n--- CETAK JADWAL PRIORITAS ---" << endl;

    // 1. Cek jika jmlTugas == 0, tampilkan pesan kosong & return
    if (jmlTugas == 0) {
        cout << "[!] Daftar tugas kosong, tidak ada jadwal yang bisa dicetak." << endl;
        return;
    }

    // 2. Panggil urutkanPrioritasRekursif(daftar, jmlTugas) agar isi file rapi terurut
    urutkanPrioritasRekursif(daftar, jmlTugas);

    // 3. Buka "jadwal_prioritas.txt" pakai ofstream
    ofstream file("jadwal_prioritas.txt");
    if (!file.is_open()) {
        cout << "[!] Gagal membuat file \"jadwal_prioritas.txt\"." << endl;
        return;
    }

    // 4. Tulis judul & tanggal cetak pakai ambilTanggalSekarang()
    file << "=== JADWAL PRIORITAS TUGAS (Dicetak: " << ambilTanggalSekarang() << ") ===" << endl;
    file << endl;

    // Header tabel (menggunakan fungsi kolom() milik Orang C)
    file << kolom("No", 2)       << " | "
         << kolom("Tugas", 21)   << " | "
         << kolom("Matkul", 17)  << " | "
         << kolom("Deadline", 8) << " | "
         << kolom("Sulit", 5)    << " | "
         << kolom("Skor", 4)     << " | "
         << "Status" << endl;

    file << string(105, '-') << endl;

    // 5. Loop daftar tugas, tulis ke file dalam format tabel yang sama dengan Orang C
    for (int i = 0; i < jmlTugas; i++) {
        string deadline = to_string(daftar[i].sisaHari) + " hari";
        string sulit    = to_string(daftar[i].tingkatSulit) + "/10";

        file << kolom(to_string(i + 1), 2)                 << " | "
             << kolom(daftar[i].nama, 21)                  << " | "
             << kolom(daftar[i].matkul, 17)                << " | "
             << kolom(deadline, 8)                         << " | "
             << kolom(sulit, 5)                            << " | "
             << kolom(to_string(daftar[i].skorUrgensi), 4) << " | "
             << tentukanStatus(daftar[i].skorUrgensi) << endl;
    }

    file << string(105, '-') << endl;

    // Rekomendasi utama sama seperti lihatTugasPrioritas milik Orang C
    file << "Rekomendasi TaskRadar: Segera selesaikan \"" << daftar[0].nama
         << "\" terlebih dahulu!" << endl;

    // 6. Tutup file & beritahu user file berhasil dibuat!
    file.close();
    cout << "[OK] Jadwal berhasil diekspor ke file \"jadwal_prioritas.txt\"!" << endl;
}
// batas bawah orang F


/* 
    Orang A (Gerrawr):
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