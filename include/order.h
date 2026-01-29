#ifndef ORDER_H
#define ORDER_H

#include <string>

class Order {
public:
    int id;
    std::string name;
    int price;
    std::string status;  // Order progress

    Order(int orderId) : id(orderId), name(""), price(0), status("Pending") {}
};

#endif
