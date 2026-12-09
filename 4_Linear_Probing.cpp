
#include <iostream>
using namespace std;

#define SIZE 10

int hashTable[SIZE];

// Initialize hash table
void initialize() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = -1;
    }
}

// Insert using linear probing
void insert(int key) {
    int index = key % SIZE;

    for (int i = 0; i < SIZE; i++) {
        int newIndex = (index + i) % SIZE;

        if (hashTable[newIndex] == -1) {
            hashTable[newIndex] = key;
            cout << key << " inserted at index "
                 << newIndex << endl;
            return;
        }
    }

    cout << "Hash table is full\n";
}

// Display hash table
void display() {
    cout << "\nHash Table:\n";

    for (int i = 0; i < SIZE; i++) {
        cout << i << " -> ";

        if (hashTable[i] == -1) {
            cout << "Empty";
        }
        else {
            cout << hashTable[i];
        }

        cout << endl;
    }
}

int main() {
    initialize();

    insert(12);
    insert(22);
    insert(32);
    insert(42);
    insert(15);

    display();

    return 0;
}
