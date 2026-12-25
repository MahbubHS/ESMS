#include "csv_handler.h"
#include "data_structures.h"
#include "menu.h"
#include <iostream>

using namespace std;

// Load data, run the menus, save and clean up
int main() {
    try { loadAll(); }
    catch (const exception& e) {
        cout << "Could not load data: " << e.what() << "\nFix the file and start again. Nothing was changed.\n";
        return 1;
    }
    runMainMenu();
    saveAll();
    clearEventIdList();
    cout << "Thank you for using the Event Schedule Management System.\n";
    return 0;
}
