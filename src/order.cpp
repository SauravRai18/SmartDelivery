#include "order.h"

Order::Order(int id) {
    orderId = id;
    status = PLACED;
}

string Order::getStatusString() {
    if (status == PLACED) return "PLACED";
    if (status == ASSIGNED) return "ASSIGNED";
    if (status == PICKED) return "PICKED";
    return "DELIVERED";
}
