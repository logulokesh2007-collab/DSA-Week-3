#include <iostream>
using namespace std;

const int SIZE = 10;
const int MAX = 100;

int head[SIZE];
int keys[MAX], values[MAX], nextNode[MAX];
int countNodes = 0;

int hashFunction(int key) {
    return (key % SIZE + SIZE) % SIZE;
}

void initialize() {
    for (int i = 0; i < SIZE; i++)
        head[i] = -1;
}

void insert(int key, int value) {
    int index = hashFunction(key);

    int current = head[index];

    while (current != -1) {
        if (keys[current] == key) {
            values[current] = value;
            return;
        }
        current = nextNode[current];
    }

    if (countNodes == MAX) {
        cout << "HashMap is full\n";
        return;
    }

    keys[countNodes] = key;
    values[countNodes] = value;
    nextNode[countNodes] = head[index];
    head[index] = countNodes;

    countNodes++;
}

void search(int key) {
    int index = hashFunction(key);
    int current = head[index];

    while (current != -1) {
        if (keys[current] == key) {
            cout << "Value found: "
                 << values[current] << endl;
            return;
        }
        current = nextNode[current];
    }

    cout << "Key not found\n";
}

void display() {
    cout << "\nHashMap:\n";

    for (int i = 0; i < SIZE; i++) {
        cout << i << " : ";

        int current = head[i];

        while (current != -1) {
            cout << "(" << keys[current]
                 << "," << values[current] << ") ";

            current = nextNode[current];
        }

        cout << endl;
    }
}

int main() {
    initialize();

    insert(10, 100);
    insert(20, 200);
    insert(15, 150);
    insert(25, 250);

    display();

    cout << "\nSearching key 20:\n";
    search(20);

    return 0;
}