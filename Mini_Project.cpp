#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    string phone;
    Node* left;
    Node* right;
};

Node* createNode(string name, string phone) {
    Node* newNode = new Node();

    newNode->name = name;
    newNode->phone = phone;
    newNode->left = nullptr;
    newNode->right = nullptr;

    return newNode;
}

// Insert contact
Node* insert(Node* root, string name, string phone) {
    if (root == nullptr)
        return createNode(name, phone);

    if (name < root->name)
        root->left = insert(root->left, name, phone);

    else if (name > root->name)
        root->right = insert(root->right, name, phone);

    else
        root->phone = phone;

    return root;
}

// Search contact
void search(Node* root, string name) {
    if (root == nullptr) {
        cout << "Contact not found\n";
        return;
    }

    if (name == root->name) {
        cout << "Name: " << root->name << endl;
        cout << "Phone: " << root->phone << endl;
    }
    else if (name < root->name) {
        search(root->left, name);
    }
    else {
        search(root->right, name);
    }
}

// Find minimum node
Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;

    return root;
}

// Delete contact
Node* deleteContact(Node* root, string name) {
    if (root == nullptr)
        return root;

    if (name < root->name) {
        root->left = deleteContact(root->left, name);
    }
    else if (name > root->name) {
        root->right = deleteContact(root->right, name);
    }
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->name = temp->name;
        root->phone = temp->phone;

        root->right = deleteContact(
            root->right, temp->name
        );
    }

    return root;
}

// Display contacts alphabetically
void inorder(Node* root) {
    if (root != nullptr) {
        inorder(root->left);

        cout << "Name: " << root->name
             << " | Phone: " << root->phone << endl;

        inorder(root->right);
    }
}

int main() {
    Node* root = nullptr;

    int choice;
    string name, phone;

    do {
        cout << "\n--- CONTACT DIRECTORY ---\n";
        cout << "1. Insert Contact\n";
        cout << "2. Search Contact\n";
        cout << "3. Delete Contact\n";
        cout << "4. Display Contacts\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter Phone: ";
            getline(cin, phone);

            root = insert(root, name, phone);
            cout << "Contact inserted successfully!\n";
            break;

        case 2:
            cout << "Enter Name to Search: ";
            cin >> ws;
            getline(cin, name);

            search(root, name);
            break;

        case 3:
            cout << "Enter Name to Delete: ";
            cin >> ws;
            getline(cin, name);

            if (root == nullptr) {
                cout << "Contact directory is empty\n";
            } else {
                root = deleteContact(root, name);
                cout << "Delete operation completed.\n";
            }
            break;

        case 4:
            cout << "\nContact List:\n";
            inorder(root);
            break;

        case 5:
            cout << "Exiting Contact Directory...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
