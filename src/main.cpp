#include <iostream>
#include <thread>
#include <chrono>
#include <queue>
#include <vector>
#include <cstdlib>
#include <string>
#include <mutex>   // ✅ add this
using namespace std;
using namespace std::chrono;


// ======================
// Login & Store UI
// ======================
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
    cout << "\n";
}

// ======================
// Order & Delivery Classes
// ======================
enum OrderStatus { PLACED, ASSIGNED, PICKED, DELIVERED };

class Order {
public:
    int orderId;
    OrderStatus status;

    Order(int id) {
        orderId = id;
        status = PLACED;
    }

    string getStatusString() {
        if (status == PLACED) return "PLACED";
        if (status == ASSIGNED) return "ASSIGNED";
        if (status == PICKED) return "PICKED";
        return "DELIVERED";
    }
};

class DeliveryPartner {
public:
    int id;
    bool available;
    DeliveryPartner(int i) {
        id = i;
        available = true;
    }
};

class DeliveryManager {
private:
    mutex mtx;
public:
    void processOrder(Order &order, DeliveryPartner &partner) {
        lock_guard<mutex> lock(mtx);

        cout << "📦 Order " << order.orderId << " assigned to Partner " << partner.id << endl;
        partner.available = false;
        order.status = ASSIGNED;

        int delay = rand() % 3 + 1;
        this_thread::sleep_for(seconds(delay));

        order.status = PICKED;
        cout << "🍽️ Order " << order.orderId << " picked by Partner " << partner.id << endl;

        delay = rand() % 3 + 1;
        this_thread::sleep_for(seconds(delay));

        order.status = DELIVERED;
        cout << "✅ Order " << order.orderId << " delivered by Partner " << partner.id << endl;

        partner.available = true;
    }

    void assignOrders(queue<Order*> &orders, vector<DeliveryPartner*> &partners) {
        vector<thread> threads;

        while (!orders.empty()) {
            for (auto &partner : partners) {
                if (orders.empty()) break;

                if (partner->available) {
                    Order *order = orders.front();
                    orders.pop();

                    threads.push_back(thread(&DeliveryManager::processOrder, this, ref(*order), ref(*partner)));
                }
            }
            this_thread::sleep_for(milliseconds(100));
        }

        for (auto &t : threads)
            if (t.joinable()) t.join();
    }
};

// ======================
// Main Function
// ======================
int main() {
    srand(time(0));

    // ----------------------
    // Login
    // ----------------------
    while(!login());

    // ----------------------
    // Store Map & Menu
    // ----------------------
    showStoreMap();

    // ----------------------
    // Create Orders
    // ----------------------
    queue<Order*> orders;
    for (int i = 101; i <= 110; ++i) {
        orders.push(new Order(i));
    }

    // ----------------------
    // Create Delivery Partners
    // ----------------------
    vector<DeliveryPartner*> partners;
    for (int i = 1; i <= 3; ++i) {
        partners.push_back(new DeliveryPartner(i));
    }

    // ----------------------
    // Manager assigns orders
    // ----------------------
    DeliveryManager manager;
    manager.assignOrders(orders, partners);

    cout << "\n🎉 All orders processed successfully!\n";

    // Cleanup
    while (!orders.empty()) {
        delete orders.front();
        orders.pop();
    }

    for (auto p : partners) delete p;

    return 0;
}
