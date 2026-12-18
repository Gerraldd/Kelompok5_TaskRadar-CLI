#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <ctime>
using namespace std;

/*
    TaskRadar
    Aplikasi CLI pengelola prioritas tugas kuliah
    Proyek UAS Pemrograman Dasar
*/

// ============================================================
// BAGIAN 1 - Konstanta, struct, dan fungsi bantu
// Penyusun: Muhammad Geral Herpavy (26051204152)
// ============================================================

const int MAKS_TUGAS = 100;

struct Tugas {
        string nama;
        string matkul;
        int sisaHari;
        int tingkatSulit;
        int skorUrgensi;
        string tanggalCatat;
};

// Fungsi untuk membaca bilangan bulat dari pengguna sampai inputnya valid
int inputAngka() {
        int angka;
        while (!(cin >> angka)) {
                cin.clear();
                while (cin.get() != '\n')
                        ;
                cout << "[!] Input harus berupa angka. Coba lagi: ";
        }
        while (cin.get() != '\n');
        return angka;
}

// Fungsi untuk mengambil tanggal hari ini dengan format DD/MM/YYYY
string ambilTanggalSekarang() {
        time_t sekarang = time(0);
        tm *waktuLokal = localtime(&sekarang);
        char buf[25];
        strftime(buf, sizeof(buf), "%d/%m/%Y", waktuLokal);
        return string(buf);
}

// ============================================================
// BAGIAN 2 - Skor, status, tambah tugas
// Penyusun: Marson Arya Bagas Prasetyo (26051204126)
// ============================================================

// Fungsi untuk menghitung skor urgensi: (tingkat sulit x 10) / sisa hari
int hitungSkor(int sisaHari, int tingkatSulit) {
        double pembagi = sisaHari;

        // Deadline hari ini memakai pembagi 0.5 agar tidak terjadi pembagian dengan nol
        if (sisaHari <= 0) {
                pembagi = 0.5;
        }

        double skor = (tingkatSulit * 10.0) / pembagi;
        return (int)round(skor);
}

// Fungsi untuk menentukan status tugas dari skor urgensi
string tentukanStatus(int skor) {
        if (skor >= 30) {
                return "DARURAT";
        } else if (skor >= 15) {
                return "PENTING";
        } else {
                return "SANTAI";
        }
}

// Fungsi untuk menambahkan satu tugas baru ke dalam array daftar
void tambahTugas(Tugas *daftar, int *jumlahTugas) {
        cout << "\n--- TAMBAH TUGAS BARU ---" << endl;

        if (*jumlahTugas >= MAKS_TUGAS) {
                cout << "[!] Daftar tugas sudah penuh, tidak bisa menambah lagi." << endl;
                return;
        }

        Tugas tugasBaru;

        cout << "Nama Tugas           : ";
        getline(cin, tugasBaru.nama);
        while (tugasBaru.nama.empty() || tugasBaru.nama.find('|') != string::npos) {
                if (tugasBaru.nama.empty()) {
                        cout << "[!] Nama tugas tidak boleh kosong. Coba lagi: ";
                } else {
                        cout << "[!] Nama tugas tidak boleh mengandung karakter '|'. Coba lagi: ";
                }
                getline(cin, tugasBaru.nama);
        }

        cout << "Mata Kuliah          : ";
        getline(cin, tugasBaru.matkul);
        while (tugasBaru.matkul.find('|') != string::npos) {
                cout << "[!] Mata kuliah tidak boleh mengandung karakter '|'. Coba lagi: ";
                getline(cin, tugasBaru.matkul);
        }

        cout << "Sisa Hari Deadline   : ";
        tugasBaru.sisaHari = inputAngka();
        while (tugasBaru.sisaHari < 0) {
                cout << "[!] Sisa hari tidak boleh negatif. Coba lagi: ";
                tugasBaru.sisaHari = inputAngka();
        }

        cout << "Tingkat Sulit (1-10) : ";
        tugasBaru.tingkatSulit = inputAngka();
        while (tugasBaru.tingkatSulit < 1 || tugasBaru.tingkatSulit > 10) {
                cout << "[!] Tingkat sulit harus 1 sampai 10. Coba lagi: ";
                tugasBaru.tingkatSulit = inputAngka();
        }

        tugasBaru.skorUrgensi = hitungSkor(tugasBaru.sisaHari, tugasBaru.tingkatSulit);
        tugasBaru.tanggalCatat = ambilTanggalSekarang();

        daftar[*jumlahTugas] = tugasBaru;
        (*jumlahTugas)++;

        cout << "\n[OK] Tugas \"" << tugasBaru.nama << "\" berhasil ditambahkan." << endl;
        cout << "     Skor Urgensi : " << tugasBaru.skorUrgensi << endl;
        cout << "     Status       : " << tentukanStatus(tugasBaru.skorUrgensi) << endl;
        cout << "     Dicatat pada : " << tugasBaru.tanggalCatat << endl;
}

