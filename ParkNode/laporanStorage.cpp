#include "ParkNode.h"

void ParkingSystem::showHistory() const {
    cout << "\n========== RIWAYAT KENDARAAN KELUAR ==========\n";
    history.display();
}

void ParkingSystem::showReport() const {
    cout << "\n========== LAPORAN PARKNODE ==========\n";
    cout << "Kendaraan sedang parkir : " << activeVehicles.countAll() << "\n";
    cout << "Motor sedang parkir     : " << activeVehicles.countType("Motor") << "\n";
    cout << "Mobil sedang parkir     : " << activeVehicles.countType("Mobil") << "\n";
    cout << "Antrean motor           : " << motorQueue.getSize() << "\n";
    cout << "Antrean mobil           : " << carQueue.getSize() << "\n";
    cout << "Kendaraan selesai       : " << totalCompleted << "\n";
    cout << "Total pendapatan        : Rp" << totalRevenue << "\n";
    cout << "Slot motor kosong       : " << MOTOR_CAPACITY - slots.occupied("Motor") << "\n";
    cout << "Slot mobil kosong       : " << CAR_CAPACITY - slots.occupied("Mobil") << "\n";
    cout << "Indeks BST (Inorder)    : ";
    vehicleIndex.displayInorder();
}

void ParkingSystem::saveData() const {
    filesystem::create_directories("data");
    ofstream out("data/parkNode_data.txt");
    if (!out) {
        cout << "Gagal membuka file penyimpanan.\n";
        return;
    }

    out << "R|" << totalRevenue << "|" << totalCompleted << "\n";
    activeVehicles.save(out);
    motorQueue.save(out);
    carQueue.save(out);
    history.save(out);

    cout << "Data berhasil disimpan ke data/parkNode_data.txt\n";
}

void ParkingSystem::loadData() {
    ifstream in("data/parkNode_data.txt");
    if (!in) {
        cout << "File data belum tersedia. ParkNode dimulai dengan data kosong.\n";
        return;
    }

    string line;
    HistoryStack loadedHistory;

    while (getline(in, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string tag;
        getline(ss, tag, '|');

        if (tag == "R") {
            string revenue, completed;
            getline(ss, revenue, '|');
            getline(ss, completed, '|');
            try {
                totalRevenue = stoll(revenue);
                totalCompleted = stoi(completed);
            } catch (...) {}
        } else if (tag == "P") {
            Kendaraan v;
            string timestamp;
            getline(ss, v.platNomor, '|');
            getline(ss, v.namaPemilik, '|');
            getline(ss, v.jenis, '|');
            getline(ss, v.nomorSlot, '|');
            getline(ss, timestamp, '|');
            try { v.waktuMasuk = static_cast<time_t>(stoll(timestamp)); }
            catch (...) { continue; }

            if (!activeVehicles.contains(v.platNomor)) {
                activeVehicles.insert(v);
                vehicleIndex.insert(v);
                slots.setOccupied(v.nomorSlot);
            }
        } else if (tag == "Q") {
            Kendaraan v;
            getline(ss, v.platNomor, '|');
            getline(ss, v.namaPemilik, '|');
            getline(ss, v.jenis, '|');
            if (!plateExists(v.platNomor)) {
                if (v.jenis == "Motor") motorQueue.enqueue(v);
                else if (v.jenis == "Mobil") carQueue.enqueue(v);
            }
        } else if (tag == "H") {
            Kendaraan v;
            string masuk, keluar, duration, fee;
            getline(ss, v.platNomor, '|');
            getline(ss, v.namaPemilik, '|');
            getline(ss, v.jenis, '|');
            getline(ss, v.nomorSlot, '|');
            getline(ss, masuk, '|');
            getline(ss, keluar, '|');
            getline(ss, duration, '|');
            getline(ss, fee, '|');
            try {
                v.waktuMasuk = static_cast<time_t>(stoll(masuk));
                v.waktuKeluar = static_cast<time_t>(stoll(keluar));
                v.durasiMenit = stoi(duration);
                v.biaya = stoll(fee);
                loadedHistory.push(v);
            } catch (...) {}
        }
    }

    Kendaraan temp;
    while (loadedHistory.pop(temp)) history.push(temp);

    cout << "Data ParkNode berhasil dimuat.\n";
}