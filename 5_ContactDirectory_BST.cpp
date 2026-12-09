
#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    string phone;
    Node* left;
    Node* right;
};

// Create new contact
Node* createNode(string name, string phone) {
    Node* newNode = new Node();

    newNode->name = name;
    newNode->phone = phone;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Insert contact
Node* insert(Node* root, string name, string phone) {
    if (root == NULL) {
        return createNode(name, phone);
    }

    if (name < root->name) {
        root->left = insert(root->left, name, phone);
    }
    else if (name > root->name) {
        root->right = insert(root->right, name, phone);
    }
    else {
        cout << "Contact already exists\n";
    }

    return root;
}

// Search contact
Node* search(Node* root, string name) {
    if (root == NULL || root->name == name) {
        return root;
    }

    if (name < root->name) {
        return search(root->left, name);
    }

    return search(root->right, name);
}

// Find minimum node
Node* findMin(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

// Delete contact
Node* deleteNode(Node* root, string name) {
    if (root == NULL) {
        return NULL;
    }

    if (name < root->name) {
        root->left = deleteNode(root->left, name);
    }
    else if (name > root->name) {
        root->right = deleteNode(root->right, name);
    }
    else {
        // No left child
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // No right child
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Two children
        Node* temp = findMin(root->right);

        root->name = temp->name;
        root->phone = temp->phone;

        root->right = deleteNode(root->right, temp->name);
    }

    return root;
}

// Display alphabetically
void inorder(Node* root) {
    if (root == NULL) {
        return;
    }

    inorder(root->left);

    cout << "Name: " << root->name
         << " | Phone: " << root->phone << endl;

    inorder(root->right);
}

int main() {
    Node* root = NULL;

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
                cout << "Enter name: ";
                getline(cin >> ws, name);

                cout << "Enter phone number: ";
                cin >> phone;

                root = insert(root, name, phone);
                break;

            case 2:
                cout << "Enter name to search: ";
                getline(cin >> ws, name);

                {
                    Node* result = search(root, name);

                    if (result != NULL) {
                        cout << "Contact Found!\n";
                        cout << "Name: " << result->name << endl;
                        cout << "Phone: " << result->phone << endl;
                    }
                    else {
                        cout << "Contact not found\n";
                    }
                }
                break;

            case 3:
                cout << "Enter name to delete: ";
                getline(cin >> ws, name);

                if (search(root, name) != NULL) {
                    root = deleteNode(root, name);
                    cout << "Contact deleted successfully\n";
                }
                else {
                    cout << "Contact not found\n";
                }
                break;

            case 4:
                if (root == NULL) {
                    cout << "Directory is empty\n";
                }
                else {
                    cout << "\nContacts in Alphabetical Order:\n";
                    inorder(root);
                }
                break;

            case 5:
                cout << "Exiting Contact Directory\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}
