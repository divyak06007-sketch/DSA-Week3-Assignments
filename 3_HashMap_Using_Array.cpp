
#include <iostream>
using namespace std;

#define SIZE 10

int keys[SIZE];
int values[SIZE];
bool occupied[SIZE] = {false};

// Insert key and value
void insert(int key, int value) {
    int index = key % SIZE;

    if (occupied[index]) {
        cout << "Collision occurred at index " << index << endl;
        return;
    }

    keys[index] = key;
    values[index] = value;
    occupied[index] = true;

    cout << "Inserted successfully\n";
}

// Search key
void search(int key) {
    int index = key % SIZE;

    if (occupied[index] && keys[index] == key) {
        cout << "Key found: " << key
             << ", Value: " << values[index] << endl;
    }
    else {
        cout << "Key not found\n";
    }
}

// Display HashMap
void display() {
    cout << "\nHashMap:\n";

    for (int i = 0; i < SIZE; i++) {
        if (occupied[i]) {
            cout << i << " -> "
                 << keys[i] << " : " << values[i] << endl;
        }
        else {
            cout << i << " -> Empty\n";
        }
    }
}

int main() {
    insert(12, 100);
    insert(25, 200);
    insert(34, 300);

    search(25);

    display();

    return 0;
}
