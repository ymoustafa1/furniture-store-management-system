#include "report.h"
#include <stdexcept>

bool DeliveryReports::updateDeliveryStatus(const Session& session,
                                           const string& orderId,
                                           const string& status,
                                           OrderList& orders) {
    if (session.getRole() != ADMIN) {
        cout << "Access denied: only administrators can update delivery status.\n";
        return false;
    }

    if (status != "pending" && status != "delivered") {
        cout << "Invalid delivery status. Use 'pending' or 'delivered'.\n";
        return false;
    }

    const Order* targetOrder = orders.findOrder(orderId);
    if (targetOrder == nullptr) {
        cout << "Order " << orderId << " not found.\n";
        return false;
    }

    string previousStatus = targetOrder->getDeliveryStatus();

    try {
        orders.setDeliveryStatus(orderId, status);
        orders.saveOrders();
    } catch (const exception& e) {
        cout << "Could not update delivery status: " << e.what() << '\n';
        try {
            orders.setDeliveryStatus(orderId, previousStatus);
            orders.saveOrders();
        } catch (const exception& recoveryError) {
            cout << "Could not restore the previous saved status: "
                 << recoveryError.what() << '\n';
        }
        return false;
    }

    cout << "Order " << orderId << " status updated to " << status << '\n';
    return true;
}

bool DeliveryReports::displayDeliveryStatus(const Session& session,
                                            const string& orderId,
                                            const OrderList& orders) const {
    if (session.getRole() != CUSTOMER && session.getRole() != ADMIN) {
        cout << "Access denied: please sign in first.\n";
        return false;
    }

    const Order* targetOrder = orders.findOrder(orderId);
    if (targetOrder == nullptr) {
        cout << "Order " << orderId << " not found.\n";
        return false;
    }

    if (session.getRole() == CUSTOMER &&
        targetOrder->getCustomerId() != session.getAccountId()) {
        cout << "Access denied: you can only view your own orders.\n";
        return false;
    }

    cout << "Order ID: " << targetOrder->getId()
         << " | Product: " << targetOrder->getProductName()
         << " | Delivery status: " << targetOrder->getDeliveryStatus() << '\n';
    return true;
}

void DeliveryReports::lowStockReport(int threshold,
                                    const ProductList& inventory) const {
    if (threshold < 0) {
        cout << "Invalid threshold: must be 0 or greater.\n";
        return;
    }

    cout << "Low-stock report (stock < " << threshold << ")\n";
    int matchCount = 0;

    inventory.visitProducts([&](const Product& p) {
        if (p.getStock() < threshold) {
            cout << "ID: " << p.getId()
                 << " | Name: " << p.getName()
                 << " | Stock: " << p.getStock() << '\n';
            matchCount++;
        }
    });

    if (matchCount == 0) {
        cout << "No active products found with stock below " << threshold << '\n';
    }
}

bool DeliveryReports::customerOrderCount(const string& customerId,
                                         AccountStore& accounts,
                                         const OrderList& orders,
                                         int& count) const {
    count = 0;

    // AccountStore::findCustomer returns a reference and throws if not found.
    try {
        accounts.findCustomer(customerId);
    } catch (const runtime_error&) {
        cout << "Customer ID " << customerId << " does not exist.\n";
        return false;
    }

    orders.visitOrders([&](const Order& order) {
        if (order.getCustomerId() == customerId) {
            count++;
        }
    });

    return true;
}
