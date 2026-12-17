#include <iostream>
using namespace std;

const int SIZE = 10;

int table[SIZE];
bool occupied[SIZE] = {false};

int hashFunction(int key) {
    return (key % SIZE + SIZE) % SIZE;
}

void insert(int key) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int newIndex = (index + i) % SIZE;

        if (!occupied[newIndex]) {
            table[newIndex] = key;
            occupied[newIndex] = true;

            cout << key << " inserted at index "
                 << newIndex << endl;
            return;
        }

        if (table[newIndex] == key) {
            cout << "Duplicate key: " << key << endl;
            return;
        }
    }

    cout << "Hash table is full\n";
}

void display() {
    cout << "\nHash Table:\n";

    for (int i = 0; i < SIZE; i++) {
        cout << "Index " << i << " : ";

        if (occupied[i])
            cout << table[i];
        else
            cout << "Empty";

        cout << endl;
    }
}

int main() {
    insert(10);
    insert(20);
    insert(30);
    insert(25);
    insert(15);

    display();

    return 0;
}