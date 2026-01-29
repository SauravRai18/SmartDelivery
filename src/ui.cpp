#include <iostream>
#include "ui.h"
using namespace std;

bool login() {
    string username, password;

    cout << "===== Welcome to Smart Delivery App =====\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    if (username == "user" && password == "1234") {
        cout << "✅ Login successful!\n\n";
        return true;
    } else {
        cout << "❌ Invalid credentials. Try again.\n\n";
        return false;
    }
}

void showStoreMap() {
    cout << "===== Nearby Stores =====\n";
    cout << "1. Pizza Palace 🍕\n";
    cout << "2. Burger Barn 🍔\n";
    cout << "3. Sushi Spot 🍣\n\n";

    cout << "Select a store (1-3): ";
    int choice;
    cin >> choice;

    switch(choice) {
        case 1:
            cout << "Menu: Margherita, Pepperoni, Veggie\n";
            break;
        case 2:
            cout << "Menu: Classic Burger, Cheese Burger, Veggie Burger\n";
            break;
        case 3:
            cout << "Menu: Salmon Roll, Tuna Roll, Avocado Roll\n";
            break;
        default:
            cout << "Invalid choice!\n";
    }
}
