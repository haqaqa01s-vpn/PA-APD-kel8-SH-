#ifndef STATISTIK_H
#define STATISTIK_H

#include <iostream>
#include <iomanip>
#include <string>
#include "tim.h"
#include "klasemen.h"
using namespace std;

// Function (return): Menghitung persentase kemenangan (Win Rate)
double hitungWinRate(int menang, int totalMain) {
    if (totalMain == 0) return 0.0;
    return (static_cast<double>(menang) / totalMain) * 100.0;
}

// Procedure (void): Mencari tim dan menampilkan detail statistik + win rate
void cariDanTampilTim(const string idTim[], const string namaTim[], const string tagTim[], const int klasemen[][JML_KOLOM], int jumlahTim) {
    if (jumlahTim == 0) {
        cout << "\n[!] Belum ada data tim yang dapat dicari.\n";
        return;
    }

    string kataKunci;
    cin.ignore();
    cout << "\n--- CARI TIM & STATISTIK ---\n";
    cout << "Masukkan kata kunci (ID/Nama/Tag): ";
    getline(cin, kataKunci);

    int idx = cariIndeksTim(idTim, namaTim, tagTim, jumlahTim, kataKunci);
    if (idx == -1) {
        cout << "[!] Tim dengan kata kunci \"" << kataKunci << "\" tidak ditemukan.\n";
        return;
    }

    int mainMatch = klasemen[idx][0];
    int menang    = klasemen[idx][1];
    int kalah     = klasemen[idx][2];
    int gw        = klasemen[idx][3];
    int gl        = klasemen[idx][4];
    int poin      = klasemen[idx][5];
    int selisih   = hitungSelisihGame(gw, gl);
    double wr     = hitungWinRate(menang, mainMatch);

    cout << "\n=== PROFIL & STATISTIK TIM ===\n";
    cout << "ID Tim        : " << idTim[idx] << "\n";
    cout << "Nama Tim      : [" << tagTim[idx] << "] " << namaTim[idx] << "\n";
    cout << "Rekor Match   : " << mainMatch << " Main (" << menang << " Menang / " << kalah << " Kalah)\n";
    cout << "Game W - L    : " << gw << " - " << gl << " (Selisih: " << (selisih > 0 ? "+" : "") << selisih << ")\n";
    cout << "Total Poin    : " << poin << "\n";
    cout << fixed << setprecision(1);
    cout << "Win Rate      : " << wr << "%\n";
    cout << "==============================\n";
}

#endif
