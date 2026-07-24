#include "Contact.h"

Contact::Contact(string n, string e, string pn1, string pn2)
    : name(n), email(e), phoneNumber1(pn1), phoneNumber2(pn2), isFavorite(false) {}

void Contact::setName(string n)         { name = n; }
void Contact::setEmail(string e)        { email = e; }
void Contact::setPhoneNumber1(string pn1) { phoneNumber1 = pn1; }
void Contact::setPhoneNumber2(string pn2) { phoneNumber2 = pn2; }
void Contact::setFavorite(bool fav)     { isFavorite = fav; }

string Contact::getName()        const { return name; }
string Contact::getEmail()       const { return email; }
string Contact::getPhoneNumber1() const { return phoneNumber1; }
string Contact::getPhoneNumber2() const { return phoneNumber2; }
bool   Contact::getFavorite()    const { return isFavorite; }

void Contact::displayContact() const {
    cout << "Name         : " << name         << "\n";
    cout << "Email        : " << email        << "\n";
    cout << "Phone 1      : " << phoneNumber1 << "\n";
    cout << "Phone 2      : " << phoneNumber2 << "\n";
    cout << "Favorite     : " << (isFavorite ? "Yes" : "No") << "\n";
}

bool Contact::operator<(const Contact& other) const {
    return name < other.name;
}
