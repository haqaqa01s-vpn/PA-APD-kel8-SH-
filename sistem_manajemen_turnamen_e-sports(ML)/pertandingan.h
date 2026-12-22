#ifndef PERTANDINGAN_H
#define PERTANDINGAN_H

#include <iostream>
#include <string>
#include "tim.h"
#include "klasemen.h"
using namespace std;

// Function (return): Mengembalikan poin berdasarkan status kemenangan
int hitungPoinMatch(bool menang) {
    return menang ? 3 : 0;
}

// Function (return): Validasi skor untuk format BO1 atau BO3 (tidak boleh seri)
bool validasiSkor(int formatBO, int skorA, int skorB) {
    if (skorA < 0 || skorB < 0 || skorA == skorB) return false;
    if (formatBO == 1) {
        return (skorA == 1 && skorB == 0) || (skorA == 0 && skorB == 1);
    } else if (formatBO == 3) {
        int menangMax = (skorA > skorB) ? skorA : skorB;
        int kalahMin  = (skorA < skorB) ? skorA : skorB;
        return (menangMax == 2 && (kalahMin == 0 || kalahMin == 1));
    }
    return false;
}

// Procedure (void): Input hasil pertandingan dan update statistik Array 2D
void catatPertandingan(string idTim[], string namaTim[], string tagTim[], int klasemen[][JML_KOLOM], int jumlahTim) {
    if (jumlahTim < 2) {
        cout << "\n[!] Minimal butuh 2 tim terdaftar untuk menginput hasil pertandingan.\n";
        return;
    }

    tampilDaftarTim(idTim, namaTim, tagTim, jumlahTim);

    string cariA, cariB;
    cin.ignore();
    cout << "\n--- INPUT HASIL PERTANDINGAN ---\n";
    cout << "Masukkan ID/Nama/Tag Tim A : ";
    getline(cin, cariA);
    cout << "Masukkan ID/Nama/Tag Tim B : ";
    getline(cin, cariB);

    int idxA = cariIndeksTim(idTim, namaTim, tagTim, jumlahTim, cariA);
    int idxB = cariIndeksTim(idTim, namaTim, tagTim, jumlahTim, cariB);

    if (idxA == -1 || idxB == -1 || idxA == idxB) {
        cout << "[!] Kesalahan: Tim tidak ditemukan atau kedua tim sama!\n";
        return;
    }

    int formatBO, skorA, skorB;
    cout << "Format Match (1 untuk BO1, 3 untuk BO3) : ";
    cin >> formatBO;
    cout << "Skor " << namaTim[idxA] << " : ";
    cin >> skorA;
    cout << "Skor " << namaTim[idxB] << " : ";
    cin >> skorB;

    if (cin.fail() || !validasiSkor(formatBO, skorA, skorB)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[!] Kesalahan: Skor tidak valid untuk format BO" << formatBO << ".\n";
        return;
    }

    // Update Main, Game Win, Game Loss
    klasemen[idxA][0]++;
    klasemen[idxB][0]++;
    klasemen[idxA][3] += skorA;
    klasemen[idxA][4] += skorB;
    klasemen[idxB][3] += skorB;
    klasemen[idxB][4] += skorA;

    if (skorA > skorB) {
        klasemen[idxA][1]++;
        klasemen[idxA][5] += hitungPoinMatch(true);
        klasemen[idxB][2]++;
        klasemen[idxB][5] += hitungPoinMatch(false);
    } else {
        klasemen[idxB][1]++;
        klasemen[idxB][5] += hitungPoinMatch(true);
        klasemen[idxA][2]++;
        klasemen[idxA][5] += hitungPoinMatch(false);
    }

    urutkanKlasemen(idTim, namaTim, tagTim, klasemen, jumlahTim);
    cout << "[+] Hasil match tersimpan & klasemen berhasil diperbarui!\n";
}

#endif
