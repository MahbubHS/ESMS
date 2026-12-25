#include "auth.h"
#include "csv_handler.h"
#include "utils.h"
#include "data_structures.h"
#include <iostream>
#include <string>

using namespace std;

static int findUserIndex(const string& id) {
    for (int i = 0; i < static_cast<int>(users.size()); ++i) if (users[i].userId == id) return i;
    return -1;
}

// Shared by all three sign-up paths
static void createAccount(const string& idPrompt, bool isStudent, bool isEventSetter, const string& success) {
    string id = readLine(idPrompt);
    if (id.empty() || findUserIndex(id) != -1) { cout << "Invalid or already registered user ID.\n"; return; }
    string name = readLine("Full name: ");
    string password = readLine("Password: ");
    if (name.empty() || password.empty()) { cout << "Name and password cannot be empty.\n"; return; }
    users.push_back({id, name, password, isStudent, isEventSetter});
    saveUsers();
    cout << success << '\n';
}

void studentSignup() {
    printHeader("Student Sign-up");
    createAccount("Student ID: ", true, false, "Student account created successfully.");
}

void eventSetterSignup() {
    printHeader("Event Setter Sign-up");
    if (readYesNo("Are you also a student? (Y/N): ")) {
        if (readYesNo("Do you already have a student account? (Y/N): ")) {
            string id = readLine("Student ID: ");
            int index = findUserIndex(id);
            if (index == -1 || !users[index].isStudent) { cout << "Student account not found.\n"; return; }
            string password = readLine("Password: ");
            if (users[index].password != password) { cout << "Incorrect password.\n"; return; }
            if (users[index].isEventSetter) { cout << "This account is already an Event Setter.\n"; return; }
            if (!readYesNo("Upgrade this account with the Event Setter role? (Y/N): ")) return;
            users[index].isEventSetter = true; saveUsers();
            cout << "Account upgraded. You can now use both panels.\n";
        } else createAccount("Student ID: ", true, true, "Dual-role account created successfully.");
    } else createAccount("User ID: ", false, true, "Event Setter account created successfully.");
}

// Returns the index of the verified user, or -1
int login() {
    printHeader("Login");
    string id = readLine("User ID / Student ID: ");
    string password = readLine("Password: ");
    int index = findUserIndex(id);
    if (index != -1 && users[index].password == password) return index;
    cout << "Invalid user ID or password.\n";
    return -1;
}
