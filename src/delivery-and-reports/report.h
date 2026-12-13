#pragma once
#include <string>
#include <iostream>
#include "inventory.h"
#include "accounts.h"
#include "orders.h"

using namespace std;

class DeliveryReports {
public:
    bool updateDeliveryStatus(const Session& session, const string& orderId,
                              const string& status, OrderList& orders);

    bool displayDeliveryStatus(const Session& session, const string& orderId,
                               const OrderList& orders) const;

    void lowStockReport(int threshold, const ProductList& inventory) const;

    bool customerOrderCount(const string& customerId, AccountStore& accounts,
                            const OrderList& orders, int& count) const;
};
