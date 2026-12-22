#include <iostream>
#include <string>
#include "tim.h"
#include "pertandingan.h"
#include "klasemen.h"
#include "statistik.h"
#include "menu.h"

using namespace std;

int main() {
    // Array 1D untuk identitas tim
    string idTim[MAX_TIM];
    string namaTim[MAX_TIM];
    string tagTim[MAX_TIM];

    // Array 2D untuk statistik klasemen:
    // [0]=Main, [1]=Menang, [2]=Kalah, [3]=GameWin, [4]=GameLoss, [5]=Poin
    int klasemen[MAX_TIM][JML_KOLOM] = {0};

    int jumlahTim = 0;
    int pilihan;

    do {
        tampilMenuUtama();
        pilihan = bacaPilihanMenu();

        switch (pilihan) {
            case 1:
                tambahTim(idTim, namaTim, tagTim, klasemen, jumlahTim);
                break;
            case 2:
                catatPertandingan(idTim, namaTim, tagTim, klasemen, jumlahTim);
                break;
            case 3:
                tampilKlasemen(idTim, namaTim, tagTim, klasemen, jumlahTim);
                break;
            case 4:
                cariDanTampilTim(idTim, namaTim, tagTim, klasemen, jumlahTim);
                break;
            case 5:
                cout << "\nTerima kasih, program turnamen selesai.\n";
                break;
            default:
                cout << "\n[!] Pilihan tidak tersedia! Silakan masukkan angka 1-5.\n";
                break;
        }
    } while (pilihan != 5);

    return 0;
}
