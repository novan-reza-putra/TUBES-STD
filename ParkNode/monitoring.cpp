#include "ParkNode.h"

void ParkingSystem::showActiveVehicles() const {
    cout << "\n========== DATA KENDARAAN PARKIR ==========\n";
    activeVehicles.display();
}

void ParkingSystem::searchVehicle() const {
    cout << "\n========== PENCARIAN KENDARAAN ==========\n";
    string plate;
    cout << "Masukkan nomor plat: ";
    getline(cin, plate);
    plate = normalizePlate(plate);

    Kendaraan vehicle;
    if (vehicleIndex.search(plate, vehicle)) {
        cout << "\nKENDARAAN DITEMUKAN (PARKIR AKTIF)\n";
        cout << "Plat       : " << vehicle.platNomor << "\n";
        cout << "Pemilik    : " << vehicle.namaPemilik << "\n";
        cout << "Jenis      : " << vehicle.jenis << "\n";
        cout << "Slot       : " << vehicle.nomorSlot << "\n";
        cout << "Waktu Masuk: " << timeToString(vehicle.waktuMasuk) << "\n";
    } else if (motorQueue.contains(plate)) {
        cout << "Kendaraan ditemukan di ANTREAN MOTOR (Posisi ke-"
             << motorQueue.getPosition(plate) << ").\n";
    } else if (carQueue.contains(plate)) {
        cout << "Kendaraan ditemukan di ANTREAN MOBIL (Posisi ke-"
             << carQueue.getPosition(plate) << ").\n";
    } else {
        cout << "Data kendaraan tidak ditemukan.\n";
    }
}

void ParkingSystem::showSlots() const {
    slots.display();
    cout << "Motor terisi : " << slots.occupied("Motor")
         << "/" << MOTOR_CAPACITY << "\n";
    cout << "Mobil terisi : " << slots.occupied("Mobil")
         << "/" << CAR_CAPACITY << "\n";
    cout << "Total terisi : " << activeVehicles.countAll()
         << "/" << TOTAL_CAPACITY << "\n";
}