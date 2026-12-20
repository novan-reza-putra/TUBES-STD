#ifndef PARKNODE_H
#define PARKNODE_H

#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <fstream>
#include <sstream>
#include <limits>
#include <cctype>
#include <filesystem>

using namespace std;

// ============================================================
// KONSTANTA & HELPER FUNCTIONS
// ============================================================

const int MOTOR_CAPACITY = 20;
const int CAR_CAPACITY = 10;
const int TOTAL_CAPACITY = MOTOR_CAPACITY + CAR_CAPACITY;

const long long MOTOR_FIRST_HOUR = 2000;
const long long MOTOR_NEXT_HOUR  = 1000;
const long long CAR_FIRST_HOUR   = 5000;
const long long CAR_NEXT_HOUR    = 2000;

inline string normalizePlate(string plate) {
    string result;
    for (char c : plate) {
        if (!isspace(static_cast<unsigned char>(c))) {
            result += static_cast<char>(toupper(static_cast<unsigned char>(c)));
        }
    }
    return result;
}

inline string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

inline string timeToString(time_t value) {
    tm* local = localtime(&value);
    if (!local) return "Unknown";
    stringstream ss;
    ss << put_time(local, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

inline string cleanField(string value) {
    for (char& c : value) {
        if (c == '|') c = '/';
        if (c == '\n' || c == '\r') c = ' ';
    }
    return value;
}

inline void pauseScreen() {
    cout << "\nTekan ENTER untuk melanjutkan...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

inline int readInt(const string& prompt, int minValue, int maxValue) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Input tidak valid. Masukkan angka " << minValue
             << " sampai " << maxValue << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ============================================================
// STRUCT DATA & NODE
// ============================================================

struct Kendaraan {
    string platNomor;
    string namaPemilik;
    string jenis;
    string nomorSlot;
    time_t waktuMasuk = 0;
    time_t waktuKeluar = 0;
    int durasiMenit = 0;
    long long biaya = 0;
};

struct Node {
    Kendaraan data;
    Node* next;
    explicit Node(const Kendaraan& value) : data(value), next(nullptr) {}
};

struct QueueNode {
    Kendaraan data;
    QueueNode* next;
    explicit QueueNode(const Kendaraan& value) : data(value), next(nullptr) {}
};

struct StackNode {
    Kendaraan data;
    StackNode* next;
    explicit StackNode(const Kendaraan& value) : data(value), next(nullptr) {}
};

struct TreeNode {
    Kendaraan data;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(const Kendaraan& value)
        : data(value), left(nullptr), right(nullptr) {}
};

// ============================================================
// ADT LINKED LIST: KENDARAAN YANG SEDANG PARKIR
// ============================================================

class ParkingList {
private:
    Node* head;

public:
    ParkingList() : head(nullptr) {}
    ~ParkingList() { clear(); }

    bool isEmpty() const { return head == nullptr; }

    bool contains(const string& plate) const {
        Node* current = head;
        while (current) {
            if (current->data.platNomor == plate) return true;
            current = current->next;
        }
        return false;
    }

    bool insert(const Kendaraan& vehicle) {
        if (contains(vehicle.platNomor)) return false;
        Node* freshNode = new Node(vehicle);
        freshNode->next = head;
        head = freshNode;
        return true;
    }

    bool remove(const string& plate, Kendaraan& removed) {
        Node* current = head;
        Node* previous = nullptr;
        while (current) {
            if (current->data.platNomor == plate) {
                if (previous == nullptr) head = current->next;
                else previous->next = current->next;
                removed = current->data;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    int countType(const string& type) const {
        int count = 0;
        Node* current = head;
        while (current) {
            if (current->data.jenis == type) count++;
            current = current->next;
        }
        return count;
    }

    int countAll() const {
        int count = 0;
        Node* current = head;
        while (current) {
            count++;
            current = current->next;
        }
        return count;
    }

    void display() const {
        if (!head) {
            cout << "Belum ada kendaraan yang sedang parkir.\n";
            return;
        }
        cout << left << setw(16) << "Plat"
             << setw(20) << "Pemilik"
             << setw(10) << "Jenis"
             << setw(10) << "Slot"
             << "Waktu Masuk\n";
        cout << string(78, '-') << "\n";

        Node* current = head;
        while (current) {
            cout << left << setw(16) << current->data.platNomor
                 << setw(20) << current->data.namaPemilik.substr(0, 18)
                 << setw(10) << current->data.jenis
                 << setw(10) << current->data.nomorSlot
                 << timeToString(current->data.waktuMasuk) << "\n";
            current = current->next;
        }
    }

    void save(ofstream& out) const {
        Node* current = head;
        while (current) {
            const Kendaraan& v = current->data;
            out << "P|" << cleanField(v.platNomor) << "|"
                << cleanField(v.namaPemilik) << "|" << v.jenis << "|"
                << v.nomorSlot << "|" << static_cast<long long>(v.waktuMasuk) << "\n";
            current = current->next;
        }
    }

    void clear() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ============================================================
// ADT QUEUE: ANTREAN MOTOR DAN MOBIL (FIFO)
// ============================================================

class ParkingQueue {
private:
    QueueNode* frontNode;
    QueueNode* rearNode;
    int size;

public:
    ParkingQueue() : frontNode(nullptr), rearNode(nullptr), size(0) {}
    ~ParkingQueue() { clear(); }

    bool isEmpty() const { return frontNode == nullptr; }
    int getSize() const { return size; }

    bool contains(const string& plate) const {
        QueueNode* current = frontNode;
        while (current) {
            if (current->data.platNomor == plate) return true;
            current = current->next;
        }
        return false;
    }

    int getPosition(const string& plate) const {
        int pos = 1;
        QueueNode* current = frontNode;
        while (current) {
            if (current->data.platNomor == plate) return pos;
            current = current->next;
            pos++;
        }
        return -1;
    }

    void enqueue(const Kendaraan& vehicle) {
        QueueNode* freshNode = new QueueNode(vehicle);
        if (isEmpty()) frontNode = rearNode = freshNode;
        else {
            rearNode->next = freshNode;
            rearNode = freshNode;
        }
        size++;
    }

    bool dequeue(Kendaraan& result) {
        if (isEmpty()) return false;
        QueueNode* temp = frontNode;
        result = temp->data;
        frontNode = frontNode->next;
        if (!frontNode) rearNode = nullptr;
        delete temp;
        size--;
        return true;
    }

    bool removeByPlate(const string& plate) {
        QueueNode* current = frontNode;
        QueueNode* previous = nullptr;
        while (current) {
            if (current->data.platNomor == plate) {
                if (!previous) frontNode = current->next;
                else previous->next = current->next;
                if (current == rearNode) rearNode = previous;
                delete current;
                size--;
                if (!frontNode) rearNode = nullptr;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Antrean kosong.\n";
            return;
        }
        int number = 1;
        QueueNode* current = frontNode;
        cout << left << setw(6) << "No."
             << setw(16) << "Plat"
             << setw(20) << "Pemilik"
             << "Jenis\n";
        cout << string(52, '-') << "\n";

        while (current) {
            cout << left << setw(6) << number++
                 << setw(16) << current->data.platNomor
                 << setw(20) << current->data.namaPemilik.substr(0, 18)
                 << current->data.jenis << "\n";
            current = current->next;
        }
    }

    void save(ofstream& out) const {
        QueueNode* current = frontNode;
        while (current) {
            const Kendaraan& v = current->data;
            out << "Q|" << cleanField(v.platNomor) << "|"
                << cleanField(v.namaPemilik) << "|" << v.jenis << "\n";
            current = current->next;
        }
    }

    void clear() {
        Kendaraan temp;
        while (dequeue(temp)) {}
    }
};

// ============================================================
// ADT STACK: RIWAYAT KENDARAAN KELUAR (LIFO)
// ============================================================

class HistoryStack {
private:
    StackNode* topNode;
    int size;

public:
    HistoryStack() : topNode(nullptr), size(0) {}
    ~HistoryStack() { clear(); }

    bool isEmpty() const { return topNode == nullptr; }
    int getSize() const { return size; }

    void push(const Kendaraan& vehicle) {
        StackNode* freshNode = new StackNode(vehicle);
        freshNode->next = topNode;
        topNode = freshNode;
        size++;
    }

    bool pop(Kendaraan& result) {
        if (isEmpty()) return false;
        StackNode* temp = topNode;
        result = temp->data;
        topNode = topNode->next;
        delete temp;
        size--;
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Belum ada riwayat kendaraan keluar.\n";
            return;
        }
        cout << left << setw(16) << "Plat"
             << setw(10) << "Jenis"
             << setw(10) << "Slot"
             << setw(14) << "Biaya"
             << "Waktu Keluar\n";
        cout << string(75, '-') << "\n";

        StackNode* current = topNode;
        while (current) {
            cout << left << setw(16) << current->data.platNomor
                 << setw(10) << current->data.jenis
                 << setw(10) << current->data.nomorSlot
                 << "Rp" << setw(12) << current->data.biaya
                 << timeToString(current->data.waktuKeluar) << "\n";
            current = current->next;
        }
    }

    void save(ofstream& out) const {
        StackNode* current = topNode;
        while (current) {
            const Kendaraan& v = current->data;
            out << "H|" << cleanField(v.platNomor) << "|"
                << cleanField(v.namaPemilik) << "|" << v.jenis << "|"
                << v.nomorSlot << "|" << static_cast<long long>(v.waktuMasuk)
                << "|" << static_cast<long long>(v.waktuKeluar)
                << "|" << v.durasiMenit << "|" << v.biaya << "\n";
            current = current->next;
        }
    }

    void clear() {
        Kendaraan temp;
        while (pop(temp)) {}
    }
};

// ============================================================
// ADT BINARY SEARCH TREE: INDEKS KENDARAAN AKTIF
// ============================================================

class VehicleTree {
private:
    TreeNode* root;

    TreeNode* insertNode(TreeNode* node, const Kendaraan& vehicle) {
        if (!node) return new TreeNode(vehicle);
        if (vehicle.platNomor < node->data.platNomor)
            node->left = insertNode(node->left, vehicle);
        else if (vehicle.platNomor > node->data.platNomor)
            node->right = insertNode(node->right, vehicle);
        return node;
    }

    TreeNode* searchNode(TreeNode* node, const string& plate) const {
        if (!node || node->data.platNomor == plate) return node;
        if (plate < node->data.platNomor)
            return searchNode(node->left, plate);
        return searchNode(node->right, plate);
    }

    TreeNode* minimumNode(TreeNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    TreeNode* deleteNode(TreeNode* node, const string& plate) {
        if (!node) return nullptr;
        if (plate < node->data.platNomor)
            node->left = deleteNode(node->left, plate);
        else if (plate > node->data.platNomor)
            node->right = deleteNode(node->right, plate);
        else {
            if (!node->left) {
                TreeNode* rightChild = node->right;
                delete node;
                return rightChild;
            }
            if (!node->right) {
                TreeNode* leftChild = node->left;
                delete node;
                return leftChild;
            }
            TreeNode* successor = minimumNode(node->right);
            node->data = successor->data;
            node->right = deleteNode(node->right, successor->data.platNomor);
        }
        return node;
    }

    void clearNode(TreeNode* node) {
        if (!node) return;
        clearNode(node->left);
        clearNode(node->right);
        delete node;
    }

    void inorder(TreeNode* node) const {
        if (!node) return;
        inorder(node->left);
        cout << node->data.platNomor << " (" << node->data.jenis << ")  ";
        inorder(node->right);
    }

public:
    VehicleTree() : root(nullptr) {}
    ~VehicleTree() { clear(); }

    void insert(const Kendaraan& vehicle) { root = insertNode(root, vehicle); }

    bool search(const string& plate, Kendaraan& result) const {
        TreeNode* found = searchNode(root, plate);
        if (!found) return false;
        result = found->data;
        return true;
    }

    void remove(const string& plate) { root = deleteNode(root, plate); }

    void displayInorder() const {
        if (!root) cout << "BST kosong.\n";
        else {
            inorder(root);
            cout << "\n";
        }
    }

    void clear() {
        clearNode(root);
        root = nullptr;
    }
};

// ============================================================
// ADT PARKING SLOT: ARRAY 30 SLOT
// ============================================================

class ParkingSlots {
private:
    bool motorSlots[MOTOR_CAPACITY];
    bool carSlots[CAR_CAPACITY];

public:
    ParkingSlots() { reset(); }

    string allocate(const string& type) {
        if (type == "Motor") {
            for (int i = 0; i < MOTOR_CAPACITY; i++) {
                if (!motorSlots[i]) {
                    motorSlots[i] = true;
                    return "M" + (i + 1 < 10 ? string("0") : string("")) + to_string(i + 1);
                }
            }
        } else if (type == "Mobil") {
            for (int i = 0; i < CAR_CAPACITY; i++) {
                if (!carSlots[i]) {
                    carSlots[i] = true;
                    return "C" + (i + 1 < 10 ? string("0") : string("")) + to_string(i + 1);
                }
            }
        }
        return "";
    }

    void release(const string& slot) {
        if (slot.size() < 2) return;
        try {
            int number = stoi(slot.substr(1));
            if (slot[0] == 'M' && number >= 1 && number <= MOTOR_CAPACITY)
                motorSlots[number - 1] = false;
            else if (slot[0] == 'C' && number >= 1 && number <= CAR_CAPACITY)
                carSlots[number - 1] = false;
        } catch (...) {}
    }

    bool isAvailable(const string& type) const {
        if (type == "Motor") {
            for (bool occupied : motorSlots) if (!occupied) return true;
        } else if (type == "Mobil") {
            for (bool occupied : carSlots) if (!occupied) return true;
        }
        return false;
    }

    void display() const {
        cout << "\n========== STATUS SLOT PARKNODE ==========\n";
        cout << "MOTOR (M01-M20)\n";
        for (int i = 0; i < MOTOR_CAPACITY; i++) {
            string slot = "M" + (i + 1 < 10 ? string("0") : string("")) + to_string(i + 1);
            cout << setw(5) << slot << "[" << (motorSlots[i] ? "ISI" : "KOSONG") << "] ";
            if ((i + 1) % 4 == 0) cout << "\n";
        }
        cout << "\nMOBIL (C01-C10)\n";
        for (int i = 0; i < CAR_CAPACITY; i++) {
            string slot = "C" + (i + 1 < 10 ? string("0") : string("")) + to_string(i + 1);
            cout << setw(5) << slot << "[" << (carSlots[i] ? "ISI" : "KOSONG") << "] ";
            if ((i + 1) % 2 == 0) cout << "\n";
        }
        cout << "==========================================\n";
    }

    int occupied(const string& type) const {
        int count = 0;
        if (type == "Motor") {
            for (bool value : motorSlots) if (value) count++;
        } else if (type == "Mobil") {
            for (bool value : carSlots) if (value) count++;
        }
        return count;
    }

    void reset() {
        for (int i = 0; i < MOTOR_CAPACITY; i++) motorSlots[i] = false;
        for (int i = 0; i < CAR_CAPACITY; i++) carSlots[i] = false;
    }

    void setOccupied(const string& slot) {
        if (slot.size() < 2) return;
        try {
            int number = stoi(slot.substr(1));
            if (slot[0] == 'M' && number >= 1 && number <= MOTOR_CAPACITY)
                motorSlots[number - 1] = true;
            else if (slot[0] == 'C' && number >= 1 && number <= CAR_CAPACITY)
                carSlots[number - 1] = true;
        } catch (...) {}
    }
};

// ============================================================
// DEKLARASI CLASS PARKING SYSTEM
// ============================================================

class ParkingSystem {
private:
    ParkingList activeVehicles;
    ParkingQueue motorQueue;
    ParkingQueue carQueue;
    HistoryStack history;
    VehicleTree vehicleIndex;
    ParkingSlots slots;
    long long totalRevenue;
    int totalCompleted;

    bool plateExists(const string& plate) const {
        return activeVehicles.contains(plate) ||
               motorQueue.contains(plate) ||
               carQueue.contains(plate);
    }

    long long calculateFee(int durationMinutes, const string& type) const {
        int billedHours = (durationMinutes + 59) / 60;
        if (billedHours < 1) billedHours = 1;
        if (type == "Motor") {
            return MOTOR_FIRST_HOUR + static_cast<long long>(billedHours - 1) * MOTOR_NEXT_HOUR;
        }
        return CAR_FIRST_HOUR + static_cast<long long>(billedHours - 1) * CAR_NEXT_HOUR;
    }

    void admitFromQueue(const string& type) {
        ParkingQueue& queue = (type == "Motor") ? motorQueue : carQueue;
        if (queue.isEmpty() || !slots.isAvailable(type)) return;

        Kendaraan waiting;
        if (!queue.dequeue(waiting)) return;

        string slot = slots.allocate(type);
        if (slot.empty()) {
            queue.enqueue(waiting);
            return;
        }

        waiting.nomorSlot = slot;
        waiting.waktuMasuk = time(nullptr);
        activeVehicles.insert(waiting);
        vehicleIndex.insert(waiting);

        cout << "\nAntrean berikutnya berhasil masuk parkir.\n";
        cout << "Plat: " << waiting.platNomor << " | Slot: " << waiting.nomorSlot << "\n";
    }

public:
    ParkingSystem() : totalRevenue(0), totalCompleted(0) {}

    // Implementasi di checkin.cpp & checkout.cpp
    void checkIn();
    void checkOut();

    // Implementasi di antrean.cpp
    void showQueues() const;
    void cancelQueue();

    // Implementasi di monitoring.cpp
    void showActiveVehicles() const;
    void searchVehicle() const;
    void showSlots() const;

    // Implementasi di laporanStorage.cpp
    void showHistory() const;
    void showReport() const;
    void saveData() const;
    void loadData();

    // Implementasi di main.cpp
    void dashboard();
};

#endif