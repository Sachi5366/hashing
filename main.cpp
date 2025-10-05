#include <iostream>
using namespace std;

#define TABLE_SIZE 10

class HashTable {
private:
    int* table;

public:
    HashTable() {
        table = new int[TABLE_SIZE];
        for (int i = 0; i < TABLE_SIZE; i++)
            table[i] = -1;  // -1 indicates an empty slot
    }

    // Simple hash function
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    // Insert a key using linear probing
    void insert(int key) {
        int index = hashFunction(key);
        int originalIndex = index;

        while (table[index] != -1) {
            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex) {
                cout << "Hash table is full. Cannot insert " << key << endl;
                return;
            }
        }

        table[index] = key;
        cout << "Inserted " << key << " at index " << index << endl;
    }

    // Search for a key
    bool search(int key) {
        int index = hashFunction(key);
        int originalIndex = index;

        while (table[index] != -1) {
            if (table[index] == key)
                return true;

            index = (index + 1) % TABLE_SIZE;
            if (index == originalIndex)
                break;
        }
        return false;
    }

    // Display the hash table
    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "[" << i << "]: ";
            if (table[i] != -1)
                cout << table[i] << endl;
            else
                cout << "Empty\n";
        }
    }

    ~HashTable() {
        delete[] table;
    }
};

int main() {
    HashTable ht;

    ht.insert(5);
    ht.insert(15);
    ht.insert(25);
    ht.insert(35);
    ht.insert(7);

    ht.display();

    int key;
    cout << "\nEnter key to search: ";
    cin >> key;

    if (ht.search(key))
        cout << key << " is found in the hash table.\n";
    else
        cout << key << " is not found in the hash table.\n";

    return 0;
}
