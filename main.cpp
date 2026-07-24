#include "Menu.h"

int main() {
    ContactList cl;

    showWelcome();

    int choice;
    do {
        showMainMenu();
        cin >> choice;

        switch (choice) {
            case 1: doAddContact(cl);    break;
            case 2: doDeleteContact(cl); break;
            case 3: doDisplayAll(cl);    break;
            case 4: doSearchMenu(cl);    break;
            case 5: doUpdateContact(cl); break;
            case 6: doCountContacts(cl); break;
            case 7: doClearAll(cl);      break;
            case 8: doCheckEmpty(cl);    break;
            case 9: doFavoritesMenu(cl); break;
            case 0:
                cout << "\nGoodbye!\n\n";
                break;
            default:
                cout << "\nInvalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