// ============================================================
// BAGIAN 3 - Pengurutan rekursif, tabel, lihat tugas
// Penyusun: Achmad Rehan Wijaya Putra (26051204016)
// ============================================================

// Fungsi untuk merapikan teks agar pas lebar kolom (dipotong ".." kalau panjang, ditambah spasi kalau kurang)
string kolom(string teks, int lebar) {
        if ((int)teks.length() > lebar) {
                teks = teks.substr(0, lebar - 2) + "..";
        }
        while ((int)teks.length() < lebar) {
                teks += ' ';
        }
        return teks;
}

const int LEBAR_TABEL = 86;

// Fungsi untuk membuat baris judul kolom tabel
string judulTabel() {
        return kolom("No", 3) + " | " + 
                kolom("Tugas", 22) + " | " + 
                kolom("Mata Kuliah", 18) + " | " + 
                kolom("Deadline", 9) + " | " + 
                kolom("Sulit", 5) + " | " + 
                kolom("Skor", 4) + " | " + "Status";
}

// Fungsi untuk membuat satu baris data tugas pada tabel
string barisTabel(int nomor, Tugas *t) {
        string deadline = to_string(t->sisaHari) + " hari";
        string sulit = to_string(t->tingkatSulit) + "/10";

        return kolom(to_string(nomor), 3) + " | " + 
                kolom(t->nama, 22) + " | " + 
                kolom(t->matkul, 18) + " | " + 
                kolom(deadline, 9) + " | " + 
                kolom(sulit, 5) + " | " + 
                kolom(to_string(t->skorUrgensi), 4) + " | " + 
                tentukanStatus(t->skorUrgensi);
}

// Fungsi untuk menukar isi dua tugas lewat pointer
void tukarTugas(Tugas *a, Tugas *b) {
        Tugas temp = *a;
        *a = *b;
        *b = temp;
}

// Fungsi untuk mengurutkan tugas dari skor urgensi tertinggi secara rekursif (bubble sort)
void urutkanPrioritasRekursif(Tugas *daftar, int n) {
        // Base Case: 0 atau 1 elemen sudah pasti terurut
        if (n <= 1) {
                return;
        }

        // Satu putaran: skor terkecil bergeser ke posisi paling belakang
        for (int i = 0; i < n - 1; i++) {
                if (daftar[i].skorUrgensi < daftar[i + 1].skorUrgensi) {
                        tukarTugas(&daftar[i], &daftar[i + 1]);
                }
        }

        // Recursive Case: mengurutkan n-1 elemen yang tersisa
        urutkanPrioritasRekursif(daftar, n - 1);
}

// Fungsi untuk menampilkan daftar tugas dari skor urgensi tertinggi
void lihatTugasPrioritas(Tugas *daftar, int jumlahTugas) {
        if (jumlahTugas == 0) {
                cout << "\n[!] Daftar tugas masih kosong." << endl;
                return;
        }

        urutkanPrioritasRekursif(daftar, jumlahTugas);

        cout << "\n--- URUTAN PRIORITAS TUGAS ---" << endl;
        cout << judulTabel() << endl;
        cout << string(LEBAR_TABEL, '-') << endl;

        for (int i = 0; i < jumlahTugas; i++) {
                cout << barisTabel(i + 1, &daftar[i]) << endl;
        }

        cout << string(LEBAR_TABEL, '-') << endl;
        cout << "Saran: kerjakan \"" << daftar[0].nama << "\" lebih dulu." << endl;
}

// ============================================================
// BAGIAN 4 - Perbarui dan hapus tugas
// Penyusun: Matthew Fernandes Hia (26051204150)
// ============================================================

const int LEBAR_DAFTAR = 65;

// Fungsi untuk menampilkan daftar tugas bernomor supaya mudah dipilih
void tampilkanDaftarSingkat(Tugas *daftar, int jumlahTugas) {
        cout << kolom("No", 3) << " | "
             << kolom("Tugas", 22) << " | "
             << kolom("Deadline", 9) << " | "
             << kolom("Sulit", 5) << " | "
             << kolom("Skor", 4) << " | "
             << "Status" << endl;
        cout << string(LEBAR_DAFTAR, '-') << endl;

        for (int i = 0; i < jumlahTugas; i++) {
                string deadline = to_string(daftar[i].sisaHari) + " hari";
                string sulit = to_string(daftar[i].tingkatSulit) + "/10";

                cout << kolom(to_string(i + 1), 3) << " | "
                     << kolom(daftar[i].nama, 22) << " | "
                     << kolom(deadline, 9) << " | "
                     << kolom(sulit, 5) << " | "
                     << kolom(to_string(daftar[i].skorUrgensi), 4) << " | "
                     << tentukanStatus(daftar[i].skorUrgensi) << endl;
        }

        cout << string(LEBAR_DAFTAR, '-') << endl;
}

