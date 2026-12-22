#ifndef TIM_H
#define TIM_H

#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;

const int MAX_TIM = 16;
const int JML_KOLOM = 6; // [0]=Main, [1]=Menang, [2]=Kalah, [3]=GameWin, [4]=GameLoss, [5]=Poin

// Function (return): Mengubah string menjadi huruf kapital
string keKapital(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        teks[i] = toupper(teks[i]);
    }
    return teks;
}

// Function (return): Validasi panjang tag tim (2-5 karakter) menggunakan length()
bool validasiPanjangTag(const string& tag) {
    return tag.length() >= 2 && tag.length() <= 5;
}

// Function (return): Generate ID Tim otomatis menggunakan substr() dan append()
string buatKodeTim(const string& tag, int urutan) {
    string prefix = "MLBB-";
    string kode = keKapital(tag.substr(0, 3));
    ostringstream ossNomor;
    if (urutan < 10) {
        ossNomor << "0";
    }
    ossNomor << urutan;

    prefix.append(kode);
    prefix.append("-");
    prefix.append(ossNomor.str());
    return prefix;
}

// Function (return): Mencari indeks tim berdasarkan kata kunci nama, tag, atau ID menggunakan find()
int cariIndeksTim(const string idTim[], const string namaTim[], const string tagTim[], int jumlahTim, string kataKunci) {
    string key = keKapital(kataKunci);
    for (int i = 0; i < jumlahTim; i++) {
        if (keKapital(idTim[i]).find(key) != string::npos ||
            keKapital(namaTim[i]).find(key) != string::npos ||
            keKapital(tagTim[i]).find(key) != string::npos) {
            return i;
        }
    }
    return -1;
}

// Procedure (void): Menambahkan tim baru ke Array 1D & inisialisasi baris Array 2D
void tambahTim(string idTim[], string namaTim[], string tagTim[], int klasemen[][JML_KOLOM], int& jumlahTim) {
    if (jumlahTim >= MAX_TIM) {
        cout << "\n[!] Kapasitas tim sudah penuh (maksimal " << MAX_TIM << " tim).\n";
        return;
    }

    string nama, tag;
    cin.ignore();
    cout << "\n--- DAFTAR TIM BARU ---\n";
    cout << "Masukkan Nama Tim        : ";
    getline(cin, nama);
    cout << "Masukkan Tag Tim (2-5 hrf): ";
    getline(cin, tag);

    if (nama.length() == 0 || !validasiPanjangTag(tag)) {
        cout << "[!] Kesalahan: Nama tidak boleh kosong dan tag harus 2-5 karakter.\n";
        return;
    }

    tag = keKapital(tag);

    // Cek apakah nama atau tag sudah dipakai
    for (int i = 0; i < jumlahTim; i++) {
        if (keKapital(namaTim[i]) == keKapital(nama) || keKapital(tagTim[i]) == tag) {
            cout << "[!] Kesalahan: Nama atau Tag tim sudah terdaftar!\n";
            return;
        }
    }

    idTim[jumlahTim] = buatKodeTim(tag, jumlahTim + 1);
    namaTim[jumlahTim] = nama;
    tagTim[jumlahTim] = tag;

    // Inisialisasi statistik Array 2D menjadi 0
    for (int k = 0; k < JML_KOLOM; k++) {
        klasemen[jumlahTim][k] = 0;
    }

    cout << "[+] Tim berhasil didaftarkan!\n";
    cout << "    ID Tim : " << idTim[jumlahTim] << " | [" << tagTim[jumlahTim] << "] " << namaTim[jumlahTim] << "\n";
    jumlahTim++;
}

// Procedure (void): Menampilkan daftar tim yang sudah terdaftar
void tampilDaftarTim(const string idTim[], const string namaTim[], const string tagTim[], int jumlahTim) {
    if (jumlahTim == 0) {
        cout << "\n[!] Belum ada tim yang terdaftar.\n";
        return;
    }
    cout << "\n--- DAFTAR TIM TERDAFTAR ---\n";
    for (int i = 0; i < jumlahTim; i++) {
        cout << i + 1 << ". " << idTim[i] << " | [" << tagTim[i] << "] " << namaTim[i] << "\n";
    }
}

#endif
