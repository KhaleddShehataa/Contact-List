cmake_minimum_required(VERSION 3.22)
project(CSE333_ContactManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# ── CLI target (unchanged, no Qt) ────────────────────────────────────────────
add_executable(contact_cli
    main.cpp
    Contact.cpp
    ContactList.cpp
    Menu.cpp
)

# ── GUI target ───────────────────────────────────────────────────────────────
find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(contact_gui WIN32    # WIN32 suppresses the console window
    gui/GuiMain.cpp
    gui/MainWindow.cpp
    gui/MainWindow.h
    gui/ContactManager.cpp
    gui/ContactManager.h
    # Include the shared data files (no main.cpp / Menu.cpp)
    Contact.cpp
    ContactList.cpp
)

target_include_directories(contact_gui PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(contact_gui PRIVATE Qt6::Widgets)