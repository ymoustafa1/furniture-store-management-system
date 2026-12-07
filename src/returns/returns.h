#pragma once
#include <iostream>
#include <string>
#include "inventory.h"
#include "accounts.h"
#include "orders.h"

using namespace std;

class ReturnService
{
public:
    bool returnProduct(
        const Session& session,
        const string& orderId,
        int quantity,
        ProductList& inventory,
        OrderList& orders);
};
