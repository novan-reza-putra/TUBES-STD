#include "ParkNode.h"

void ParkingSystem::showQueues() const {
    cout << "\n========== ANTREAN MOTOR ==========\n";
    motorQueue.display();
    cout << "\n========== ANTREAN MOBIL ==========\n";
    carQueue.display();
}

void ParkingSystem::cancelQueue() {
    cout << "\n========== BATALKAN ANTREAN ==========\n";
    string plate;
    cout << "Masukkan nomor plat: ";
    getline(cin, plate);
    plate = normalizePlate(plate);

    if (motorQueue.removeByPlate(plate) || carQueue.removeByPlate(plate)) {
        cout << "Antrean berhasil dibatalkan.\n";
    } else {
        cout << "Nomor plat tidak ditemukan dalam antrean.\n";
    }
}