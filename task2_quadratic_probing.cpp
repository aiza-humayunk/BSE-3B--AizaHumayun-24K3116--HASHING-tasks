#include <iostream>
using namespace std;

enum SlotStatus { NEVER_USED, OCCUPIED, DELETED };

struct Slot {
    int code;
    SlotStatus status;
};

class TransactionHashTable {
private:
    static const int TABLE_SIZE = 11;
    Slot slots[TABLE_SIZE];

    int probeIndex(int code, int attempt) {
        return (code % TABLE_SIZE + attempt * attempt) % TABLE_SIZE;
    }

public:
    TransactionHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            slots[i].code = -1;
            slots[i].status = NEVER_USED;
        }
    }

    int findIndex(int code) {
        for (int attempt = 0; attempt < TABLE_SIZE; attempt++) {
            int index = probeIndex(code, attempt);
            if (slots[index].status == NEVER_USED) {
                return -1;
            }
            if (slots[index].status == OCCUPIED && slots[index].code == code) {
                return index;
            }
        }
        return -1;
    }

    void searchCode(int code) {
        int index = findIndex(code);
        if (index != -1) {
            cout << "Code " << code << " found at position " << index << "\n";
        } else {
            cout << "Code " << code << " not found (unsuccessful search)\n";
        }
    }

    bool insertCode(int code) {
        if (findIndex(code) != -1) {
            cout << "Code " << code << " already exists. Duplicate not inserted.\n";
            return false;
        }

        int firstDeletedIndex = -1;
        int targetIndex = -1;

        for (int attempt = 0; attempt < TABLE_SIZE; attempt++) {
            int index = probeIndex(code, attempt);
            if (slots[index].status == NEVER_USED) {
                targetIndex = (firstDeletedIndex != -1) ? firstDeletedIndex : index;
                break;
            }
            if (slots[index].status == DELETED && firstDeletedIndex == -1) {
                firstDeletedIndex = index;
            }
        }

        if (targetIndex == -1) {
            targetIndex = firstDeletedIndex;
        }

        if (targetIndex == -1) {
            cout << "Table full. Code " << code << " could not be inserted.\n";
            return false;
        }

        slots[targetIndex].code = code;
        slots[targetIndex].status = OCCUPIED;
        cout << "Code " << code << " inserted at position " << targetIndex << "\n";
        return true;
    }

    bool removeCode(int code) {
        int index = findIndex(code);
        if (index == -1) {
            cout << "Code " << code << " not found. Nothing removed.\n";
            return false;
        }
        slots[index].status = DELETED;
        cout << "Code " << code << " removed from position " << index << " (marked deleted)\n";
        return true;
    }

    void displayTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Position " << i << ": ";
            if (slots[i].status == OCCUPIED) {
                cout << "OCCUPIED (" << slots[i].code << ")";
            } else if (slots[i].status == DELETED) {
                cout << "DELETED (old code " << slots[i].code << ")";
            } else {
                cout << "NEVER USED";
            }
            cout << "\n";
        }
    }
};

int main() {
    TransactionHashTable table;

    int initialCodes[] = {22, 33, 44, 55, 66, 77};

    cout << "--- Inserting initial codes ---\n";
    for (int i = 0; i < 6; i++) {
        table.insertCode(initialCodes[i]);
    }

    cout << "\n--- Searching 55 and 77 ---\n";
    table.searchCode(55);
    table.searchCode(77);

    cout << "\n--- Expiring code 33 ---\n";
    table.removeCode(33);

    cout << "\n--- Searching 66 again ---\n";
    table.searchCode(66);

    cout << "\n--- Registering 88 ---\n";
    table.insertCode(88);

    cout << "\n--- Registering 55 again ---\n";
    table.insertCode(55);

    cout << "\n--- Removing 44 ---\n";
    table.removeCode(44);

    cout << "\n--- Registering 99 ---\n";
    table.insertCode(99);

    cout << "\n--- Final hash table ---\n";
    table.displayTable();

    return 0;
}
