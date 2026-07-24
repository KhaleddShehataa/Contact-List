#ifndef CONTACTLIST_H_INCLUDED
#define CONTACTLIST_H_INCLUDED

#include "Contact.h"
#include <list>
#include <string>
using namespace std;

class ContactList {
private:
    list<Contact> contacts;
    const string DATA_FILE = "contacts.dat";

    list<Contact>::iterator findByName(const string& name);
    list<Contact>::iterator findByPhone(const string& phone);
    list<Contact>::iterator findByEmail(const string& email);

    void saveToFile() const;
    void loadFromFile();

public:
    ContactList();

    bool addContact(const string& name, const string& email,
                    const string& pn1, const string& pn2);
    bool addToFavorites(const string& name);
    bool deleteContact(const string& name);
    bool removeFromFavorites(const string& name);
    void clearAll();

    void searchByName(const string& name) const;
    void searchByPhone(const string& phone) const;
    void searchByEmail(const string& email) const;

    void displayAll() const;
    void displayFavorites() const;
    void displayCount() const;

    bool updateContact(const string& name);
    bool isEmpty() const;
};

#endif
