# Contact List Application
# CSE333 – Data Structures and Algorithms | Group Project – Spring 2026 | Team 19

---

## Group Members

| Name                   | ID      |
| Khaled Mohamed Hussein | 2301037 |
| Hussein Mohamed Hussein| 2301036 |
| Mohamed ismail mohamed | 2300532 |
| Mohamed Ahmed Amin     | 2300261 |
| Omar Saeed Mohamed     | 2300241 |


---

## Project Description

A command-line Contact Management System written in C++. The application allows users to store, search, update, and delete personal contact records including names, phone numbers, and email addresses. Contacts are kept in alphabetical order at all times, and data is automatically saved to disk so records persist across program runs.

---

## Data Structure Used

**`std::list<Contact>` — Doubly Linked List**

We chose a doubly linked list (`std::list`) as the core data structure for the following reasons:

- **Efficient insertion and deletion:** Adding or removing a contact at any position is O(1) once the position is found, with no need to shift elements as a vector would require.
- **Sorted ordering:** The list is maintained in alphabetical order by name at all times. New contacts are inserted at the correct sorted position using linear traversal (O(n)), and the built-in `list::sort()` is called after any name update.
- **Sequential access fits our usage:** All core operations (search, display, filter favorites) scan the list linearly, which is the natural access pattern for a linked list and does not require random access.

A `Contact` class is used as the element type, storing name, email, two phone numbers, and a favorite flag.

---

## How to Compile

Make sure you have a C++17-compatible compiler (e.g., `g++`).

```bash
g++ -std=c++17 Contact.cpp ContactList.cpp Menu.cpp main.cpp -o contact_app
```

---

## How to Run

```bash
./contact_app
```

> The program reads and writes to a file called `contacts.dat` in the **same directory** you run it from. Make sure the file exists (it can be empty) or the program will create it automatically on first save.

---

## Implemented Features

1. **Add Contact** — Add a new contact with name, email, and up to two phone numbers. Validates that name is non-empty and that name, phone, and email are unique across existing contacts.

2. **Delete Contact** — Remove a contact by name with a confirmation prompt before deletion.

3. **Search Contacts** — Find a contact by:
   - Name (exact match)
   - Phone number (checks both Phone 1 and Phone 2)
   - Email address

4. **Update Contact** — Modify an existing contact's name, phone 1, phone 2, or email. Duplicate checks are applied on update as well.

5. **Display All Contacts** — Show all contacts in alphabetical order by name.

6. **Favorites Management** — Mark contacts as favorites, view the favorites list, and remove the favorite flag.

7. **Contact Count** — Display the total number of contacts and how many are marked as favorites.

8. **Clear All Contacts** — Delete every contact with a confirmation prompt.

9. **Check if Empty** — Report whether the contact list is currently empty.

10. **Data Persistence** — All changes are automatically saved to `contacts.dat` and reloaded on the next launch, so no data is lost between sessions.

---

## Project File Structure

```
.
├── main.cpp          # Entry point; main menu loop
├── Contact.h         # Contact class declaration
├── Contact.cpp       # Contact class implementation
├── ContactList.h     # ContactList class declaration
├── ContactList.cpp   # ContactList logic (add, delete, search, update, file I/O)
├── Menu.h            # Menu function declarations
├── Menu.cpp          # Menu display and user interaction handlers
├── contacts.dat      # Data file (auto-created; stores all contacts)
└── README.md         # This file
```

---

## AI Usage Declaration

**Tools used:** ChatGPT, Claude (Anthropic)

**What AI was used for:**
- Brainstorming the class structure (Contact vs. ContactList separation)
- Suggesting the use of `std::list` and explaining its trade-offs vs. `std::vector`
- Generating initial drafts of the file I/O (save/load) logic
- Helping write and format this README

**What we modified or rejected:**
- The AI initially suggested using `std::map` (keyed by name) for O(log n) search. We rejected this because it does not directly support searching by phone or email, and a linked list better demonstrates course material on sequential data structures.
- The AI-generated file I/O used `boost::filesystem` which is not available in our environment. We rewrote it using standard `<fstream>` and `<sstream>`.
- The AI generated a single-file implementation. We restructured it into separate `.h` / `.cpp` files for better organization.

**Example where AI output was not suitable:**
When asked to implement sorted insertion, the AI suggested using `std::lower_bound`. However, `std::lower_bound` with a random-access iterator does not work efficiently on `std::list` (which only has bidirectional iterators). We replaced it with a manual linear scan to find the correct insertion position, which is the correct approach for a linked list.

**What the group implemented and understands themselves:**
- The full `ContactList` logic including duplicate validation, sorted insertion, and update re-sorting
- The menu system and all user interaction flows
- The `cin`-based input handling and the separation of responsibilities between `Menu.cpp` and `ContactList.cpp`
- The pipe-delimited file format for `contacts.dat` and the load/save cycle
