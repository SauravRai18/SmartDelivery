#ifndef DELIVERYPARTNER_H
#define DELIVERYPARTNER_H

class DeliveryPartner {
public:
    int id;
    bool available; // true if free

    DeliveryPartner(int i) {
        id = i;
        available = true;
    }
};

#endif
