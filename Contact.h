#ifndef CONTACT_H_INCLUDED
#define CONTACT_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

class Contact {
private:
    string name;
    string email;
    string phoneNumber1;
    string phoneNumber2;
    bool isFavorite;

public:
    Contact(string n, string e = "", string pn1 = "", string pn2 = "");

    void setName(string n);
    void setPhoneNumber1(string pn1);
    void setPhoneNumber2(string pn2);
    void setEmail(string e);
    void setFavorite(bool fav);

    string getName()       const;
    string getPhoneNumber1() const;
    string getPhoneNumber2() const;
    string getEmail()      const;
    bool   getFavorite()   const;

    void displayContact() const;
    bool operator<(const Contact& other) const;
};

#endif
