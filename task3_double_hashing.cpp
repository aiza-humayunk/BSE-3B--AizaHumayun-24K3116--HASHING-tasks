#include <iostream>
using namespace std;

enum SlotStatus { NEVER_USED, OCCUPIED, DELETED };

struct Slot {
    int patientId;
    SlotStatus status;
};

class PatientHashTable {
private:
    static const int TABLE_SIZE = 13;
    Slot slots[TABLE_SIZE];
    int totalCollisions;

    int firstHash(int patientId) {
        return patientId % 13;
    }

    int secondHash(int patientId) {
        return 7 - (patientId % 7);
    }

    int probeIndex(int patientId, int attempt) {
        return (firstHash(patientId) + attempt * secondHash(patientId)) % TABLE_SIZE;
    }

public:
    PatientHashTable() {
        totalCollisions = 0;
        for (int i = 0; i < TABLE_SIZE; i++) {
            slots[i].patientId = -1;
            slots[i].status = NEVER_USED;
        }
    }

    int findIndex(int patientId) {
        for (int attempt = 0; attempt < TABLE_SIZE; attempt++) {
            int index = probeIndex(patientId, attempt);
            if (slots[index].status == NEVER_USED) {
                return -1;
            }
            if (slots[index].status == OCCUPIED && slots[index].patientId == patientId) {
                return index;
            }
        }
        return -1;
    }

    void searchPatient(int patientId) {
        int index = findIndex(patientId);
        if (index != -1) {
            cout << "Patient " << patientId << " found at position " << index << "\n";
        } else {
            cout << "Patient " << patientId << " not found\n";
        }
    }

    bool insertPatient(int patientId) {
        if (findIndex(patientId) != -1) {
            cout << "Patient " << patientId << " already exists. Duplicate not stored.\n";
            return false;
        }

        int targetIndex = -1;
        int collisionsForThisInsert = 0;

        for (int attempt = 0; attempt < TABLE_SIZE; attempt++) {
            int index = probeIndex(patientId, attempt);
            if (slots[index].status == OCCUPIED) {
                collisionsForThisInsert++;
            } else {
                targetIndex = index;
                break;
            }
        }

        if (targetIndex == -1) {
            cout << "No available position found. Patient " << patientId << " not inserted.\n";
            return false;
        }

        slots[targetIndex].patientId = patientId;
        slots[targetIndex].status = OCCUPIED;
        totalCollisions += collisionsForThisInsert;
        cout << "Patient " << patientId << " inserted at position " << targetIndex
             << " (collisions: " << collisionsForThisInsert << ")\n";
        return true;
    }

    bool removePatient(int patientId) {
        int index = findIndex(patientId);
        if (index == -1) {
            cout << "Patient " << patientId << " not found. Nothing removed.\n";
            return false;
        }
        slots[index].status = DELETED;
        cout << "Patient " << patientId << " removed from position " << index << "\n";
        return true;
    }

    void displayTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Position " << i << ": ";
            if (slots[i].status == OCCUPIED) {
                cout << "OCCUPIED (" << slots[i].patientId << ")";
            } else if (slots[i].status == DELETED) {
                cout << "DELETED (old ID " << slots[i].patientId << ")";
            } else {
                cout << "NEVER USED";
            }
            cout << "\n";
        }
        cout << "Total collisions: " << totalCollisions << "\n";
    }
};

int main() {
    PatientHashTable table;

    int initialIds[] = {18, 31, 44, 57, 70, 83, 96, 109};

    cout << "--- Inserting initial patient IDs ---\n";
    for (int i = 0; i < 8; i++) {
        table.insertPatient(initialIds[i]);
    }

    cout << "\n--- Searching 83 and 120 ---\n";
    table.searchPatient(83);
    table.searchPatient(120);

    cout << "\n--- Removing 44 ---\n";
    table.removePatient(44);

    cout << "\n--- Registering 135 ---\n";
    table.insertPatient(135);

    cout << "\n--- Searching 135 and 44 ---\n";
    table.searchPatient(135);
    table.searchPatient(44);

    cout << "\n--- Registering 148 ---\n";
    table.insertPatient(148);

    cout << "\n--- Registering 83 again ---\n";
    table.insertPatient(83);

    cout << "\n--- Removing 57 ---\n";
    table.removePatient(57);

    cout << "\n--- Final hash table ---\n";
    table.displayTable();

    return 0;
}
