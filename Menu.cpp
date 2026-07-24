#include "Menu.h"
#include <iostream>
#include <limits>
using namespace std;


void showWelcome() {
    cout << "\nContact List App\n";
    cout << "================\n\n";
}

void showMainMenu() {
    cout << "\nMAIN MENU\n";
    cout << "1. Add Contact\n";
    cout << "2. Delete Contact\n";
    cout << "3. Display All Contacts\n";
    cout << "4. Search Contacts\n";
    cout << "5. Update Contact\n";
    cout << "6. Count Contacts\n";
    cout << "7. Clear All Contacts\n";
    cout << "8. Check if Empty\n";
    cout << "9. Favorites\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

void showSearchMenu() {
    cout << "\nSEARCH MENU\n";
    cout << "1. Search by Name\n";
    cout << "2. Search by Phone\n";
    cout << "3. Search by Email\n";
    cout << "0. Back\n";
    cout << "Choice: ";
}

void showFavoritesMenu() {
    cout << "\nFAVORITES MENU\n";
    cout << "1. Display Favorites\n";
    cout << "2. Add to Favorites\n";
    cout << "3. Remove from Favorites\n";
    cout << "0. Back\n";
    cout << "Choice: ";
}

void doAddContact(ContactList &cl) {
    cout << "\nADD CONTACT\n";
    string name, email, pn1, pn2;

    cout << "Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Email: ";
    getline(cin, email);

    cout << "Phone 1: ";
    getline(cin, pn1);

    cout << "Phone 2 (0 to skip): ";
    getline(cin, pn2);
    if (pn2 == "0") pn2 = "";

    cl.addContact(name, email, pn1, pn2);
    cout << "\n\n";
}

void doDeleteContact(ContactList &cl) {
    cout << "\nDELETE CONTACT\n";
    string name;
    cout << "Name to delete: ";
    cin.ignore();
    getline(cin, name);

    cout << "Are you sure? (y/n): ";
    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y')
        cl.deleteContact(name);
    else
        cout << "Cancelled.\n";
    cout << "\n\n";
}

void doDisplayAll(ContactList &cl) {
    cout << "\nALL CONTACTS\n";
    cl.displayAll();
    cout << "\n\n";
}

void doUpdateContact(ContactList &cl) {
    cout << "\nUPDATE CONTACT\n";
    string name;
    cout << "Name to update: ";
    cin.ignore();
    getline(cin, name);
    cl.updateContact(name);
    cout << "\n\n";
}

void doCountContacts(ContactList &cl) {
    cout << "\nCONTACT COUNT\n";
    cl.displayCount();
    cout << "\n\n";
}

void doClearAll(ContactList &cl) {
    cout << "\nCLEAR ALL CONTACTS\n";
    cout << "Delete everything? (y/n): ";
    char confirm;
    cin >> confirm;
    if (confirm == 'y' || confirm == 'Y')
        cl.clearAll();
    else
        cout << "Cancelled.\n";
    cout << "\n\n";
}

void doCheckEmpty(ContactList &cl) {
    cout << "\nCHECK EMPTY\n";
    if (cl.isEmpty())
        cout << "List is empty.\n";
    else
        cout << "List is not empty.\n";
    cout << "\n\n";
}

void doSearchMenu(ContactList &cl) {
    int choice;
    do {
        showSearchMenu();
        cin >> choice;
        switch(choice) {
            case 1: {
                string name;
                cout << "Enter name: ";
                cin.ignore();
                getline(cin, name);
                cl.searchByName(name);
                break;
            }
            case 2: {
                string phone;
                cout << "Enter phone: ";
                cin.ignore();
                getline(cin, phone);
                cl.searchByPhone(phone);
                break;
            }
            case 3: {
                string email;
                cout << "Enter email: ";
                cin.ignore();
                getline(cin, email);
                cl.searchByEmail(email);
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid.\n";
        }
        if (choice != 0) cout << "\n\n";
    } while(choice != 0);
}

void doFavoritesMenu(ContactList &cl) {
    int choice;
    do {
        showFavoritesMenu();
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "\nFAVORITES\n";
                cl.displayFavorites();
                break;
            case 2: {
                string name;
                cout << "Name to add to favorites: ";
                cin.ignore();
                getline(cin, name);
                cl.addToFavorites(name);
                break;
            }
            case 3: {
                string name;
                cout << "Name to remove from favorites: ";
                cin.ignore();
                getline(cin, name);
                cl.removeFromFavorites(name);
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid.\n";
        }
        if (choice != 0) cout << "\n\n";
    } while(choice != 0);
}
