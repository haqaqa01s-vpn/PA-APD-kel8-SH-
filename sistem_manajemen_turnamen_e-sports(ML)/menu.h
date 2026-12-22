#ifndef MENU_H
#define MENU_H

#include <iostream>
using namespace std;

// Procedure (void): Menampilkan antarmuka menu utama
void tampilMenuUtama() {
    cout << "\n========================================\n";
    cout << "  SISTEM MANAJEMEN TURNAMEN E-SPORTS\n";
    cout << "        (Mobile Legends - Komunitas)\n";
    cout << "========================================\n";
    cout << "1. Daftar Tim Baru\n";
    cout << "2. Input Hasil Pertandingan (BO1/BO3)\n";
    cout << "3. Lihat Klasemen Sementara\n";
    cout << "4. Cari Tim & Cek Win Rate\n";
    cout << "5. Keluar\n";
    cout << "----------------------------------------\n";
    cout << "Pilih menu (1-5): ";
}

// Function (return): Membaca dan memvalidasi pilihan menu
int bacaPilihanMenu() {
    int pilihan;
    cin >> pilihan;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return 0; // Dianggap pilihan tidak valid
    }
    return pilihan;
}

#endif
