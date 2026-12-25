#include "menu.h"
#include "auth.h"
#include "event.h"
#include "registration.h"
#include "utils.h"
#include "data_structures.h"
#include <iostream>

using namespace std;

static void studentPanel(const User& user) {
    while (true) {
        printHeader("Student Panel");
        cout << "1. All Events\n2. My Registrations\n3. Register for Event\n4. Cancel Registration\n5. Back\n";
        int choice = readInt("Choice: ", 1, 5);
        if (choice == 1) browseEvents();
        else if (choice == 2) showMyRegistrations(user.userId);
        else if (choice == 3) registerForEvent(user.userId);
        else if (choice == 4) cancelRegistration(user.userId);
        else break;
    }
}

static void eventSetterPanel(const User& user) {
    while (true) {
        printHeader("Event Setter Panel");
        cout << "1. All Events\n2. My Events\n3. Create Event\n4. Manage My Events\n5. Back\n";
        int choice = readInt("Choice: ", 1, 5);
        if (choice == 1) browseEvents();
        else if (choice == 2) browseEvents(user.userId);
        else if (choice == 3) createEvent(user.userId);
        else if (choice == 4) manageMyEvents(user.userId);
        else break;
    }
}

static void openPanels(const User& user) {
    if (user.isStudent && user.isEventSetter) {
        while (true) {
            printHeader("Select Your Role");
            cout << "1. Student Panel\n2. Event Setter Panel\n3. Logout\n";
            int choice = readInt("Choice: ", 1, 3);
            if (choice == 1) studentPanel(user);
            else if (choice == 2) eventSetterPanel(user);
            else return;
        }
    }
    if (user.isStudent) studentPanel(user);
    else if (user.isEventSetter) eventSetterPanel(user);
    else cout << "This account has no active role.\n";
}

static void signInMenu() {
    printHeader("Sign In");
    cout << "1. Student\n2. Event Setter\n3. Back\n";
    int choice = readInt("Choice: ", 1, 3);
    if (choice == 1) studentSignup();
    else if (choice == 2) eventSetterSignup();
}

void runMainMenu() {
    printHeader("Event Schedule Management System");
    while (true) {
        printHeader("Main Menu");
        cout << "1. Sign in\n2. Login\n3. Exit\n";
        int choice = readInt("Choice: ", 1, 3);
        if (choice == 1) signInMenu();
        else if (choice == 2) {
            int index = login();
            if (index != -1) openPanels(users[index]);
        } else return;
    }
}
