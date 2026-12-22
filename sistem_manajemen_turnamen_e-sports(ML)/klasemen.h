#ifndef KLASEMEN_H
#define KLASEMEN_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "tim.h"
using namespace std;

// Function (return): Menghitung selisih game (Game Win - Game Loss)
int hitungSelisihGame(int gameWin, int gameLoss) {
    return gameWin - gameLoss;
}

// Procedure (void): Mengurutkan klasemen berdasarkan Poin lalu Selisih Game (Bubble Sort + Swap)
void urutkanKlasemen(string idTim[], string namaTim[], string tagTim[], int klasemen[][JML_KOLOM], int jumlahTim) {
    for (int i = 0; i < jumlahTim - 1; i++) {
        for (int j = i + 1; j < jumlahTim; j++) {
            int selisihI = hitungSelisihGame(klasemen[i][3], klasemen[i][4]);
            int selisihJ = hitungSelisihGame(klasemen[j][3], klasemen[j][4]);

            bool tukar = false;
            if (klasemen[j][5] > klasemen[i][5]) {
                tukar = true;
            } else if (klasemen[j][5] == klasemen[i][5] && selisihJ > selisihI) {
                tukar = true;
            }

            if (tukar) {
                swap(idTim[i], idTim[j]);
                swap(namaTim[i], namaTim[j]);
                swap(tagTim[i], tagTim[j]);
                for (int k = 0; k < JML_KOLOM; k++) {
                    swap(klasemen[i][k], klasemen[j][k]);
                }
            }
        }
    }
}

// Procedure (void): Menampilkan tabel klasemen turnamen
void tampilKlasemen(string idTim[], string namaTim[], string tagTim[], int klasemen[][JML_KOLOM], int jumlahTim) {
    if (jumlahTim == 0) {
        cout << "\n[!] Belum ada data tim untuk ditampilkan.\n";
        return;
    }

    urutkanKlasemen(idTim, namaTim, tagTim, klasemen, jumlahTim);

    cout << "\n==================== KLASEMEN TURNAMEN MLBB ====================\n";
    cout << left
         << setw(5)  << "Rank"
         << setw(14) << "ID Tim"
         << setw(18) << "Nama Tim"
         << setw(4)  << "M"
         << setw(4)  << "W"
         << setw(4)  << "L"
         << setw(8)  << "GW-GL"
         << setw(6)  << "+/-"
         << setw(5)  << "Poin" << "\n";
    cout << "----------------------------------------------------------------\n";

    for (int i = 0; i < jumlahTim; i++) {
        int selisih = hitungSelisihGame(klasemen[i][3], klasemen[i][4]);

        ostringstream ossGwgl;
        ossGwgl << klasemen[i][3] << "-" << klasemen[i][4];

        ostringstream ossSelisih;
        if (selisih > 0) {
            ossSelisih << "+" << selisih;
        } else {
            ossSelisih << selisih;
        }

        cout << left
             << setw(5)  << i + 1
             << setw(14) << idTim[i]
             << setw(18) << namaTim[i].substr(0, 16)
             << setw(4)  << klasemen[i][0]
             << setw(4)  << klasemen[i][1]
             << setw(4)  << klasemen[i][2]
             << setw(8)  << ossGwgl.str()
             << setw(6)  << ossSelisih.str()
             << setw(5)  << klasemen[i][5] << "\n";
    }
    cout << "================================================================\n";
}

#endif
