#pragma once
#include <string>
#include <iostream>
#include "Product.h"
using namespace std;

struct Session {
    string role;       
    string accountId;
};

struct Customer {
    string id;
    string name;
    string username;
    string password;
};

struct Order {
    string id;
    string customerId;
    string productId;
    string productName;
    int unitPricePiastres;
    int quantity;
    int returnedQuantity;
    string deliveryStatus; 
};

struct productNode {
    product data;
    productNode* next;
};

class ProductList {
private:
    productNode* head = nullptr;

public:
    void addSample(const Product& p) {
        head = new productNode{p, head};
    }
    productNode* getHead() const {
        return head;
    }
};

struct customerNode {
    customer data;
    customerNode* next;
};

class AccountStore {
private:
    customerNode* customers = nullptr;

public:
    void addSampleCustomer(const Customer& c) {
        customers = new customerNode{c, customers};
    }
    const Customer* findCustomer(const string& id) const {
        customerNode* curr = customers;
        while (curr != nullptr) {
            if (curr->data.id == id) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }
};

struct orderNode {
    order data;
    orderNode* next;
};

class OrderList {
private:
    orderNode* head = nullptr;

public:
    bool simulateSaveFailure = false;

    void addSampleOrder(const Order& o) {
        head = new orderNode{o, head};
    }
    orderNode* getHead() const {
        return head;
    }

    Order* findOrder(const string& id) {
        orderNode* curr = head;
        while (curr != nullptr) {
            if (curr->data.id == id) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }
    
    const Order* findOrder(const string& id) const {
        orderNode* curr = head;
        while (curr != nullptr) {
            if (curr->data.id == id) {
                return &(curr->data);
            }
            curr = curr->next;
        }
        return nullptr;
    }

    bool setDeliveryStatus(const string& id, const string& status) {
        Order* o = findOrder(id);
        if (o == nullptr) return false;
        o->deliveryStatus = status;
        return true;
    }

    bool saveOrders() const {
        return !simulateSaveFailure;
    }
};

class DeliveryReports {
public:
    bool updateDeliveryStatus(const Session& session, const string& orderId,
                              const string& status, OrderList& orders);

    bool displayDeliveryStatus(const Session& session, const string& orderId,
                               const OrderList& orders) const;

    void lowStockReport(int threshold, const ProductList& inventory) const;

    bool customerOrderCount(const string& customerId, const AccountStore& accounts,
                            const OrderList& orders, int& count) const;
};

bool DeliveryReports::updateDeliveryStatus(const Session& session, const string& orderId,
                                           const string& status, OrderList& orders) {
    if (session.role != "admin") {
        cout << "access denied, only administrators can update delivery status\n";
        return false;
    }

    if (status != "pending" && status != "delivered") {
        cout << "invalid delivery status, must be 'pending' or 'delivered'\n";
        return false;
    }

    Order* targetOrder = orders.findOrder(orderId);
    if (targetOrder == nullptr) {
        cout << "order " << orderId << " not found\n";
        return false;
    }

    string previousStatus = targetOrder->deliveryStatus;

    if (!orders.setDeliveryStatus(orderId, status)) {
        cout << "failed to update delivery status in memory\n";
        return false;
    }

    if (!orders.saveOrders()) {
        orders.setDeliveryStatus(orderId, previousStatus);
        cout << "error, could not save orders file, delivery status rolled back\n";
        return false;
    }

    cout << "order " << orderId << " status updated to " << status << "\n";
    return true;
}

bool DeliveryReports::displayDeliveryStatus(const Session& session, const string& orderId,
                                            const OrderList& orders) const {
    if (session.role == "none" || session.role == "") {
        cout << "access denied, please sign in first\n";
        return false;
    }

    const Order* targetOrder = orders.findOrder(orderId);
    if (targetOrder == nullptr) {
        cout << "order " << orderId << " not found\n";
        return false;
    }

    if (session.role == "customer" && targetOrder->customerId != session.accountId) {
        cout << "access denied, you can only view delivery status for your own orders\n";
        return false;
    }

    cout << "order ID: " << targetOrder->id
         << "product: " << targetOrder->productName
         << "delivery status: " << targetOrder->deliveryStatus << "\n";
    return true;
}

void DeliveryReports::lowStockReport(int threshold, const ProductList& inventory) const {
    if (threshold < 0) {
        cout << "invalid threshold, must be 0 or greater\n";
        return;
    }

    cout << "low-stock report (stock < " << threshold << ")\n";
    int matchCount = 0;

    productNode* curr = inventory.getHead();
    while (curr != nullptr) {
        if (curr->data.getActive() && curr->data.getStock() < threshold) {
            cout << "ID: " << curr->data.getId()
                 << "name: " << curr->data.getName()
                 << "stock: " << curr->data.getStock() << "\n";
            matchCount++;
        }
        curr = curr->next;
    }

    if (matchCount == 0) {
        cout << "no active products found with stock below " << threshold << "\n";
    }
}

bool DeliveryReports::customerOrderCount(const string& customerId, const AccountStore& accounts,
                                         const OrderList& orders, int& count) const {
    count = 0;

    const Customer* customer = accounts.findCustomer(customerId);
    if (customer == nullptr) {
        cout << "customer ID " << customerId << " does not exist\n";
        return false;
    }

    orderNode* curr = orders.getHead();
    while (curr != nullptr) {
        if (curr->data.customerId == customerId) {
            count++;
        }
        curr = curr->next;
    }
    return true;
}