#include <iostream>
#include <string>
using namespace std;

struct Node {
    int applicationNumber;
    string studentName;
    Node* next;
};

class AdmissionHashTable {
private:
    static const int TABLE_SIZE = 10;
    Node* buckets[TABLE_SIZE];

    int hashIndex(int applicationNumber) {
        return applicationNumber % TABLE_SIZE;
    }

public:
    AdmissionHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i] = nullptr;
        }
    }

    ~AdmissionHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            Node* current = buckets[i];
            while (current != nullptr) {
                Node* nextNode = current->next;
                delete current;
                current = nextNode;
            }
        }
    }

    Node* findNode(int applicationNumber) {
        Node* current = buckets[hashIndex(applicationNumber)];
        while (current != nullptr) {
            if (current->applicationNumber == applicationNumber) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool insertRecord(int applicationNumber, const string& studentName) {
        if (findNode(applicationNumber) != nullptr) {
            cout << "Application " << applicationNumber << " already exists. Insert skipped.\n";
            return false;
        }

        Node* newNode = new Node{applicationNumber, studentName, nullptr};
        int index = hashIndex(applicationNumber);

        if (buckets[index] == nullptr) {
            buckets[index] = newNode;
        } else {
            Node* current = buckets[index];
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        cout << "Inserted application " << applicationNumber << " (" << studentName
             << ") at index " << index << "\n";
        return true;
    }

    void searchRecord(int applicationNumber) {
        Node* found = findNode(applicationNumber);
        if (found != nullptr) {
            cout << "Found: Application " << found->applicationNumber
                 << ", Student " << found->studentName << "\n";
        } else {
            cout << "Application " << applicationNumber << " not found.\n";
        }
    }

    bool removeRecord(int applicationNumber) {
        int index = hashIndex(applicationNumber);
        Node* current = buckets[index];
        Node* previous = nullptr;

        while (current != nullptr && current->applicationNumber != applicationNumber) {
            previous = current;
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Application " << applicationNumber << " not found. Nothing removed.\n";
            return false;
        }

        if (previous == nullptr) {
            buckets[index] = current->next;
        } else {
            previous->next = current->next;
        }

        delete current;
        cout << "Removed application " << applicationNumber << "\n";
        return true;
    }

    void displayTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            Node* current = buckets[i];
            if (current == nullptr) {
                cout << "Empty";
            }
            while (current != nullptr) {
                cout << "[" << current->applicationNumber << ", " << current->studentName << "]";
                if (current->next != nullptr) {
                    cout << " -> ";
                }
                current = current->next;
            }
            cout << "\n";
        }
    }
};

int main() {
    AdmissionHashTable table;

    int applicationNumbers[] = {27, 37, 17, 42, 52, 62, 34, 44, 54, 24};
    string studentNames[] = {"Ali", "Sara", "Ahmed", "Hina", "Zain",
                             "Ayesha", "Usman", "Fatima", "Hamza", "Maryam"};

    cout << "--- Inserting records ---\n";
    for (int i = 0; i < 10; i++) {
        table.insertRecord(applicationNumbers[i], studentNames[i]);
    }

    cout << "\n--- Searching 62 and 72 ---\n";
    table.searchRecord(62);
    table.searchRecord(72);

    cout << "\n--- Removing 27 and 54 ---\n";
    table.removeRecord(27);
    table.removeRecord(54);

    cout << "\n--- Registering 47 (Daniyal) ---\n";
    table.insertRecord(47, "Daniyal");

    cout << "\n--- Searching 37, 54 and 47 ---\n";
    table.searchRecord(37);
    table.searchRecord(54);
    table.searchRecord(47);

    cout << "\n--- Final hash table ---\n";
    table.displayTable();

    return 0;
}
