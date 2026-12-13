#pragma once
#include <iostream>
#include <string>
#include <functional>
#include <stdexcept>
#include "inventory.h"
#include "accounts.h"

using namespace std;

class Order
{
private:
    string id;
    string customerId;
    string productId;
    string productName;
    double unitPrice;
    int quantity;
    int returnedQuantity;
    string deliveryStatus;

public:
    Order();
    Order(const string& id, const string& customerId,
          const string& productId, const string& productName,
          double unitPrice, int quantity, int returnedQuantity,
          const string& deliveryStatus);

    string getId() const;
    string getCustomerId() const;
    string getProductId() const;
    string getProductName() const;
    double getUnitPrice() const;
    int getQuantity() const;
    int getReturnedQuantity() const;
    string getDeliveryStatus() const;

    void setReturnedQuantity(int quantity);
    void setDeliveryStatus(const string& status);
};

struct OrderNode
{
    Order data;
    OrderNode* Next;
    OrderNode(const Order& order);
};

class OrderList
{
private:
    OrderNode* head;
    string generateId() const;
    void clear();

public:
    OrderList();
    ~OrderList();
    OrderList(const OrderList&) = delete;
    OrderList& operator=(const OrderList&) = delete;

    Order* findOrder(const string& id);
    const Order* findOrder(const string& id) const;
    void visitOrders(const function<void(const Order&)>& visitor) const;

    void setReturnedQuantity(const string& id, int quantity);
    void setDeliveryStatus(const string& id, const string& status);

    bool buyProduct(const Session& session, const string& productId,
                    int quantity, ProductList& inventory, string& newOrderId);
    void displayReceipt(const Session& session, ostream& out = cout) const;

    void saveOrders() const;
    void loadOrders();
};
