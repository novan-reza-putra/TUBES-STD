# ParkNode

Sistem manajemen parkir berbasis console (C++17) untuk Tugas Besar Mata Kuliah Struktur Data, Kelompok 8, S1 Teknik Informatika, Telkom University Purwokerto.

ParkNode membantu petugas mencatat kendaraan masuk dan keluar, memantau slot, mengatur antrean saat parkir penuh, menghitung biaya, dan menyimpan riwayat transaksi.

## Fitur

- Check-in dan check-out kendaraan dengan pembayaran dan penghitungan biaya
- Data kendaraan parkir, informasi slot, dan laporan parkir
- Antrean motor dan mobil (FIFO) beserta pembatalan antrean
- Pencarian kendaraan berdasarkan nomor plat
- Riwayat kendaraan keluar
- Penyimpanan dan pemuatan data otomatis ke `data/parkNode_data.txt`

## Struktur Data

| Struktur data | Kelas | Fungsi |
|---|---|---|
| Array | `ParkingSlots` | Status slot (20 motor, 10 mobil) |
| Linked List | `ParkingList` | Kendaraan yang sedang parkir |
| Queue | `ParkingQueue` | Antrean motor dan antrean mobil |
| Stack | `HistoryStack` | Riwayat kendaraan keluar |
| Binary Search Tree | `VehicleTree` | Indeks pencarian nomor plat |

Pointer dan ADT digunakan pada seluruh struktur tersebut.

## Tarif

| Jenis | Jam pertama | Jam berikutnya |
|---|---|---|
| Motor | Rp2.000 | Rp1.000 |
| Mobil | Rp5.000 | Rp2.000 |

Durasi dibulatkan ke atas per jam.

## Struktur Folder

```
ParkNode/
├── ParkNode.h          # struct, ADT, dan deklarasi ParkingSystem
├── main.cpp            # dashboard dan fungsi main
├── checkin.cpp         # check-in
├── checkout.cpp        # check-out dan pembayaran
├── antrean.cpp         # tampilan dan pembatalan antrean
├── monitoring.cpp      # data parkir, pencarian, informasi slot
├── laporanStorage.cpp  # riwayat, laporan, simpan dan muat data
└── data/
    └── parkNode_data.txt
```

## Cara Kompilasi dan Menjalankan

Dibutuhkan compiler C++ dengan dukungan C++17 (misalnya g++ dari MinGW atau GCC).

Seluruh berkas `.cpp` harus dikompilasi bersama. Menjalankan satu berkas saja (misalnya lewat tombol Run di VS Code) akan menyebabkan error `undefined reference`.

Dari dalam folder `ParkNode`:

```
g++ -std=c++17 *.cpp -o parknode
```

Jalankan:

```
# Windows (PowerShell)
.\parknode.exe

# Linux / macOS
./parknode
```

Program harus dijalankan dari dalam folder `ParkNode` karena data dibaca dari jalur relatif `data/parkNode_data.txt`.

## Format Berkas Data

| Tag | Isi | Format |
|---|---|---|
| `R` | Rekap keuangan | `R\|totalRevenue\|totalCompleted` |
| `P` | Kendaraan parkir aktif | `P\|plat\|pemilik\|jenis\|slot\|waktuMasuk` |
| `Q` | Antrean | `Q\|plat\|pemilik\|jenis` |
| `H` | Riwayat | `H\|plat\|pemilik\|jenis\|slot\|masuk\|keluar\|durasi\|biaya` |

Berkas `data/parkNode_data.txt` yang disertakan berisi data uji (30 kendaraan parkir, antrean, dan riwayat) untuk mencoba fitur antrean dan laporan.

## Anggota Kelompok 8

| Nama | NIM |
|---|---|
| Rifky Dzaky E.S | 109082500082 |
| Ahmad Malik Arrayyan | 109082500116 |
| Novan Reza Putra | 109082500102 |
| Nur Fitri Rachmadilla Dewanti | 109082500057 |
