#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include "ContactList.h"

void showWelcome();
void showMainMenu();
void showSearchMenu();
void showFavoritesMenu();

void doAddContact(ContactList &cl);
void doDeleteContact(ContactList &cl);
void doDisplayAll(ContactList &cl);
void doUpdateContact(ContactList &cl);
void doCountContacts(ContactList &cl);
void doClearAll(ContactList &cl);
void doCheckEmpty(ContactList &cl);
void doSearchMenu(ContactList &cl);
void doFavoritesMenu(ContactList &cl);

#endif