// Fungsi untuk memperbarui sisa hari dan tingkat kesulitan tugas yang dipilih
void perbaruiTugas(Tugas *daftar, int jumlahTugas) {
        if (jumlahTugas == 0) {
                cout << "\n[!] Daftar tugas kosong, tidak ada yang bisa diperbarui." << endl;
                return;
        }

        cout << "\n--- PERBARUI TUGAS ---" << endl;
        tampilkanDaftarSingkat(daftar, jumlahTugas);

        cout << "Pilih nomor tugas (1-" << jumlahTugas << ") : ";
        int nomor = inputAngka();
        while (nomor < 1 || nomor > jumlahTugas) {
                cout << "[!] Nomor tidak valid. Coba lagi: ";
                nomor = inputAngka();
        }

        // Pointer menunjuk langsung ke tugas terpilih, jadi perubahan masuk ke array
        Tugas *t = &daftar[nomor - 1];

        cout << "Sisa Hari Baru       : ";
        int sisaHariBaru = inputAngka();
        while (sisaHariBaru < 0) {
                cout << "[!] Sisa hari tidak boleh negatif. Coba lagi: ";
                sisaHariBaru = inputAngka();
        }

        cout << "Tingkat Sulit (1-10) : ";
        int tingkatSulitBaru = inputAngka();
        while (tingkatSulitBaru < 1 || tingkatSulitBaru > 10) {
                cout << "[!] Tingkat sulit harus 1 sampai 10. Coba lagi: ";
                tingkatSulitBaru = inputAngka();
        }

        t->sisaHari = sisaHariBaru;
        t->tingkatSulit = tingkatSulitBaru;
        t->skorUrgensi = hitungSkor(t->sisaHari, t->tingkatSulit);

        cout << "\n[OK] Tugas \"" << t->nama << "\" berhasil diperbarui." << endl;
        cout << "     Skor Urgensi : " << t->skorUrgensi << endl;
        cout << "     Status       : " << tentukanStatus(t->skorUrgensi) << endl;
}

// Fungsi untuk menghapus tugas yang sudah selesai dari array
void hapusTugas(Tugas *daftar, int *jumlahTugas) {
        if (*jumlahTugas == 0) {
                cout << "\n[!] Daftar tugas kosong, tidak ada yang bisa dihapus." << endl;
                return;
        }

        cout << "\n--- HAPUS TUGAS ---" << endl;
        tampilkanDaftarSingkat(daftar, *jumlahTugas);

        cout << "Pilih nomor tugas yang selesai (1-" << *jumlahTugas << ") : ";
        int nomor = inputAngka();
        while (nomor < 1 || nomor > *jumlahTugas) {
                cout << "[!] Nomor tidak valid. Coba lagi: ";
                nomor = inputAngka();
        }

        int indeks = nomor - 1;
        string konfirmasi;
        cout << "Hapus tugas \"" << daftar[indeks].nama << "\"? (y/n): ";
        getline(cin, konfirmasi);
        while (konfirmasi != "y" && konfirmasi != "Y" && konfirmasi != "n" && konfirmasi != "N") {
                cout << "[!] Ketik y atau n: ";
                getline(cin, konfirmasi);
        }

        if (konfirmasi == "y" || konfirmasi == "Y") {
                string namaDihapus = daftar[indeks].nama;

                // Menggeser elemen setelah tugas terhapus ke kiri, lalu mengurangi jumlah tugas
                for (int i = indeks; i < *jumlahTugas - 1; i++) {
                        daftar[i] = daftar[i + 1];
                }
                (*jumlahTugas)--;
                cout << "[OK] Tugas \"" << namaDihapus << "\" berhasil dihapus." << endl;
        } else {
                cout << "[Info] Penghapusan tugas dibatalkan." << endl;
        }
}

// ============================================================
// BAGIAN 5 - Simpan dan muat data
// Penyusun: Paksi Dimas Priambodo (26051204032)
// ============================================================

// Fungsi untuk menyimpan seluruh tugas ke file data_tugas.txt
void simpanData(Tugas *daftar, int jumlahTugas) {
        ofstream file("data_tugas.txt");
        if (!file.is_open()) {
                cout << "[!] Gagal membuka data_tugas.txt untuk disimpan." << endl;
                return;
        }

        if (jumlahTugas > MAKS_TUGAS) {
                jumlahTugas = MAKS_TUGAS;
        }

        // Baris pertama berisi jumlah tugas
        file << jumlahTugas << endl;

        // Format tiap baris: nama|matkul|sisaHari|tingkatSulit|skorUrgensi|tanggalCatat
        for (int i = 0; i < jumlahTugas; i++) {
                file << daftar[i].nama << "|"
                     << daftar[i].matkul << "|"
                     << daftar[i].sisaHari << "|"
                     << daftar[i].tingkatSulit << "|"
                     << daftar[i].skorUrgensi << "|"
                     << daftar[i].tanggalCatat << endl;
        }

        file.close();
        cout << "[OK] Data berhasil disimpan ke data_tugas.txt." << endl;
}

