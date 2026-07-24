#include "ContactList.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

ContactList::ContactList() {
    loadFromFile();
}

void ContactList::saveToFile() const {
    ofstream out(DATA_FILE);
    if (!out) return;
    for (const Contact& c : contacts) {
        out << c.getName() << "|"
            << c.getEmail() << "|"
            << c.getPhoneNumber1() << "|"
            << c.getPhoneNumber2() << "|"
            << (c.getFavorite() ? "1" : "0") << "\n";
    }
}

void ContactList::loadFromFile() {
    contacts.clear();
    ifstream in(DATA_FILE);
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, email, pn1, pn2, favStr;
        if (getline(ss, name, '|') &&
            getline(ss, email, '|') &&
            getline(ss, pn1, '|') &&
            getline(ss, pn2, '|') &&
            getline(ss, favStr)) {
            Contact c(name, email, pn1, pn2);
            c.setFavorite(favStr == "1");
            contacts.push_back(c);
        }
    }
    contacts.sort();
}

list<Contact>::iterator ContactList::findByName(const string& name) {
    for (auto it = contacts.begin(); it != contacts.end(); ++it)
        if (it->getName() == name) return it;
    return contacts.end();
}

list<Contact>::iterator ContactList::findByPhone(const string& phone) {
    if (phone.empty()) return contacts.end();
    for (auto it = contacts.begin(); it != contacts.end(); ++it)
        if (it->getPhoneNumber1() == phone || it->getPhoneNumber2() == phone)
            return it;
    return contacts.end();
}

list<Contact>::iterator ContactList::findByEmail(const string& email) {
    if (email.empty()) return contacts.end();
    for (auto it = contacts.begin(); it != contacts.end(); ++it)
        if (it->getEmail() == email) return it;
    return contacts.end();
}

bool ContactList::addContact(const string& name, const string& email, const string& pn1, const string& pn2) {
    if (name.empty()) {
        cout << "Name cannot be empty.\n";
        return false;
    }
    if (findByName(name) != contacts.end()) {
        cout << "A contact with name \"" << name << "\" already exists.\n";
        return false;
    }
    if (findByPhone(pn1) != contacts.end()) {
        cout << "Phone " << pn1 << " is already used.\n";
        return false;
    }
    if (!pn2.empty() && findByPhone(pn2) != contacts.end()) {
        cout << "Phone " << pn2 << " is already used.\n";
        return false;
    }
    if (!email.empty() && findByEmail(email) != contacts.end()) {
        cout << "Email " << email << " is already used.\n";
        return false;
    }
    Contact newContact(name, email, pn1, pn2);
    auto it = contacts.begin();
    while (it != contacts.end() && !(name < it->getName())) ++it;
    contacts.insert(it, newContact);
    saveToFile();
    cout << "Contact added.\n";
    return true;
}

bool ContactList::addToFavorites(const string& name) {
    auto it = findByName(name);
    if (it == contacts.end()) {
        cout << "Contact not found.\n";
        return false;
    }
    if (it->getFavorite()) {
        cout << name << " is already favorite.\n";
        return false;
    }
    it->setFavorite(true);
    saveToFile();
    cout << name << " added to favorites.\n";
    return true;
}

bool ContactList::deleteContact(const string& name) {
    auto it = findByName(name);
    if (it == contacts.end()) {
        cout << "Contact not found.\n";
        return false;
    }
    contacts.erase(it);
    saveToFile();
    cout << "Contact deleted.\n";
    return true;
}

bool ContactList::removeFromFavorites(const string& name) {
    auto it = findByName(name);
    if (it == contacts.end()) {
        cout << "Contact not found.\n";
        return false;
    }
    if (!it->getFavorite()) {
        cout << name << " is not in favorites.\n";
        return false;
    }
    it->setFavorite(false);
    saveToFile();
    cout << name << " removed from favorites.\n";
    return true;
}

void ContactList::clearAll() {
    if (contacts.empty()) {
        cout << "Already empty.\n";
        return;
    }
    contacts.clear();
    saveToFile();
    cout << "All contacts cleared.\n";
}


void ContactList::searchByName(const string& name) const {
    for (const auto& c : contacts) {
        if (c.getName() == name) {
            c.displayContact();
            return;
        }
    }
    cout << "No contact with name: " << name << "\n";
}

void ContactList::searchByPhone(const string& phone) const {
    for (const auto& c : contacts) {
        if (c.getPhoneNumber1() == phone || c.getPhoneNumber2() == phone) {
            c.displayContact();
            return;
        }
    }
    cout << "No contact with phone: " << phone << "\n";
}

void ContactList::searchByEmail(const string& email) const {
    for (const auto& c : contacts) {
        if (c.getEmail() == email) {
            c.displayContact();
            return;
        }
    }
    cout << "No contact with email: " << email << "\n";
}

void ContactList::displayAll() const {
    if (contacts.empty()) {
        cout << "No contacts.\n";
        return;
    }
    cout << "\nAll Contacts:\n";
    for (const auto& c : contacts) {
        c.displayContact();
        cout << "------\n";
    }
}

void ContactList::displayFavorites() const {
    bool found = false;
    cout << "\nFavorites:\n";
    for (const auto& c : contacts)
        if (c.getFavorite()) { c.displayContact(); cout << "------\n"; found = true; }
    if (!found) cout << "No favorites.\n";
}

void ContactList::displayCount() const {
    int favCount = 0;
    for (const auto& c : contacts)
        if (c.getFavorite()) favCount++;
    cout << "Total contacts: " << contacts.size() << "\n";
    cout << "Total favorites: " << favCount << "\n";
}

bool ContactList::updateContact(const string& name) {
    auto it = findByName(name);
    if (it == contacts.end()) {
        cout << "Contact not found.\n";
        return false;
    }
    cout << "Update:\n1. Name\n2. Phone1\n3. Phone2\n4. Email\nChoice: ";
    int choice;
    cin >> choice;
    cin.ignore();

    string newVal;
    switch (choice) {
        case 1: {  // Name
            cout << "New Name: ";
            getline(cin, newVal);
            if (newVal.empty()) {
                cout << "Name cannot be empty.\n";
                return false;
            }
            if (newVal == name) {
                cout << "Same name, no change.\n";
                return false;
            }
            if (findByName(newVal) != contacts.end()) {
                cout << "Name already exists.\n";
                return false;
            }
            it->setName(newVal);
            contacts.sort();  // keep list sorted by name
            saveToFile();
            cout << "Contact updated.\n";
            return true;
        }
        case 2: {
            cout << "New Phone1: ";
            getline(cin, newVal);
            if (newVal != it->getPhoneNumber1() && findByPhone(newVal) != contacts.end()) {
                cout << "Phone already used.\n";
                return false;
            }
            it->setPhoneNumber1(newVal);
            break;
        }
        case 3: {
            cout << "New Phone2: ";
            getline(cin, newVal);
            if (!newVal.empty() && newVal != it->getPhoneNumber2() && findByPhone(newVal) != contacts.end()) {
                cout << "Phone already used.\n";
                return false;
            }
            it->setPhoneNumber2(newVal);
            break;
        }
        case 4: {
            cout << "New Email: ";
            getline(cin, newVal);
            if (!newVal.empty() && newVal != it->getEmail() && findByEmail(newVal) != contacts.end()) {
                cout << "Email already used.\n";
                return false;
            }
            it->setEmail(newVal);
            break;
        }
        default:
            cout << "Invalid choice.\n";
            return false;
    }
    saveToFile();
    cout << "Contact updated.\n";
    return true;
}

bool ContactList::isEmpty() const {
    return contacts.empty();
}