// Fungsi untuk memuat daftar tugas dari file data_tugas.txt
void muatData(Tugas *daftar, int *jumlahTugas) {
        ifstream file("data_tugas.txt");
        if (!file.is_open()) {
                return;
        }

        string baris;
        getline(file, baris);
        if (baris.empty()) {
                file.close();
                return;
        }

        *jumlahTugas = stoi(baris);
        if (*jumlahTugas > MAKS_TUGAS) {
                *jumlahTugas = MAKS_TUGAS;
        }

        for (int i = 0; i < *jumlahTugas; i++) {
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

        if (*jumlahTugas > 0) {
                cout << "[OK] " << *jumlahTugas << " tugas berhasil dimuat dari data_tugas.txt." << endl;
        }
}

// ============================================================
// BAGIAN 6 - Cetak jadwal ke file teks
// Penyusun: Bastio Septoaji (26051204124)
// ============================================================

// Fungsi untuk mencetak jadwal prioritas ke file jadwal_prioritas.txt
void cetakJadwal(Tugas *daftar, int jumlahTugas) {
        cout << "\n--- SIMPAN JADWAL PRIORITAS ---" << endl;

        if (jumlahTugas == 0) {
                cout << "[!] Daftar tugas kosong, tidak ada jadwal yang bisa dicetak." << endl;
                return;
        }

        // Diurutkan dulu agar isi file sama dengan tampilan di layar
        urutkanPrioritasRekursif(daftar, jumlahTugas);

        ofstream file("jadwal_prioritas.txt");
        if (!file.is_open()) {
                cout << "[!] Gagal mencetak jadwal_prioritas.txt." << endl;
                return;
        }

        file << "=== JADWAL PRIORITAS TUGAS (dibuat " << ambilTanggalSekarang() << ") ===" << endl;
        file << endl;
        file << judulTabel() << endl;
        file << string(LEBAR_TABEL, '-') << endl;

        for (int i = 0; i < jumlahTugas; i++) {
                file << barisTabel(i + 1, &daftar[i]) << endl;
        }

        file << string(LEBAR_TABEL, '-') << endl;
        file << "Saran: kerjakan \"" << daftar[0].nama << "\" lebih dulu." << endl;

        file.close();
        cout << "[OK] Jadwal berhasil dicetak ke jadwal_prioritas.txt." << endl;
}

// ============================================================
// BAGIAN 7 - Menu utama dan main
// Penyusun: Muhammad Geral Herpavy (26051204152)
// ============================================================

// Fungsi untuk menampilkan menu utama
void tampilkanMenu() {
        cout << "\n========================================" << endl;
        cout << "               TaskRadar" << endl;
        cout << "   Pengelola Prioritas Tugas Mahasiswa" << endl;
        cout << "========================================" << endl;
        cout << " 1. Tambah Tugas" << endl;
        cout << " 2. Lihat Tugas (Urut Prioritas)" << endl;
        cout << " 3. Perbarui Tugas" << endl;
        cout << " 4. Hapus Tugas (Tandai Selesai)" << endl;
        cout << " 5. Cetak Jadwal ke File Teks" << endl;
        cout << " 0. Simpan Data & Keluar" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Pilih menu [0-5] : ";
}

// Fungsi utama untuk menjalankan alur program
int main() {
        Tugas daftarTugas[MAKS_TUGAS];
        int jumlahTugas = 0;
        int pilihan;

        muatData(daftarTugas, &jumlahTugas);

        do {
                tampilkanMenu();
                pilihan = inputAngka();

                switch (pilihan) {
                        case 1:
                                tambahTugas(daftarTugas, &jumlahTugas);
                                break;
                        case 2:
                                lihatTugasPrioritas(daftarTugas, jumlahTugas);
                                break;
                        case 3:
                                perbaruiTugas(daftarTugas, jumlahTugas);
                                break;
                        case 4:
                                hapusTugas(daftarTugas, &jumlahTugas);
                                break;
                        case 5:
                                cetakJadwal(daftarTugas, jumlahTugas);
                                break;
                        case 0:
                                simpanData(daftarTugas, jumlahTugas);
                                cout << "Terima kasih sudah memakai TaskRadar, semangat mengerjakan tugasnya." << endl;
                                break;
                        default:
                                cout << "[!] Menu tidak valid, pilih angka 0 sampai 5." << endl;
                }
        } while (pilihan != 0);

        return 0;
}
